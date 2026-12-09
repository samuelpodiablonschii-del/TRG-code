@echo off
setlocal
cd /d "%~dp0.."
where g++ >nul 2>nul
if errorlevel 1 (
    echo ERROR: g++ was not found on PATH.
    exit /b 1
)
if not exist "build" mkdir "build"
g++ -std=c++17 -Wall -Wextra -Werror -pedantic "tests\ui_contract.cpp" -o "build\trg-ui-contract-tests.exe"
if errorlevel 1 exit /b 1
"build\trg-ui-contract-tests.exe"
if errorlevel 1 exit /b 1
echo TRG UI contract tests passed.
