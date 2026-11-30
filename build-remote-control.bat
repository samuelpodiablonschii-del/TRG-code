@echo off
setlocal EnableExtensions
pushd "%~dp0" || exit /b 1
title TRG Remote - Build APK and EXE
set "MINGW=C:\mingw64\bin"
if exist "%MINGW%\g++.exe" set "PATH=%MINGW%;%PATH%"
if not exist "dist" mkdir "dist"

echo ============================================
echo          TRG REMOTE BUILD
echo ============================================
echo.

where g++.exe >nul 2>nul
if errorlevel 1 (
  echo ERROR: MinGW-w64 g++.exe is not on PATH.
  goto :failed
)

echo [1/2] Building Windows executable...
g++.exe -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ ^
  -DUNICODE -D_UNICODE -mwindows -municode ^
  "remote-control\windows\TRGRemote.cpp" ^
  -pthread -lws2_32 -lbcrypt -lgdiplus -lgdi32 -luser32 -lole32 ^
  -o "dist\TRG-Remote.exe"
if errorlevel 1 goto :failed

if not exist "android-app\gradlew.bat" (
  echo ERROR: Android Gradle wrapper not found.
  goto :failed
)

echo.
echo [2/2] Building Android APK...
pushd "android-app"
call gradlew.bat --no-daemon :remotecontrol:assembleDebug
set "GRADLE_RESULT=%ERRORLEVEL%"
popd
if not "%GRADLE_RESULT%"=="0" goto :failed

set "APK=android-app\remotecontrol\build\outputs\apk\debug\remotecontrol-debug.apk"
if not exist "%APK%" (
  echo ERROR: Gradle did not produce the expected APK:
  echo   %APK%
  goto :failed
)
copy /Y "%APK%" "dist\TRG-Remote.apk" >nul
if errorlevel 1 goto :failed

echo.
echo ============================================
echo             BUILD SUCCESSFUL
echo ============================================
echo   dist\TRG-Remote.exe
echo   dist\TRG-Remote.apk
echo.
popd
if not defined TRG_NO_PAUSE pause
endlocal
exit /b 0

:failed
echo.
echo ============================================
echo               BUILD FAILED
echo ============================================
echo Review the compiler or Gradle error above.
popd
if not defined TRG_NO_PAUSE pause
endlocal
exit /b 1
