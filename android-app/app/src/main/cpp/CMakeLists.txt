cmake_minimum_required(VERSION 3.22.1)
project(trg_android LANGUAGES CXX)

add_library(trg SHARED native_bridge.cpp ../../../../../TRG-VM.cpp)
target_compile_features(trg PRIVATE cxx_std_17)
target_compile_definitions(trg PRIVATE TRGVM_EMBEDDED=1)

# The interpreter is a very large translation unit (native_bridge.cpp includes
# TRG.cpp). Keep Debug compilation memory-bounded on Android devices. Release
# builds retain the normal -O2 optimization level.
target_compile_options(trg PRIVATE
    -Wall
    -Wextra
    -Wno-unused-parameter
    "$<$<CONFIG:Debug>:-O0;-g0>"
    "$<$<NOT:$<CONFIG:Debug>>:-O2>"
)
target_link_libraries(trg PRIVATE log)
