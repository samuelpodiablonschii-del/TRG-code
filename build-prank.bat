@echo off
setlocal
cd /d "%~dp0"
title TRG Studio APK Build

echo ==========================================
echo       TRG STUDIO - MOBILE DEMO BUILD
echo ==========================================

rem Locate the Android SDK without hardcoding a user-specific path.
if not defined ANDROID_HOME if defined ANDROID_SDK_ROOT set "ANDROID_HOME=%ANDROID_SDK_ROOT%"
if not defined ANDROID_HOME if defined LOCALAPPDATA if exist "%LOCALAPPDATA%\Android\Sdk\platform-tools\adb.exe" set "ANDROID_HOME=%LOCALAPPDATA%\Android\Sdk"
if not defined ANDROID_SDK_ROOT if defined ANDROID_HOME set "ANDROID_SDK_ROOT=%ANDROID_HOME%"
if defined ANDROID_HOME (
  echo [INFO] Using Android SDK: "%ANDROID_HOME%"
) else (
  echo [ERROR] Android SDK was not found.
  echo Install it with Android Studio or set ANDROID_HOME to your SDK folder.
  echo Typical location: %%LOCALAPPDATA%%\Android\Sdk
  pause
  exit /b 1
)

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
  echo [HINT] Check that ANDROID_HOME points to a valid Android SDK and Java 17+ is active.
  pause
  exit /b 1
)

if not exist "builds\prank" mkdir "builds\prank"
set "APK_SOURCE="
for %%F in ("prank-app\build\outputs\apk\debug\*.apk") do if exist "%%~fF" set "APK_SOURCE=%%~fF"
if not defined APK_SOURCE (
  echo [ERROR] Gradle completed but no debug APK was found.
  pause
  exit /b 1
)
copy /y "%APK_SOURCE%" "builds\prank\TRG-Studio-Demo.apk" >nul
if errorlevel 1 (
  echo [ERROR] Could not copy the APK to builds\prank\TRG-Studio-Demo.apk
  pause
  exit /b 1
)
echo.
echo [OK] APK created: builds\prank\TRG-Studio-Demo.apk
echo [INFO] Separate demo package: com.trg.studio.demo
echo [INFO] Uses the real TRG Studio Android UI, editor and native interpreter.
echo [INFO] Import/export are disabled in this demo build.
echo [INFO] Real TRG Studio and its project files are untouched.
pause
exit /b 0

:no_java
echo [ERROR] Java was not found.
echo Install JDK 17 or newer, or install Android Studio with its bundled JBR.
echo You can also set JAVA_HOME to your JDK folder before running this script.
pause
exit /b 1
