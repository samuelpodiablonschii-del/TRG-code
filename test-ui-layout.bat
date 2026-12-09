@echo off
setlocal
where g++ >nul 2>nul
if errorlevel 1 (
  echo ERROR: g++ was not found. Add MinGW to PATH.
  exit /b 1
)
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 "%~dp0TRG-UI-layout-tests.cpp" -o "%~dp0TRG-UI-layout-tests.exe"
if errorlevel 1 exit /b 1
"%~dp0TRG-UI-layout-tests.exe"
set "RESULT=%ERRORLEVEL%"
del "%~dp0TRG-UI-layout-tests.exe" >nul 2>nul
exit /b %RESULT%
