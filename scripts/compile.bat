@echo off
setlocal

set "SCRIPT_DIR=%~dp0"
for %%I in ("%SCRIPT_DIR%..") do set "ROOT_DIR=%%~fI"
set "BUILD_DIR=%ROOT_DIR%\build"
set "OUTPUT=%BUILD_DIR%\cpx.exe"

if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

gcc ^
  "%ROOT_DIR%\src\main.c" ^
  "%ROOT_DIR%\src\core\convert.c" ^
  "%ROOT_DIR%\src\core\detect.c" ^
  "%ROOT_DIR%\src\formats\image.c" ^
  -o "%OUTPUT%"

if errorlevel 1 (
  echo Build failed.
  exit /b 1
)

echo Build succeeded: "%OUTPUT%"
exit /b 0
