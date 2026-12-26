@echo off
setlocal
cd /d "%~dp0\..\.."
if not defined CXX set "CXX=g++"
%CXX% -std=c++17 -O3 -Wall -Wextra -Wpedantic -I. tests\pixel_buffer\pixel_buffer_tests.cpp -o "%TEMP%\trg-pixel-buffer-tests.exe"
if errorlevel 1 exit /b 1
"%TEMP%\trg-pixel-buffer-tests.exe"
if errorlevel 1 exit /b 1
echo TRG pixel-buffer SIMD and bounds tests passed.
