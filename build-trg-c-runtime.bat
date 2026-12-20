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
set SOURCES=trg-c\runtime\src\trg_memory.c trg-c\runtime\src\trg_string.c trg-c\runtime\src\trg_value.c trg-c\runtime\src\trg_diagnostic.c trg-c\runtime\src\trg_platform.c trg-c\runtime\src\trg_lexer.c trg-c\runtime\src\trg_parser.c trg-c\runtime\src\trg_safety.c trg-c\runtime\src\trg_vm.c trg-c\runtime\src\trg_regex.c trg-c\runtime\src\trg_database.c trg-c\runtime\src\trg_network.c

gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include %SOURCES% trg-c\runtime\tests\runtime_smoke.c -lm -o build\trg-c-runtime\runtime-smoke.exe
if errorlevel 1 ( echo C runtime build failed. & popd & exit /b 1 )
build\trg-c-runtime\runtime-smoke.exe
if errorlevel 1 ( echo C runtime tests failed. & popd & exit /b 1 )

gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include %SOURCES% trg-c\runtime\tests\lexer_smoke.c -lm -o build\trg-c-runtime\lexer-smoke.exe
if errorlevel 1 ( echo Lexer test build failed. & popd & exit /b 1 )
build\trg-c-runtime\lexer-smoke.exe
if errorlevel 1 ( echo Lexer tests failed. & popd & exit /b 1 )

gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include %SOURCES% trg-c\runtime\tests\parser_smoke.c -lm -o build\trg-c-runtime\parser-smoke.exe
if errorlevel 1 ( echo Parser test build failed. & popd & exit /b 1 )
build\trg-c-runtime\parser-smoke.exe
if errorlevel 1 ( echo Parser tests failed. & popd & exit /b 1 )

gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include %SOURCES% trg-c\runtime\tests\safety_smoke.c -lm -o build\trg-c-runtime\safety-smoke.exe
if errorlevel 1 ( echo Safety test build failed. & popd & exit /b 1 )
build\trg-c-runtime\safety-smoke.exe
if errorlevel 1 ( echo Safety tests failed. & popd & exit /b 1 )

gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include %SOURCES% trg-c\runtime\tests\vm_smoke.c -lm -o build\trg-c-runtime\vm-smoke.exe
if errorlevel 1 ( echo VM test build failed. & popd & exit /b 1 )
build\trg-c-runtime\vm-smoke.exe
if errorlevel 1 ( echo VM tests failed. & popd & exit /b 1 )

gcc.exe -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c\runtime\include %SOURCES% trg-c\runtime\src\trg_cli.c -lm -o build\trg-c-runtime\trg-c.exe
if errorlevel 1 ( echo TRG-C CLI build failed. & popd & exit /b 1 )
build\trg-c-runtime\trg-c.exe --version
if errorlevel 1 ( echo TRG-C CLI version test failed. & popd & exit /b 1 )
set "CLI_OUTPUT="
for /f "delims=" %%A in ('build\trg-c-runtime\trg-c.exe run trg-c\runtime\tests\cli\smoke.trg') do set "CLI_OUTPUT=%%A"
if not "%CLI_OUTPUT%"=="23" ( echo TRG-C CLI source execution test failed: "%CLI_OUTPUT%" & popd & exit /b 1 )
build\trg-c-runtime\trg-c.exe compile trg-c\runtime\tests\cli\smoke.trg -o build\trg-c-runtime\cli-smoke.trgc
if errorlevel 1 ( echo TRG-C bytecode compile test failed. & popd & exit /b 1 )
set "BYTECODE_OUTPUT="
for /f "delims=" %%A in ('build\trg-c-runtime\trg-c.exe run build\trg-c-runtime\cli-smoke.trgc') do set "BYTECODE_OUTPUT=%%A"
if not "%BYTECODE_OUTPUT%"=="23" ( echo TRG-C bytecode execution test failed: "%BYTECODE_OUTPUT%" & popd & exit /b 1 )
del /q build\trg-c-runtime\cli-smoke.trgc 2>nul
build\trg-c-runtime\trg-c.exe build trg-c\runtime\tests\cli\smoke.trg -o build\trg-c-runtime\standalone.exe
if errorlevel 1 ( echo Standalone executable build failed. & popd & exit /b 1 )
set "STANDALONE_OUTPUT="
for /f "delims=" %%A in ('build\trg-c-runtime\standalone.exe') do set "STANDALONE_OUTPUT=%%A"
if not "%STANDALONE_OUTPUT%"=="23" ( echo Standalone executable smoke test failed: "%STANDALONE_OUTPUT%" & popd & exit /b 1 )
del /q build\trg-c-runtime\standalone.exe 2>nul

echo TRG C runtime, frontend, bytecode VM and CLI tests passed.
popd
endlocal
