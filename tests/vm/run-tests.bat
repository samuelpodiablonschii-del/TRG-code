@echo off
setlocal EnableExtensions
pushd "%~dp0\..\.." || exit /b 1
if not exist "TRGVM.exe" (
  echo Build the VM first with build-trgvm.bat
  popd
  exit /b 1
)
if exist ".trgvm-test" rmdir /s /q ".trgvm-test"
mkdir ".trgvm-test"
TRGVM.exe compile tests\vm\core.trg -o .trgvm-test\core.trgb
if errorlevel 1 goto :failed
TRGVM.exe run .trgvm-test\core.trgb > .trgvm-test\actual.txt
if errorlevel 1 goto :failed
fc /b tests\vm\core.expected .trgvm-test\actual.txt
if errorlevel 1 goto :failed
rmdir /s /q ".trgvm-test"
echo TRGVM core test passed.
popd
exit /b 0
:failed
echo TRGVM test failed.
popd
exit /b 1
