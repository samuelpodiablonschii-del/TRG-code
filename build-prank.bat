@echo off
setlocal EnableExtensions EnableDelayedExpansion
cd /d "%~dp0"
title TRG Studio APK Build

echo ==========================================
echo       TRG STUDIO - MOBILE DEMO BUILD
echo ==========================================

if not exist "android-app\gradlew.bat" (
  echo [ERROR] Android Gradle wrapper not found.
  pause
  exit /b 1
)

rem Gradle 9 requires Java 17 or newer. Check configured and common JDK locations.
set "JAVA_HOME="
if defined JAVA_HOME call :check_java "%JAVA_HOME%"
if not defined JAVA_HOME if defined USERPROFILE call :check_java "%USERPROFILE%\.gradle\trg-bootstrap\jdk-17"
if not defined JAVA_HOME if defined ProgramFiles call :check_java "%ProgramFiles%\Android\Android Studio\jbr"
if not defined JAVA_HOME if defined LOCALAPPDATA call :check_java "%LOCALAPPDATA%\Programs\Android Studio\jbr"
if not defined JAVA_HOME if defined ProgramFiles(x86) call :check_java "%ProgramFiles(x86)%\Android\Android Studio\jbr"

rem Last fallback: accept Java from PATH only if it is version 17+.
if not defined JAVA_HOME (
  for /f "tokens=3" %%V in ('java -version 2^>^&1 ^| findstr /i "version"') do set "JAVA_VERSION=%%~V"
  for /f "tokens=1 delims=." %%V in ("!JAVA_VERSION!") do set "JAVA_MAJOR=%%V"
  if defined JAVA_MAJOR if !JAVA_MAJOR! GEQ 17 set "JAVA_HOME=PATH"
)

if not defined JAVA_HOME (
  echo [ERROR] Java 17 or newer was not found.
  echo Install JDK 17+ or Android Studio, then run this script again.
  echo Checked: %%USERPROFILE%%\.gradle\trg-bootstrap\jdk-17 and common Android Studio JBR paths.
  pause
  exit /b 1
)

if /i not "!JAVA_HOME!"=="PATH" (
  set "PATH=!JAVA_HOME!\bin;!PATH!"
  echo [INFO] Using Java: !JAVA_HOME!
) else (
  echo [INFO] Using Java 17+ from PATH.
)
java -version

echo.
echo [INFO] Building the separate Android demo app...
call "android-app\gradlew.bat" -p "android-app" :prank:assembleDebug
if errorlevel 1 (
  echo [ERROR] Android demo APK build failed.
  pause
  exit /b 1
)

echo.
if not exist "builds\prank" mkdir "builds\prank"
copy /y "prank-app\build\outputs\apk\debug\prank-debug.apk" "builds\prank\TRG-Studio.apk" >nul
if errorlevel 1 (
  echo [ERROR] Could not copy the APK to builds\prank\TRG-Studio.apk
  pause
  exit /b 1
)
echo [OK] APK created: builds\prank\TRG-Studio.apk
echo [INFO] Separate demo package: com.trg.studio.demo
echo [INFO] Real TRG Studio and its project files are untouched.
pause
exit /b 0

:check_java
if not exist "%~1\bin\java.exe" exit /b 0
set "JAVA_VERSION="
set "JAVA_MAJOR="
for /f "tokens=3" %%V in ('"%~1\bin\java.exe" -version 2^>^&1 ^| findstr /i "version"') do set "JAVA_VERSION=%%~V"
for /f "tokens=1 delims=." %%V in ("!JAVA_VERSION!") do set "JAVA_MAJOR=%%V"
if defined JAVA_MAJOR if !JAVA_MAJOR! GEQ 17 set "JAVA_HOME=%~1"
exit /b 0
