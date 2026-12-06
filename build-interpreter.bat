@echo off
setlocal EnableExtensions
pushd "%~dp0" || exit /b 1
if exist "C:\mingw64\bin\g++.exe" set "PATH=C:\mingw64\bin;%PATH%"
if exist "C:\msys64\mingw64\bin\g++.exe" set "PATH=C:\msys64\mingw64\bin;%PATH%"
where g++.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: MinGW g++.exe was not found.
    popd
    endlocal
    exit /b 1
)
echo Building standalone TRG interpreter (no IDE source assets)...
g++ -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -mconsole -ffunction-sections -fdata-sections TRG-interpreter.cpp -Wl,--gc-sections -lcomdlg32 -lshell32 -lgdiplus -lgdi32 -luser32 -lwinhttp -lwinmm -ladvapi32 -loleacc -luuid -lole32 -loleaut32 -o TRG-interpreter.exe
if errorlevel 1 (
    echo BUILD FAILED
    popd
    endlocal
    exit /b 1
)
echo Building standalone TRGVM bytecode runtime...
g++ -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -Wall -Wextra -pedantic TRG-VM.cpp -o TRGVM.exe
if errorlevel 1 (
    echo TRGVM BUILD FAILED
    popd
    endlocal
    exit /b 1
)
echo Built TRG-interpreter.exe and TRGVM.exe
popd
endlocal
exit /b 0
