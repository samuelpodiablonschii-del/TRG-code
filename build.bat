@echo off
setlocal EnableExtensions
pushd "%~dp0" >nul 2>nul
if errorlevel 1 goto :failed_no_push

title TRG - Windows Desktop Builder
set "ROOT=%~dp0"
set "OUTPUT=%ROOT%TRG-build.exe"
set "RESOURCE_OBJ=%ROOT%trg-resource.o"
set "RESOURCE_RES=%ROOT%trg-resource.res"

echo ========================================
echo       TRG - WINDOWS DESKTOP BUILD
echo ========================================
echo.

for %%F in ("TRG.cpp" "TRG-Art.h" "TRG-UI.h" "EditorSources.h" "TRG-interpreter.cpp" "TRG-VM.cpp" "Checker.cpp" "TRG.rc" "trg.ico" "trg-game-engine\include\trg_game_engine.h" "trg-game-engine\src\trg_game_engine.cpp") do if not exist "%ROOT%%%~F" (
    echo ERROR: Required build file is missing: %%~F
    goto :failed
)

if exist "C:\mingw64\bin\g++.exe" set "PATH=C:\mingw64\bin;%PATH%"
if exist "C:\msys64\mingw64\bin\g++.exe" set "PATH=C:\msys64\mingw64\bin;%PATH%"

where g++.exe >nul 2>nul
if not errorlevel 1 goto :build_mingw

where cl.exe >nul 2>nul
if not errorlevel 1 goto :build_msvc

echo ERROR: No supported C++ compiler was found.
echo Install MinGW-w64 or open a Visual Studio Developer Command Prompt.
goto :failed

:build_mingw
echo Using MinGW:
where g++.exe
where windres.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: windres.exe was not found.
    goto :failed
)

echo.
echo [1/6] Compiling the TRG icon resource...
windres.exe "%ROOT%TRG.rc" -O coff -o "%RESOURCE_OBJ%"
if errorlevel 1 goto :failed

echo.
echo [2/6] Building TRG Studio...
g++.exe -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -mwindows -municode "%ROOT%TRG.cpp" "%RESOURCE_OBJ%" -lcomdlg32 -lshell32 -lgdiplus -lgdi32 -luser32 -lwinhttp -lwinspool -lwinmm -ladvapi32 -loleacc -luuid -lole32 -loleaut32 -o "%OUTPUT%"
if errorlevel 1 goto :failed
copy /Y "%OUTPUT%" "%ROOT%TRG.exe" >nul
if errorlevel 1 (
    echo WARNING: Could not update TRG.exe. Close TRG Studio and rebuild.
)

echo.
echo [3/6] Building UI-app.exe...
g++.exe -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -mwindows -municode -DTRG_FORCE_UI_APP "%ROOT%TRG.cpp" "%RESOURCE_OBJ%" -lcomdlg32 -lshell32 -lgdiplus -lgdi32 -luser32 -lwinhttp -lwinmm -ladvapi32 -loleacc -luuid -lole32 -loleaut32 -o "%ROOT%UI-app.exe"
if errorlevel 1 goto :failed

echo.
echo [4/6] Building Console-app.exe...
g++.exe -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -mwindows -municode -DTRG_FORCE_CONSOLE_APP "%ROOT%TRG.cpp" "%RESOURCE_OBJ%" -lcomdlg32 -lshell32 -lgdiplus -lgdi32 -luser32 -lwinhttp -lwinmm -ladvapi32 -loleacc -luuid -lole32 -loleaut32 -o "%ROOT%Console-app.exe"
if errorlevel 1 goto :failed

echo.
echo [5/6] Building Checker.exe...
g++.exe -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -mwindows -municode "%ROOT%Checker.cpp" "%RESOURCE_OBJ%" -lshell32 -luser32 -o "%ROOT%Checker.exe"
if errorlevel 1 goto :failed

echo.
echo [6/6] Building standalone TRG interpreter (no IDE source assets)...
g++.exe -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -mconsole -ffunction-sections -fdata-sections "%ROOT%TRG-interpreter.cpp" -Wl,--gc-sections -lcomdlg32 -lshell32 -lgdiplus -lgdi32 -luser32 -lwinhttp -lwinmm -ladvapi32 -loleacc -luuid -lole32 -loleaut32 -o "%ROOT%TRG-interpreter.exe"
if errorlevel 1 goto :failed

echo.
echo [7/7] Building TRGVM bytecode compiler/runtime...
g++.exe -std=c++17 -O2 -pipe -static -static-libgcc -static-libstdc++ -Wall -Wextra -pedantic "%ROOT%TRG-VM.cpp" -o "%ROOT%TRGVM.exe"
if errorlevel 1 goto :failed
goto :check_output

:build_msvc
echo Using Microsoft C++ compiler:
where cl.exe
where rc.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: rc.exe was not found. Use a Visual Studio Developer Command Prompt.
    goto :failed
)

echo.
echo [1/6] Compiling the TRG icon resource...
rc.exe /nologo /fo "%RESOURCE_RES%" "%ROOT%TRG.rc"
if errorlevel 1 goto :failed

echo.
echo [2/6] Building TRG Studio...
cl.exe /nologo /std:c++17 /EHsc /O2 /MT "%ROOT%TRG.cpp" "%RESOURCE_RES%" /link /SUBSYSTEM:WINDOWS comdlg32.lib shell32.lib gdiplus.lib user32.lib gdi32.lib winhttp.lib winspool.lib winmm.lib advapi32.lib oleacc.lib uuid.lib ole32.lib oleaut32.lib /OUT:"%OUTPUT%"
if errorlevel 1 goto :failed
copy /Y "%OUTPUT%" "%ROOT%TRG.exe" >nul
if errorlevel 1 (
    echo WARNING: Could not update TRG.exe. Close TRG Studio and rebuild.
)

echo.
echo [3/6] Building UI-app.exe...
cl.exe /nologo /std:c++17 /EHsc /O2 /MT /DTRG_FORCE_UI_APP "%ROOT%TRG.cpp" "%RESOURCE_RES%" /link /SUBSYSTEM:WINDOWS comdlg32.lib shell32.lib gdiplus.lib user32.lib gdi32.lib winhttp.lib winmm.lib advapi32.lib oleacc.lib uuid.lib ole32.lib oleaut32.lib /OUT:"%ROOT%UI-app.exe"
if errorlevel 1 goto :failed

echo.
echo [4/6] Building Console-app.exe...
cl.exe /nologo /std:c++17 /EHsc /O2 /MT /DTRG_FORCE_CONSOLE_APP "%ROOT%TRG.cpp" "%RESOURCE_RES%" /link /SUBSYSTEM:WINDOWS comdlg32.lib shell32.lib gdiplus.lib user32.lib gdi32.lib winhttp.lib winmm.lib advapi32.lib oleacc.lib uuid.lib ole32.lib oleaut32.lib /OUT:"%ROOT%Console-app.exe"
if errorlevel 1 goto :failed

echo.
echo [5/6] Building Checker.exe...
cl.exe /nologo /std:c++17 /EHsc /O2 /MT "%ROOT%Checker.cpp" "%RESOURCE_RES%" /link /SUBSYSTEM:WINDOWS shell32.lib user32.lib /OUT:"%ROOT%Checker.exe"
if errorlevel 1 goto :failed

echo.
echo [6/6] Building standalone TRG interpreter (no IDE source assets)...
cl.exe /nologo /std:c++17 /EHsc /O2 /MT /Gy /Gw "%ROOT%TRG-interpreter.cpp" /link /OPT:REF /SUBSYSTEM:CONSOLE comdlg32.lib shell32.lib gdiplus.lib user32.lib gdi32.lib winhttp.lib winmm.lib advapi32.lib oleacc.lib uuid.lib ole32.lib oleaut32.lib /OUT:"%ROOT%TRG-interpreter.exe"
if errorlevel 1 goto :failed

echo.
echo [7/7] Building TRGVM bytecode compiler/runtime...
cl.exe /nologo /std:c++17 /EHsc /O2 /MT "%ROOT%TRG-VM.cpp" /link /SUBSYSTEM:CONSOLE /OUT:"%ROOT%TRGVM.exe"
if errorlevel 1 goto :failed

:check_output
for %%F in ("%ROOT%TRG-build.exe" "%ROOT%TRG.exe" "%ROOT%UI-app.exe" "%ROOT%Console-app.exe" "%ROOT%Checker.exe" "%ROOT%TRG-interpreter.exe" "%ROOT%TRGVM.exe") do (
    if not exist "%%~F" (
        echo ERROR: The build did not produce %%~nxF.
        goto :failed
    )
    for %%S in ("%%~F") do if %%~zS LEQ 0 (
        echo ERROR: %%~nxF is empty.
        goto :failed
    )
)

echo.
echo ========================================
echo           BUILD SUCCESSFUL
echo ========================================
echo Created:
echo   %ROOT%Checker.exe
echo   %ROOT%UI-app.exe
echo   %ROOT%Console-app.exe
echo   %ROOT%TRG-interpreter.exe  (legacy source interpreter; no IDE assets)
echo   %ROOT%TRGVM.exe  (portable bytecode compiler and VM)
echo   %ROOT%TRG.exe  (editor)
echo.
echo Double-click a .trg file after installing the file handler.
goto :success

:failed
echo.
echo ========================================
echo             BUILD FAILED
echo ========================================
echo The build output above contains the compiler error.
popd
if not defined CI if not defined TRG_NO_PAUSE pause
endlocal
exit /b 1

:success
popd
if not defined CI if not defined TRG_NO_PAUSE pause
endlocal
exit /b 0

:failed_no_push
echo ERROR: Could not enter the TRG repository folder.
if not defined CI if not defined TRG_NO_PAUSE pause
endlocal
exit /b 1
