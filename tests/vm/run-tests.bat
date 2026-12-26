@echo off
setlocal EnableExtensions
pushd "%~dp0\..\.." || exit /b 1
if not exist "TRGVM.exe" (
  echo Build the VM first with build-trgvm.bat
  popd
  exit /b 1
)
if exist ".trgvm-test" rmdir /s /q ".trgvm-test"
mkdir ".trgvm-test"
TRGVM.exe compile tests\vm\memory.trg -o .trgvm-test\memory.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\memory.trgb > .trgvm-test\memory.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\memory.expected .trgvm-test\memory.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\memory-variants.trg -o .trgvm-test\memory-variants.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\memory-variants.trgb > .trgvm-test\memory-variants.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\memory-variants.expected .trgvm-test\memory-variants.actual.txt
if errorlevel 1 goto :failed
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests\memory_library_smoke.cpp -o .trgvm-test\memory-library-smoke.exe
if errorlevel 1 goto :failed
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests\memory_variant_smoke.cpp -o .trgvm-test\memory-variant-smoke.exe
if errorlevel 1 goto :failed
.trgvm-test\memory-variant-smoke.exe
if errorlevel 1 goto :failed
.trgvm-test\memory-library-smoke.exe
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\core.trg -o .trgvm-test\core.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\core.trgb > .trgvm-test\actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\core.expected .trgvm-test\actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\unknown-identifiers.trg -o .trgvm-test\unknown-identifiers.trgb > .trgvm-test\unknown-identifiers.compile.out 2> .trgvm-test\unknown-identifiers.compile.err
if errorlevel 1 goto :failed
findstr /c:wsup .trgvm-test\unknown-identifiers.compile.err >nul
if errorlevel 1 goto :failed
findstr /c:"did you mean" .trgvm-test\unknown-identifiers.compile.err >nul
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\unknown-identifiers.trgb > .trgvm-test\unknown-identifiers.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\unknown-identifiers.expected .trgvm-test\unknown-identifiers.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\stack-trace.trg -o .trgvm-test\stack-trace.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\stack-trace.trgb > .trgvm-test\stack-trace.out 2> .trgvm-test\stack-trace.err
if not errorlevel 1 goto :failed
findstr /c:"at inner_task" .trgvm-test\stack-trace.err >nul
if errorlevel 1 goto :failed
findstr /c:"at outer_task" .trgvm-test\stack-trace.err >nul
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\recursion-guard.trg -o .trgvm-test\recursion-guard.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\recursion-guard.trgb > .trgvm-test\recursion-guard.out 2> .trgvm-test\recursion-guard.err
if not errorlevel 1 goto :failed
findstr /c:"maximum function call depth exceeded" .trgvm-test\recursion-guard.err >nul
if errorlevel 1 goto :failed
del /q tests\vm\high-scores-output.csv 2>nul
TRGVM.exe compile tests\vm\dataframe.trg -o .trgvm-test\dataframe.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\dataframe.trgb > .trgvm-test\dataframe.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\dataframe.expected .trgvm-test\dataframe.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\dataframe-saved.expected.csv tests\vm\high-scores-output.csv
if errorlevel 1 goto :failed
del /q tests\vm\high-scores-output.csv tests\vm\multiline-output.csv 2>nul
TRGVM.exe compile tests\vm\multiline-csv.trg -o .trgvm-test\multiline-csv.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\multiline-csv.trgb > .trgvm-test\multiline-csv.actual.txt
if errorlevel 1 goto :failed
findstr /c:"CSV_MULTILINE_PASSED" .trgvm-test\multiline-csv.actual.txt >nul
if errorlevel 1 goto :failed
findstr /c:"second line" .trgvm-test\multiline-csv.actual.txt >nul
if errorlevel 1 goto :failed
findstr /c:"quoted" .trgvm-test\multiline-csv.actual.txt >nul
if errorlevel 1 goto :failed
findstr /c:"comma, inside" .trgvm-test\multiline-csv.actual.txt >nul
if errorlevel 1 goto :failed
fc /b tests\vm\multiline.csv tests\vm\multiline-output.csv
if errorlevel 1 goto :failed
del /q tests\vm\multiline-output.csv 2>nul
TRGVM.exe compile tests\vm\modules.trg -o .trgvm-test\modules.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\modules.trgb > .trgvm-test\modules.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\modules.expected .trgvm-test\modules.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\math-plain-english.trg -o .trgvm-test\math-plain-english.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\math-plain-english.trgb > .trgvm-test\math-plain-english.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\math-plain-english.expected .trgvm-test\math-plain-english.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\error-count.trg -o .trgvm-test\error-count.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\error-count.trgb > .trgvm-test\error-count.actual.txt 2> .trgvm-test\error-count.err
if errorlevel 1 goto :failed
fc /b tests\vm\error-count.expected .trgvm-test\error-count.actual.txt
if errorlevel 1 goto :failed
findstr /c:"unknown command: missing_command" .trgvm-test\error-count.err >nul
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\exceptions.trg -o .trgvm-test\exceptions.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\exceptions.trgb > .trgvm-test\exceptions.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\exceptions.expected .trgvm-test\exceptions.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\dictionaries-sets.trg -o .trgvm-test\dictionaries-sets.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\dictionaries-sets.trgb > .trgvm-test\dictionaries-sets.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\dictionaries-sets.expected .trgvm-test\dictionaries-sets.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\strings.trg -o .trgvm-test\strings.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\strings.trgb > .trgvm-test\strings.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\strings.expected .trgvm-test\strings.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\lists.trg -o .trgvm-test\lists.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\lists.trgb > .trgvm-test\lists.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\lists.expected .trgvm-test\lists.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\function-calls.trg -o .trgvm-test\functions.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\functions.trgb > .trgvm-test\functions.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\function-calls.expected .trgvm-test\functions.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\flow-input.trg -o .trgvm-test\flow-input.trgb
if errorlevel 1 goto :failed
(echo Ada) | TRGVM.exe run .trgvm-test\flow-input.trgb > .trgvm-test\flow-input.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\flow-input.expected .trgvm-test\flow-input.actual.txt
if errorlevel 1 goto :failed
gcc -std=c11 -Wall -Wextra -Wpedantic -c tests\vm\c-api-header.c -o .trgvm-test\c-api-header.o
if errorlevel 1 goto :failed
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests\vm\embed-api.cpp -o .trgvm-test\embed-api.exe
if errorlevel 1 goto :failed
.trgvm-test\embed-api.exe tests\vm\core.trg .trgvm-test\api.trgb > .trgvm-test\api.txt
if errorlevel 1 goto :failed
fc /b tests\vm\core.expected .trgvm-test\api.txt
if errorlevel 1 goto :failed
.trgvm-test\embed-api.exe tests\vm\core.trg .trgvm-test\output-callback.trgb --output > .trgvm-test\output-callback.txt
if errorlevel 1 goto :failed
fc /b tests\vm\core.expected .trgvm-test\output-callback.txt
if errorlevel 1 goto :failed
.trgvm-test\embed-api.exe tests\vm\flow-input.trg .trgvm-test\flow-api.trgb --input > .trgvm-test\flow-api.actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\flow-input.expected .trgvm-test\flow-api.actual.txt
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\nonfinite-number.trg -o .trgvm-test\nonfinite.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\nonfinite.trgb > .trgvm-test\nonfinite.log 2>&1
if not errorlevel 1 goto :failed
findstr /c:"numeric value must be finite" .trgvm-test\nonfinite.log >nul
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\unsupported.trg -o .trgvm-test\unsupported.trgb > .trgvm-test\unsupported.log 2>&1
if not errorlevel 1 goto :failed
findstr /c:"not supported by TRGVM yet" .trgvm-test\unsupported.log >nul
if errorlevel 1 goto :failed
TRGVM.exe compile tests\vm\undeclared-set.trg -o .trgvm-test\undeclared-set.trgb > .trgvm-test\undeclared-set.log 2>&1
if not errorlevel 1 goto :failed
findstr /c:"must be declared before assignment" .trgvm-test\undeclared-set.log >nul
if errorlevel 1 goto :failed
rmdir /s /q ".trgvm-test"
echo TRGVM core, memory, lists, dictionaries/sets, exceptions, error_count, dataframes, modules, math, plain-English commands, stack traces, recursion guard, strings, functions, recursion, flow-control, input, C API header, host I/O callbacks, and unsupported-feature tests passed.
popd
exit /b 0
:failed
echo TRGVM test failed.
popd
exit /b 1
