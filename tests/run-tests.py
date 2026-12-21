#!/usr/bin/env python3
"""Build TRG's console test runtime and execute the regression suite."""
from pathlib import Path
import os
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
BUILD_DIR = ROOT / ".test-build"
BINARY = BUILD_DIR / ("trg-tests.exe" if os.name == "nt" else "trg-tests")
TESTS = [
    ("beginner_syntax.trg", "TRG_BEGINNER_TESTS_PASSED"),
    ("syntax_consistency.trg", "TRG_SYNTAX_CONSISTENCY_PASSED"),
    ("language_design.trg", "TRG_LANGUAGE_DESIGN_PASSED"),
    ("code_type.trg", ["TRG_CODE_TEST_PASSED", "first\nsecond", "4", "2 + 3 = 5", "2 - 3 = -1", "TRG_CODE_EXPRESSION_TEST_PASSED"]),
    ("code_blocks.trg", ["hi", "nah", "TRG_CODE_BLOCKS_PASSED"]),
    ("assignment_direction.trg", ["unknown command", "TRG_ASSIGNMENT_DIRECTION_TEST_REACHED"], True),
    ("database.trg", "TRG_DATABASE_ROW_NAMESPACE_PASSED"),
    ("database_transactions.trg", "TRG_DATABASE_TRANSACTIONS_PASSED"),
    ("csv_multiline.trg", ["TRG_CSV_MULTILINE_PASSED", "second line", '"quoted"', "comma, inside"]),
    ("else_if.trg", "TRG_ELSE_IF_TEST_PASSED"),
    ("while_loop.trg", "TRG_WHILE_AND_LOOP_PASSED"),
    ("block_index.trg", "TRG_BLOCK_INDEX_PASSED"),
    ("pixel_buffer.trg", "TRG_PIXEL_BUFFER_PASSED"),
    ("pixel_buffer_gate.trg", ["pixel_buffer requires both add (ui) and add (manual)"], True),
    ("async_http.trg", "TRG_ASYNC_HTTP_PASSED"),
    ("function_return_scope.trg", "TRG_FUNCTION_RETURN_SCOPE_PASSED"),
    ("function_nested_return.trg", "TRG_NESTED_RETURN_PASSED"),
    ("for_each.trg", "TRG_FOR_EACH_PASSED"),
    ("dictionary.trg", "TRG_DICTIONARY_PASSED"),
    ("collections_strings.trg", "TRG_FEATURE_TESTS_PASSED"),
    ("advanced_libraries.trg", "TRG_ADVANCED_LIBRARIES_PASSED"),
    ("pdf2_library.trg", "TRG_PDF2_LIBRARY_PASSED"),
    ("secrets_visualization.trg", "TRG_SECRETS_VISUALIZATION_PASSED"),
    ("expanded_library_additions.trg", "TRG_200_EXPANDED_LIBRARY_COMMANDS_PASSED"),
    ("math_library.trg", "TRG_MATH_TESTS_PASSED"),
    ("locale_formatting.trg", "TRG_LOCALE_FORMATTING_PASSED"),
    ("style_library.trg", "TRG_STYLE_LIBRARY_PASSED"),
    ("style_shorthand.trg", "TRG_STYLE_SHORTHAND_PASSED"),
    ("web_library.trg", "TRG_WEB_LIBRARY_PASSED"),
    ("block_label.trg", "TRG_BLOCK_LABEL_PASSED"),
    ("curve.trg", "TRG_CURVE_PASSED"),
    ("input_widget.trg", "TRG_INPUT_WIDGET_PASSED"),
    ("art_groups.trg", "TRG_ART_GROUPS_PASSED"),
    ("button_validation.trg", "TRG_BUTTON_VALIDATION_PASSED", True),
    ("error_count.trg", ["TRG_ERROR_COUNT_UNCAUGHT_PASSED", "TRG_ERROR_COUNT_CAUGHT_PASSED"], True),
    ("plain_english.trg", "TRG_PLAIN_ENGLISH_TESTS_PASSED"),
    ("3d_scene_roundtrip.trg", "TRG_3D_SCENE_ROUNDTRIP_PASSED"),
    ("ai_hbl_neuro_text.trg", "TRG_AI_HBL_NEURO_TEXT_TESTS_PASSED"),
    ("commands_90.trg", "TRG_90_COMMANDS_PASSED"),
    ("commands_90_more.trg", "TRG_90_MORE_COMMANDS_PASSED"),
    ("extension_libraries_15.trg", "TRG_EXTENSION_LIBRARIES_15_COMMANDS_PASSED"),
    ("deep_extension_libraries.trg", "TRG_DEEP_EXTENSION_MATRIX_PASSED"),
    ("stack_trace.trg", ["line 3: unknown command", "at inner_task (called from line 6)", "at outer_task (called from line 8)"], True),
]

def run(command, **kwargs):
    print("+", " ".join(map(str, command)), flush=True)
    return subprocess.run(command, cwd=ROOT, text=True, **kwargs)

def main():
    BUILD_DIR.mkdir(exist_ok=True)
    compiler = os.environ.get("CXX", "g++")
    built = run([compiler, "-std=c++17", "-O2", "-DTRG_TEST_CONSOLE",
                 str(ROOT / "TRG.cpp"), "-o", str(BINARY)])
    if built.returncode:
        print("\nBUILD FAILED")
        return built.returncode

    cpp_tests = [
        ("ui_contract.cpp", ROOT / "tests" / "ui_contract.cpp"),
        ("ui_layout.cpp", ROOT / "TRG-UI-layout-tests.cpp"),
        ("art_library.cpp", ROOT / "tests" / "art_library.cpp"),
        ("audio_library.cpp", ROOT / "tests" / "audio_library.cpp"),
    ]
    cpp_failures = []
    for name, source in cpp_tests:
        binary = BUILD_DIR / (name.replace(".cpp", ".exe") if os.name == "nt" else name.replace(".cpp", ""))
        compiled = run([compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        "-pedantic", "-Wno-missing-field-initializers", str(source), "-o", str(binary)])
        if compiled.returncode:
            print(f"\nC++ TEST BUILD FAILED: {name}")
            cpp_failures.append(name + " (build)")
            continue
        tested = run([str(binary)])
        if tested.returncode:
            print(f"\nC++ TEST FAILED: {name}")
            cpp_failures.append(name)

    failures = []
    for test in TESTS:
        filename, markers = test[0], test[1]
        expect_error = test[2] if len(test) > 2 else False
        if isinstance(markers, str):
            markers = [markers]
        generated_csv = ROOT / "tests" / "multiline-output.csv"
        if filename == "csv_multiline.trg":
            generated_csv.unlink(missing_ok=True)
        print(f"\n=== {filename} ===", flush=True)
        result = run([str(BINARY), str(ROOT / "tests" / filename)],
                     stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        output = result.stdout
        if filename == "csv_multiline.trg":
            generated_csv.unlink(missing_ok=True)
        print(output, end="" if output.endswith("\n") else "\n")
        missing_markers = [marker for marker in markers if marker not in output]
        has_error = "ERROR " in output
        if result.returncode or missing_markers or (has_error and not expect_error) or (expect_error and not has_error):
            failures.append(filename)
            print(f"FAIL: {filename}")
        else:
            print(f"PASS: {filename}")
    if failures or cpp_failures:
        if failures:
            print("\nFAILED TRG TESTS: " + ", ".join(failures))
        if cpp_failures:
            print("\nFAILED C++ TESTS: " + ", ".join(cpp_failures))
        return 1
    print(f"\nALL {len(TESTS)} TRG AND C++ TESTS PASSED")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
