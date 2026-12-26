#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
#include <array>

namespace fs = std::filesystem;

struct TestCase {
    std::string file;
    std::vector<std::string> markers;
    bool expect_error = false;
};

// Quote one argument using the Windows CRT CommandLineToArgvW rules.
// Kept platform-independent so the exact escaping can be regression-tested on Linux too.
static std::string windows_quote(const std::string& value) {
    std::string out = "\"";
    std::size_t slashes = 0;
    for (char c : value) {
        if (c == '\\') {
            ++slashes;
        } else if (c == '\"') {
            out.append(slashes * 2 + 1, '\\');
            out += '\"';
            slashes = 0;
        } else {
            out.append(slashes, '\\');
            slashes = 0;
            out += c;
        }
    }
    out.append(slashes * 2, '\\');
    out += '\"';
    return out;
}

static std::string shell_quote(const std::string& value) {
#ifdef _WIN32
    return windows_quote(value);
#else
    std::string out = "'";
    for (char c : value) {
        if (c == '\'') out += "'\\''";
        else out += c;
    }
    out += "'";
    return out;
#endif
}

static bool test_windows_quote() {
    const std::string quote = "\"";
    const std::string slash(1, '\\');
    std::string quoted_before_quote = quote + "say" + std::string(3, '\\') + "\"hello" + quote;
    std::string quoted_trailing_slashes = quote + "trailing" + std::string(4, '\\') + quote;
    std::string quoted_mixed = quote + "mix" + std::string(7, '\\') + "\"tail" +
        std::string(4, '\\') + quote;
    return windows_quote("plain") == quote + "plain" + quote &&
        windows_quote("two words") == quote + "two words" + quote &&
        windows_quote("say" + slash + "\"hello") == quoted_before_quote &&
        windows_quote("trailing" + slash + slash) == quoted_trailing_slashes &&
        windows_quote("mix" + slash + slash + slash + "\"tail" + slash + slash) == quoted_mixed;
}
static int run_build(const std::string& command) {
    std::cout << "+ " << command << std::endl;
    return std::system(command.c_str());
}

static std::pair<int, std::string> run_capture(const std::string& command) {
    std::cout << "+ " << command << std::endl;
#ifdef _WIN32
    FILE* pipe = _popen((command + " 2>&1").c_str(), "r");
#else
    FILE* pipe = popen((command + " 2>&1").c_str(), "r");
#endif
    if (!pipe) return {-1, "Unable to start test process.\n"};
    std::string output;
    std::array<char, 4096> buffer{};
    while (std::fgets(buffer.data(), static_cast<int>(buffer.size()), pipe))
        output += buffer.data();
#ifdef _WIN32
    const int status = _pclose(pipe);
#else
    const int status = pclose(pipe);
#endif
    return {status, output};
}

static std::vector<TestCase> make_tests() {
    return {
        {"beginner_syntax.trg", {"TRG_BEGINNER_TESTS_PASSED"}},
        {"syntax_consistency.trg", {"TRG_SYNTAX_CONSISTENCY_PASSED"}},
        {"strict_say_identifiers.trg", {"Hello Sam", "WARNING line 3: unknown identifier", "WARNING line 4: unknown identifier", "did you mean 'name'?", "literal wsup", "Sam", "25"}},
        {"decimal_arithmetic.trg", {"TRG_DOUBLE_PRECISION_PASSED", "0.12345678901234566"}},
        {"language_design.trg", {"TRG_LANGUAGE_DESIGN_PASSED"}},
        {"code_type.trg", {"TRG_CODE_TEST_PASSED", "first\nsecond", "4", "2 + 3 = 5", "2 - 3 = -1", "TRG_CODE_EXPRESSION_TEST_PASSED"}},
        {"code_blocks.trg", {"hi", "nah", "TRG_CODE_BLOCKS_PASSED"}},
        {"assignment_direction.trg", {"unknown command", "TRG_ASSIGNMENT_DIRECTION_TEST_REACHED"}, true},
        {"database.trg", {"TRG_DATABASE_ROW_NAMESPACE_PASSED"}},
        {"database_transactions.trg", {"TRG_DATABASE_TRANSACTIONS_PASSED"}},
        {"csv_multiline.trg", {"TRG_CSV_MULTILINE_PASSED", "second line", "\"quoted\"", "comma, inside"}},
        {"else_if.trg", {"TRG_ELSE_IF_TEST_PASSED"}},
        {"while_loop.trg", {"TRG_WHILE_AND_LOOP_PASSED"}},
        {"block_index.trg", {"TRG_BLOCK_INDEX_PASSED"}},
        {"pixel_buffer.trg", {"TRG_PIXEL_BUFFER_PASSED"}},
        {"pixel_buffer_gate.trg", {"pixel_buffer requires both add (ui) and add (manual)"}, true},
        {"async_http.trg", {"TRG_ASYNC_HTTP_PASSED"}},
        {"function_return_scope.trg", {"TRG_FUNCTION_RETURN_SCOPE_PASSED"}},
        {"function_nested_return.trg", {"TRG_NESTED_RETURN_PASSED"}},
        {"for_each.trg", {"TRG_FOR_EACH_PASSED"}},
        {"dictionary.trg", {"TRG_DICTIONARY_PASSED"}},
        {"collections_strings.trg", {"TRG_FEATURE_TESTS_PASSED"}},
        {"list_shorthand.trg", {"alex", "sam, alex, bob, joe", "TRG_LIST_SHORTHAND_PASSED"}},
        {"advanced_libraries.trg", {"TRG_ADVANCED_LIBRARIES_PASSED"}},
        {"expanded_library_additions.trg", {"TRG_200_EXPANDED_LIBRARY_COMMANDS_PASSED"}},
        {"math_library.trg", {"TRG_MATH_TESTS_PASSED"}},
        {"locale_formatting.trg", {"TRG_LOCALE_FORMATTING_PASSED"}},
        {"style_library.trg", {"TRG_STYLE_LIBRARY_PASSED"}},
        {"style_shorthand.trg", {"TRG_STYLE_SHORTHAND_PASSED"}},
        {"web_library.trg", {"TRG_WEB_LIBRARY_PASSED"}},
        {"block_label.trg", {"TRG_BLOCK_LABEL_PASSED"}},
        {"curve.trg", {"TRG_CURVE_PASSED"}},
        {"input_widget.trg", {"TRG_INPUT_WIDGET_PASSED", "Pre-filled"}},
        {"art_groups.trg", {"TRG_ART_GROUPS_PASSED"}},
        {"button_validation.trg", {"TRG_BUTTON_VALIDATION_PASSED"}, true},
        {"error_count.trg", {"TRG_ERROR_COUNT_UNCAUGHT_PASSED", "TRG_ERROR_COUNT_CAUGHT_PASSED"}, true},
        {"plain_english.trg", {"TRG_PLAIN_ENGLISH_TESTS_PASSED"}},
        {"3d_scene_roundtrip.trg", {"TRG_3D_SCENE_ROUNDTRIP_PASSED"}},
        {"ai_hbl_neuro_text.trg", {"TRG_AI_HBL_NEURO_TEXT_TESTS_PASSED"}},
        {"commands_90.trg", {"TRG_90_COMMANDS_PASSED"}},
        {"commands_90_more.trg", {"TRG_90_MORE_COMMANDS_PASSED"}},
        {"extension_libraries_15.trg", {"TRG_EXTENSION_LIBRARIES_15_COMMANDS_PASSED"}},
        {"deep_extension_libraries.trg", {"TRG_DEEP_EXTENSION_MATRIX_PASSED"}},
        {"stack_trace.trg", {"line 3: unknown command", "at inner_task (called from line 6)", "at outer_task (called from line 8)"}, true}
    };
}

int main() {
    if (!test_windows_quote()) {
        std::cerr << "Windows argument quoting regression test failed" << std::endl;
        return 1;
    }
    const fs::path root = fs::current_path();
    const fs::path build_dir = root / ".test-build";
    std::error_code ec;
    fs::create_directories(build_dir, ec);
    if (ec) {
        std::cerr << "Unable to create .test-build: " << ec.message() << std::endl;
        return 1;
    }

#ifdef _WIN32
    const std::string executable = shell_quote((build_dir / "trg-tests.exe").string());
    const std::string compiler = std::getenv("CXX") ? std::getenv("CXX") : "g++";
#else
    const std::string executable = shell_quote((build_dir / "trg-tests").string());
    const std::string compiler = std::getenv("CXX") ? std::getenv("CXX") : "g++";
#endif
    const std::string root_q = shell_quote(root.string());

    const std::string interpreter_build = shell_quote(compiler) +
        " -std=c++17 -O2 -DTRG_TEST_CONSOLE " + root_q + "/TRG.cpp -o " + executable;
    if (run_build(interpreter_build) != 0) {
        std::cerr << "\nBUILD FAILED" << std::endl;
        return 1;
    }

    struct CppTest { const char* name; fs::path source; };
    const std::vector<CppTest> cpp_tests = {
        {"ui_contract.cpp", root / "tests/ui_contract.cpp"},
        {"ui_layout.cpp", root / "TRG-UI-layout-tests.cpp"},
        {"art_library.cpp", root / "tests/art_library.cpp"},
        {"audio_library.cpp", root / "tests/audio_library.cpp"}
    };
    std::vector<std::string> cpp_failures;
    for (const auto& test : cpp_tests) {
        const fs::path binary = build_dir / (std::string(test.name).substr(0, std::string(test.name).size() - 4)
#ifdef _WIN32
            + ".exe"
#endif
        );
        const std::string compile = shell_quote(compiler) +
            " -std=c++17 -Wall -Wextra -Werror -pedantic -Wno-missing-field-initializers " +
            shell_quote(test.source.string()) + " -o " + shell_quote(binary.string());
        if (run_build(compile) != 0) {
            std::cerr << "\nC++ TEST BUILD FAILED: " << test.name << std::endl;
            cpp_failures.emplace_back(std::string(test.name) + " (build)");
            continue;
        }
        if (run_build(shell_quote(binary.string())) != 0) {
            std::cerr << "\nC++ TEST FAILED: " << test.name << std::endl;
            cpp_failures.emplace_back(test.name);
        }
    }

    std::vector<std::string> failures;
    const auto tests = make_tests();
    for (const auto& test : tests) {
        const fs::path fixture = root / "tests" / test.file;
        const fs::path generated_csv = root / "tests/multiline-output.csv";
        if (test.file == "csv_multiline.trg") fs::remove(generated_csv, ec);
        std::cout << "\n=== " << test.file << " ===" << std::endl;
        const auto result = run_capture(executable + " " + shell_quote(fixture.string()));
        std::cout << result.second;
        if (!result.second.empty() && result.second.back() != '\n') std::cout << '\n';
        if (test.file == "csv_multiline.trg") fs::remove(generated_csv, ec);

        bool missing = false;
        for (const auto& marker : test.markers) {
            if (result.second.find(marker) == std::string::npos) {
                std::cerr << "Missing expected output: " << marker << std::endl;
                missing = true;
            }
        }
        const bool has_error = result.second.find("ERROR ") != std::string::npos;
        if (result.first != 0 || missing || (has_error && !test.expect_error) ||
            (test.expect_error && !has_error)) {
            failures.push_back(test.file);
            std::cout << "FAIL: " << test.file << std::endl;
        } else {
            std::cout << "PASS: " << test.file << std::endl;
        }
    }

    if (!failures.empty() || !cpp_failures.empty()) {
        if (!failures.empty()) {
            std::cerr << "\nFAILED TRG TESTS: ";
            for (std::size_t i = 0; i < failures.size(); ++i)
                std::cerr << (i ? ", " : "") << failures[i];
            std::cerr << std::endl;
        }
        if (!cpp_failures.empty()) {
            std::cerr << "\nFAILED C++ TESTS: ";
            for (std::size_t i = 0; i < cpp_failures.size(); ++i)
                std::cerr << (i ? ", " : "") << cpp_failures[i];
            std::cerr << std::endl;
        }
        return 1;
    }
    std::cout << "\nALL " << tests.size() << " TRG AND C++ TESTS PASSED" << std::endl;
    return 0;
}
