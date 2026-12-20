@echo off
setlocal
pushd "%~dp0\.." || exit /b 1
if exist "C:\mingw64\bin\g++.exe" set "PATH=C:\mingw64\bin;%PATH%"
if exist "C:\msys64\mingw64\bin\g++.exe" set "PATH=C:\msys64\mingw64\bin;%PATH%"
where g++.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: MinGW g++.exe was not found.
    popd
    exit /b 1
)
if not exist ".test-build" mkdir ".test-build"
g++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic "tests\audio_library.cpp" -o ".test-build\audio-library-test.exe"
if errorlevel 1 (
    echo AUDIO TEST BUILD FAILED
    popd
    exit /b 1
)
".test-build\audio-library-test.exe"
if errorlevel 1 (
    echo AUDIO TEST FAILED
    popd
    exit /b 1
)
echo TRG_AUDIO_TESTS_PASSED
popd
endlocal
