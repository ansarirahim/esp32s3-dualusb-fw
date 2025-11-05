@echo off
REM Setup script that sources ESP-IDF environment and runs setup-dependencies.bat

setlocal enabledelayedexpansion

REM Get the directory where this script is located
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

REM Source ESP-IDF environment
echo Sourcing ESP-IDF environment...
call "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5\export.bat"

if errorlevel 1 (
    echo ERROR: Failed to source ESP-IDF environment
    exit /b 1
)

echo ESP-IDF environment sourced successfully
echo.

REM Verify idf.py is available
idf.py --version
if errorlevel 1 (
    echo ERROR: idf.py not found in PATH
    exit /b 1
)

echo.
echo Cleaning build directory...
idf.py fullclean
if errorlevel 1 (
    echo WARNING: fullclean failed, continuing anyway
)

echo.
echo Running setup-dependencies.bat...
call setup-dependencies.bat

exit /b %errorlevel%

