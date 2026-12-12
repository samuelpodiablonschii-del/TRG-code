@echo off
setlocal
cd /d "%~dp0"
title TRG Prank Build
where g++ >nul 2>nul
if errorlevel 1 (
  echo [ERROR] MinGW g++ was not found on PATH.
  pause
  exit /b 1
)
if not exist "builds\prank" mkdir "builds\prank"
echo ==========================================
echo          TRG PRANK BUILD
echo ==========================================
echo [INFO] Building isolated prank simulator...
g++ -std=c++17 -O2 -Wall -Wextra "prank\prank.cpp" -o "builds\prank\TRG-Prank.exe"
if errorlevel 1 (
  echo [ERROR] Prank simulator build failed.
  pause
  exit /b 1
)
echo [OK] Built builds\prank\TRG-Prank.exe
echo [INFO] Normal TRG build and interpreter were not changed.
echo.
choice /c YN /n /m "Run the prank simulator now? [Y/N] "
if errorlevel 2 exit /b 0
"builds\prank\TRG-Prank.exe"
exit /b %errorlevel%
