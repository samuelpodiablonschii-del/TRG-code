@echo off
setlocal EnableExtensions
pushd "%~dp0" >nul 2>nul
if errorlevel 1 goto :failed

title TRG - Linux Builder
set "ROOT=%~dp0"
set "WSL_ROOT="

echo ========================================
echo          TRG - LINUX BUILD
echo ========================================
echo.
echo This build uses WSL and the Linux g++ compiler.
echo The Windows desktop editor is not cross-compiled.
echo.

where wsl.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: WSL was not found. Install and configure WSL first.
    goto :failed
)

for /f "delims=" %%P in ('wsl.exe wslpath -a "%ROOT%" 2^>nul') do set "WSL_ROOT=%%P"
if not defined WSL_ROOT (
    echo ERROR: Could not convert the project path for WSL.
    goto :failed
)

if not exist "%ROOT%trg-linux-launcher.cpp" (
    echo ERROR: trg-linux-launcher.cpp is missing.
    goto :failed
)
if not exist "%ROOT%TRG.cpp" (
    echo ERROR: TRG.cpp is missing.
    goto :failed
)
if not exist "%ROOT%EditorSources.h" (
    echo ERROR: EditorSources.h is missing.
    goto :failed
)

echo Checking the WSL C++ compiler...
wsl.exe bash -lc "command -v g++ >/dev/null 2>&1"
if errorlevel 1 (
    echo ERROR: g++ is not installed inside WSL.
    echo Install the standard build tools in your Linux distribution.
    goto :failed
)

echo.
echo [1/2] Building libtrg.so...
wsl.exe bash -lc "cd '%WSL_ROOT%' && g++ -std=c++17 -O2 -pipe -fPIC -shared -pthread -DTRG_BUILD_SHARED TRG.cpp -o libtrg.so $(pkg-config --cflags --libs sdl2 SDL2_ttf)"
if errorlevel 1 goto :failed

echo.
echo [2/2] Building the Linux command-line launcher...
wsl.exe bash -lc "cd '%WSL_ROOT%' && g++ -std=c++17 -O2 -pipe -pthread trg-linux-launcher.cpp -L. -ltrg -Wl,-rpath,'$ORIGIN' -o trg-linux && chmod +x trg-linux"
if errorlevel 1 goto :failed

echo.
echo ========================================
echo           LINUX BUILD SUCCESSFUL
echo ========================================
echo Created:
echo   libtrg.so
echo   trg-linux
echo.
echo Run from WSL/Linux:
echo   ./trg-linux your-program.trg
echo.
echo Keep libtrg.so beside trg-linux.
goto :success

:failed
echo.
echo ========================================
echo             LINUX BUILD FAILED
echo ========================================
echo Check the WSL/compiler error above.
popd
if not defined CI if not defined TRG_NO_PAUSE pause
endlocal
exit /b 1

:success
popd
if not defined CI if not defined TRG_NO_PAUSE pause
endlocal
exit /b 0
