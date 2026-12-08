@echo off
setlocal
pushd "%~dp0" || exit /b 1
where gcc.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: gcc.exe was not found. Install MinGW-w64 and add it to PATH.
    popd
    exit /b 1
)
if not exist build\trg-c-runtime mkdir build\trg-c-runtime
gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include ^
  trg-c\runtime\src\trg_memory.c trg-c\runtime\src\trg_string.c ^
  trg-c\runtime\src\trg_value.c trg-c\runtime\src\trg_diagnostic.c ^
  trg-c\runtime\src\trg_platform.c trg-c\runtime\src\trg_lexer.c ^
  trg-c\runtime\src\trg_parser.c ^
  trg-c\runtime\tests\runtime_smoke.c ^
  -o build\trg-c-runtime\runtime-smoke.exe
if errorlevel 1 (
    echo C runtime build failed.
    popd
    exit /b 1
)
build\trg-c-runtime\runtime-smoke.exe
if errorlevel 1 (
    echo C runtime tests failed.
    popd
    exit /b 1
)
gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include ^
  trg-c\runtime\src\trg_memory.c trg-c\runtime\src\trg_string.c ^
  trg-c\runtime\src\trg_value.c trg-c\runtime\src\trg_diagnostic.c ^
  trg-c\runtime\src\trg_platform.c trg-c\runtime\src\trg_lexer.c ^
  trg-c\runtime\src\trg_parser.c trg-c\runtime\tests\lexer_smoke.c -o build\trg-c-runtime\lexer-smoke.exe
if errorlevel 1 ( echo Lexer test build failed. & popd & exit /b 1 )
build\trg-c-runtime\lexer-smoke.exe
if errorlevel 1 ( echo Lexer tests failed. & popd & exit /b 1 )
gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include ^
  trg-c\runtime\src\trg_memory.c trg-c\runtime\src\trg_string.c ^
  trg-c\runtime\src\trg_value.c trg-c\runtime\src\trg_diagnostic.c ^
  trg-c\runtime\src\trg_platform.c trg-c\runtime\src\trg_lexer.c ^
  trg-c\runtime\src\trg_parser.c trg-c\runtime\tests\parser_smoke.c ^
  -o build\trg-c-runtime\parser-smoke.exe
if errorlevel 1 ( echo Parser test build failed. & popd & exit /b 1 )
build\trg-c-runtime\parser-smoke.exe
if errorlevel 1 ( echo Parser tests failed. & popd & exit /b 1 )
echo TRG C runtime, lexer and parser tests passed.
popd
endlocal
