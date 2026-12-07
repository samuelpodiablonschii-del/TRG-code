@echo off
setlocal
pushd "%~dp0" || exit /b 1
where g++.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: MinGW g++.exe was not found.
    popd
    exit /b 1
)
where gcc.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: MinGW gcc.exe is required by the C API header tests.
    popd
    exit /b 1
)
echo Building dependency-free TRGVM console runtime...
g++.exe -std=c++17 -O2 -Wall -Wextra -Wpedantic TRG-VM.cpp -o TRGVM.exe
if errorlevel 1 (
    echo BUILD FAILED
    popd
    exit /b 1
)
echo Running TRGVM regression tests...
if not exist tests\vm\run-tests.bat (
    echo ERROR: tests\vm\run-tests.bat is missing.
    popd
    exit /b 1
)
call tests\vm\run-tests.bat
if errorlevel 1 (
    echo TESTS FAILED
    popd
    exit /b 1
)
echo Portable TRGVM build and tests passed.
echo Usage: TRGVM.exe compile program.trg -o program.trgb
echo        TRGVM.exe run program.trgb
popd
endlocal
exit /b 0
