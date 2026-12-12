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
echo android-app\prank\build\outputs\apk\debug\prank-debug.apk
echo [INFO] Separate package: com.trg.studio.prank
echo [INFO] The real TRG Studio installation and project files are untouched.
pause
