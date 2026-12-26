@echo off
setlocal EnableExtensions
cd /d "%~dp0"
where cmake.exe >nul 2>nul
if errorlevel 1 (
  echo ERROR: CMake was not found on PATH.
  exit /b 1
)
echo Configuring TRG Game Engine with Jolt Physics and raylib...
cmake -S trg-game-engine -B build\game-engine -DCMAKE_BUILD_TYPE=Release -DTRG_GAME_ENGINE_WITH_JOLT=ON -DTRG_GAME_ENGINE_WITH_RAYLIB=ON -DTRG_GAME_ENGINE_BUILD_TESTS=ON
if errorlevel 1 exit /b 1
cmake --build build\game-engine --config Release --parallel
if errorlevel 1 exit /b 1
ctest --test-dir build\game-engine -C Release --output-on-failure
if errorlevel 1 exit /b 1
echo TRG Game Engine build and tests completed.
