@echo off
setlocal EnableExtensions
pushd "%~dp0" || exit /b 1
call build-interpreter.bat
if errorlevel 1 (
    popd
    endlocal
    exit /b 1
)
copy /Y TRG-interpreter.exe TRG-console.exe >nul
echo Built TRG-interpreter.exe and compatibility copy TRG-console.exe
popd
endlocal
exit /b 0
