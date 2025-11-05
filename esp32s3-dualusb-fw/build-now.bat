@echo off
REM Build script for ESP32-S3 Dual USB Firmware

setlocal enabledelayedexpansion

REM Get the directory where this script is located
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

REM Source ESP-IDF environment using full path with quotes
echo Sourcing ESP-IDF environment...
for /f "delims=" %%A in ('cd') do set CURRENT_DIR=%%A

REM Use the export.bat file directly
call "%USERPROFILE%\.espressif\idf_cmd_init.bat"

REM Alternative: Set IDF_PATH and source export.bat
set IDF_PATH=C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5
call "%IDF_PATH%\export.bat"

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
echo Building firmware...
idf.py build

if errorlevel 1 (
    echo ERROR: Build failed
    exit /b 1
)

echo.
echo ✅ Build successful!
echo Binary: build\esp32s3-dualusb-fw.bin

exit /b 0

