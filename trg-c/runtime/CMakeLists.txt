cmake_minimum_required(VERSION 3.16)
project(trg_c_runtime C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(TRG_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(TRG_ENABLE_CPP_DIFFERENTIAL_TESTS "Build tests that compare the C VM with the legacy C++ TRGVM reference" OFF)

add_library(trg_runtime STATIC
    src/trg_memory.c
    src/trg_string.c
    src/trg_value.c
    src/trg_diagnostic.c
    src/trg_platform.c
    src/trg_lexer.c
    src/trg_parser.c
    src/trg_safety.c
    src/trg_vm.c
    src/trg_regex.c
    src/trg_database.c
    src/trg_network.c
)
target_include_directories(trg_runtime PUBLIC include)

add_executable(trg_runtime_smoke tests/runtime_smoke.c)
target_link_libraries(trg_runtime_smoke PRIVATE trg_runtime)
add_executable(trg_lexer_smoke tests/lexer_smoke.c)
target_link_libraries(trg_lexer_smoke PRIVATE trg_runtime)
add_executable(trg_parser_smoke tests/parser_smoke.c)
target_link_libraries(trg_parser_smoke PRIVATE trg_runtime)
add_executable(trg_safety_smoke tests/safety_smoke.c)
target_link_libraries(trg_safety_smoke PRIVATE trg_runtime)
add_executable(trg_vm_smoke tests/vm_smoke.c)
target_link_libraries(trg_vm_smoke PRIVATE trg_runtime)
add_executable(trg-c src/trg_cli.c)
target_link_libraries(trg-c PRIVATE trg_runtime)

if(UNIX OR MINGW)
    target_link_libraries(trg_runtime PUBLIC m)
endif()

if(MSVC)
    target_compile_options(trg_runtime PRIVATE /W4)
    target_compile_options(trg_runtime_smoke PRIVATE /W4)
    target_compile_options(trg_lexer_smoke PRIVATE /W4)
    target_compile_options(trg_parser_smoke PRIVATE /W4)
    target_compile_options(trg_safety_smoke PRIVATE /W4)
    target_compile_options(trg_vm_smoke PRIVATE /W4)
    target_compile_options(trg-c PRIVATE /W4)
else()
    target_compile_options(trg_runtime PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(trg_runtime_smoke PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(trg_lexer_smoke PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(trg_parser_smoke PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(trg_safety_smoke PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(trg_vm_smoke PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(trg-c PRIVATE -Wall -Wextra -Wpedantic)
    if(TRG_ENABLE_SANITIZERS AND CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(trg_runtime PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_compile_options(trg_runtime_smoke PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_compile_options(trg_lexer_smoke PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_compile_options(trg_parser_smoke PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_compile_options(trg_safety_smoke PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_compile_options(trg_vm_smoke PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(trg_runtime_smoke PRIVATE -fsanitize=address,undefined)
        target_link_options(trg_lexer_smoke PRIVATE -fsanitize=address,undefined)
        target_link_options(trg_parser_smoke PRIVATE -fsanitize=address,undefined)
        target_link_options(trg_safety_smoke PRIVATE -fsanitize=address,undefined)
        target_link_options(trg_vm_smoke PRIVATE -fsanitize=address,undefined)
        target_compile_options(trg-c PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(trg-c PRIVATE -fsanitize=address,undefined)
    endif()
endif()

enable_testing()
add_test(NAME trg_runtime_smoke COMMAND trg_runtime_smoke)
add_test(NAME trg_lexer_smoke COMMAND trg_lexer_smoke)
add_test(NAME trg_parser_smoke COMMAND trg_parser_smoke)
add_test(NAME trg_safety_smoke COMMAND trg_safety_smoke)
add_test(NAME trg_vm_smoke COMMAND trg_vm_smoke)
add_test(NAME trg_cli_smoke COMMAND trg-c run ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli/smoke.trg)
set_tests_properties(trg_cli_smoke PROPERTIES PASS_REGULAR_EXPRESSION "23")
add_test(NAME trg_cli_diagnostic_typo COMMAND trg-c run ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli/diagnostic_typo.trg)
set_tests_properties(trg_cli_diagnostic_typo PROPERTIES WILL_FAIL TRUE PASS_REGULAR_EXPRESSION "diagnostic_typo.trg \\| runtime error \\| line 1 \\| column 1 \\| \\"sya\\" \\| try say")
set(TRG_C_BYTECODE_SMOKE ${CMAKE_CURRENT_BINARY_DIR}/cli-smoke.trgc)
add_test(NAME trg_cli_bytecode_compile COMMAND trg-c compile ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli/smoke.trg -o ${TRG_C_BYTECODE_SMOKE})
add_test(NAME trg_cli_bytecode_run COMMAND trg-c run ${TRG_C_BYTECODE_SMOKE})
set_tests_properties(trg_cli_bytecode_run PROPERTIES DEPENDS trg_cli_bytecode_compile PASS_REGULAR_EXPRESSION "23")
set(TRG_C_STANDALONE ${CMAKE_CURRENT_BINARY_DIR}/trg-standalone${CMAKE_EXECUTABLE_SUFFIX})
add_test(NAME trg_cli_standalone_build COMMAND trg-c build ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli/smoke.trg -o ${TRG_C_STANDALONE})
add_test(NAME trg_cli_standalone_run COMMAND ${TRG_C_STANDALONE})
set_tests_properties(trg_cli_standalone_run PROPERTIES DEPENDS trg_cli_standalone_build PASS_REGULAR_EXPRESSION "23")

if(TRG_ENABLE_CPP_DIFFERENTIAL_TESTS)
    enable_language(CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    add_executable(trg_differential_smoke
        tests/differential_smoke.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../TRG-VM.cpp
    )
    target_include_directories(trg_differential_smoke PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../../
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_compile_definitions(trg_differential_smoke PRIVATE TRGVM_EMBEDDED)
    target_link_libraries(trg_differential_smoke PRIVATE trg_runtime)
    if(MSVC)
        target_compile_options(trg_differential_smoke PRIVATE /W4)
    else()
        target_compile_options(trg_differential_smoke PRIVATE -Wall -Wextra -Wpedantic)
        if(TRG_ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(trg_differential_smoke PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
            target_link_options(trg_differential_smoke PRIVATE -fsanitize=address,undefined)
        endif()
    endif()
    add_test(NAME trg_cpp_c_differential_arithmetic
        COMMAND trg_differential_smoke
            ${CMAKE_CURRENT_SOURCE_DIR}/tests/differential/arithmetic.trg
            ${CMAKE_CURRENT_BINARY_DIR}/differential-arithmetic.trgb)
endif()
