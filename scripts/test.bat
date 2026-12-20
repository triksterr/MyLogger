@echo off
setlocal EnableExtensions

set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Debug"
if /I not "%CONFIG%"=="Debug" if /I not "%CONFIG%"=="Release" (
    echo [ERROR] Usage: %~nx0 [Debug^|Release]
    exit /b 2
)

for %%I in ("%~dp0..") do set "ROOT=%%~fI"
set "BUILD=%ROOT%\build"
set "LOGS=%BUILD%\logs"
if not exist "%LOGS%" mkdir "%LOGS%"
set "LOG=%LOGS%\test_%CONFIG%.log"

if not exist "%BUILD%\CMakeCache.txt" call "%~dp0configure.bat" "%CONFIG%"
if errorlevel 1 exit /b 1
call "%~dp0build.bat" "%CONFIG%"
if errorlevel 1 exit /b 1

echo [INFO] Running tests (%CONFIG%)...
ctest --test-dir "%BUILD%" -C "%CONFIG%" --output-on-failure > "%LOG%" 2>&1
set "RC=%ERRORLEVEL%"
if not "%RC%"=="0" (
    echo [ERROR] Tests failed, exit code %RC%. Log: "%LOG%"
    type "%LOG%"
    exit /b %RC%
)

echo [OK] Tests passed. Log: "%LOG%"
exit /b 0
