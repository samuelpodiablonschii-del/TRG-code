@echo off
setlocal
cd /d "%~dp0"
title TRG Studio Prank APK Build

echo ==========================================
echo       TRG STUDIO - MOBILE PRANK BUILD
echo ==========================================
if not exist "android-app\gradlew.bat" (
  echo [ERROR] Android Gradle wrapper not found.
  pause
  exit /b 1
)

echo [INFO] Building the separate Android prank app...
call "android-app\gradlew.bat" -p "android-app" :prank:assembleDebug
if errorlevel 1 (
  echo [ERROR] Android prank APK build failed.
  pause
  exit /b 1
)

echo.
echo [OK] APK created:
if not exist "builds\prank" mkdir "builds\prank"
copy /y "prank-app\build\outputs\apk\debug\prank-debug.apk" "builds\prank\TRG-Studio.apk" >nul
if errorlevel 1 (
  echo [ERROR] Could not copy the APK to builds\prank\TRG-Studio.apk
  pause
  exit /b 1
)
echo builds\prank\TRG-Studio.apk
echo [INFO] Separate demo package: com.trg.studio.demo
echo [INFO] App label and launcher icon match TRG Studio.
echo [INFO] Real TRG Studio and its project files are untouched.
pause
