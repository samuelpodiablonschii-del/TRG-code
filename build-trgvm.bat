@echo off
setlocal EnableExtensions
pushd "%~dp0" || exit /b 1
if exist "C:\mingw64\bin\g++.exe" set "PATH=C:\mingw64\bin;%PATH%"
if exist "C:\msys64\mingw64\bin\g++.exe" set "PATH=C:\msys64\mingw64\bin;%PATH%"
where g++.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: MinGW-w64 g++.exe was not found.
    popd
    endlocal
    exit /b 1
)
echo Building portable TRG bytecode compiler and VM...
g++.exe -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -Wall -Wextra -pedantic TRG-VM.cpp -o TRGVM.exe
if errorlevel 1 (
    echo BUILD FAILED
    popd
    endlocal
    exit /b 1
)
echo Built TRGVM.exe
echo Compile: TRGVM.exe compile program.trg
echo Run:     TRGVM.exe run program.trgb
popd
endlocal
exit /b 0
