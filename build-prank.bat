@echo off
setlocal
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

rem Find an installed JDK without executing paths containing spaces in FOR commands.
set "JAVA_HOME="
if exist "%USERPROFILE%\.gradle\trg-bootstrap\jdk-17\bin\java.exe" set "JAVA_HOME=%USERPROFILE%\.gradle\trg-bootstrap\jdk-17"
if not defined JAVA_HOME if exist "%ProgramFiles%\Android\Android Studio\jbr\bin\java.exe" set "JAVA_HOME=%ProgramFiles%\Android\Android Studio\jbr"
if not defined JAVA_HOME if exist "%ProgramFiles%\Android\Android Studio\jre\bin\java.exe" set "JAVA_HOME=%ProgramFiles%\Android\Android Studio\jre"
if not defined JAVA_HOME if exist "%LOCALAPPDATA%\Programs\Android Studio\jbr\bin\java.exe" set "JAVA_HOME=%LOCALAPPDATA%\Programs\Android Studio\jbr"

if defined JAVA_HOME goto java_found

rem Use PATH only if it points to a working Java installation.
where java >nul 2>nul
if errorlevel 1 goto no_java
set "JAVA_HOME=PATH"

:java_found
if /i not "%JAVA_HOME%"=="PATH" (
  set "PATH=%JAVA_HOME%\bin;%PATH%"
  echo [INFO] Using Java from "%JAVA_HOME%"
) else (
  echo [INFO] Using Java found on PATH.
)
java -version
echo.
echo [INFO] Gradle will verify that Java 17 or newer is active.
call "android-app\gradlew.bat" -p "android-app" :prank:assembleDebug
if errorlevel 1 (
  echo [ERROR] Android demo APK build failed.
  echo [HINT] If Gradle still reports Java 8, install JDK 17+ or set JAVA_HOME to its folder.
  pause
  exit /b 1
)

if not exist "builds\prank" mkdir "builds\prank"
copy /y "prank-app\build\outputs\apk\debug\prank-debug.apk" "builds\prank\TRG-Studio.apk" >nul
if errorlevel 1 (
  echo [ERROR] Could not copy the APK to builds\prank\TRG-Studio.apk
  pause
  exit /b 1
)
echo.
echo [OK] APK created: builds\prank\TRG-Studio.apk
echo [INFO] Separate demo package: com.trg.studio.demo
echo [INFO] Real TRG Studio and its project files are untouched.
pause
exit /b 0

:no_java
echo [ERROR] Java was not found.
echo Install JDK 17 or newer, or install Android Studio with its bundled JBR.
echo You can also set JAVA_HOME to your JDK folder before running this script.
pause
exit /b 1
