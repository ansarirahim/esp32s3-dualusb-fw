@echo off
REM ============================================================================
REM ESP32-S3 Dual USB Firmware - Build Script
REM ============================================================================
REM This script:
REM   1. Handles paths with spaces correctly
REM   2. Auto-installs missing dependencies (led_strip, nvs_flash)
REM   3. Performs clean build with proper error handling
REM   4. Works in both CMD and PowerShell environments
REM ============================================================================

setlocal enabledelayedexpansion

REM Get the directory where this script is located
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

echo.
echo ============================================================================
echo ESP32-S3 Dual USB Firmware - Build Script
echo ============================================================================
echo.

REM ============================================================================
REM Step 1: Source ESP-IDF environment
REM ============================================================================
echo [1/5] Sourcing ESP-IDF environment...

REM Detect IDF_PATH from common locations
if exist "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5\export.bat" (
    set "IDF_PATH=C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5"
) else if exist "%USERPROFILE%\esp-idf\export.bat" (
    set "IDF_PATH=%USERPROFILE%\esp-idf"
) else if exist "C:\esp-idf\export.bat" (
    set "IDF_PATH=C:\esp-idf"
) else (
    echo ERROR: ESP-IDF not found in expected locations
    echo Please set IDF_PATH environment variable or install ESP-IDF
    exit /b 1
)

echo Using IDF_PATH: !IDF_PATH!

REM Source the ESP-IDF environment
call "!IDF_PATH!\export.bat" >nul 2>&1
if errorlevel 1 (
    echo ERROR: Failed to source ESP-IDF environment from !IDF_PATH!
    exit /b 1
)

echo ✓ ESP-IDF environment sourced successfully
echo.

REM ============================================================================
REM Step 2: Verify idf.py is available
REM ============================================================================
echo [2/5] Verifying idf.py availability...

idf.py --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: idf.py not found in PATH
    exit /b 1
)

for /f "tokens=*" %%A in ('idf.py --version 2^>nul') do set IDF_VERSION=%%A
echo ✓ idf.py available: !IDF_VERSION!
echo.

REM ============================================================================
REM Step 3: Auto-install missing dependencies
REM ============================================================================
echo [3/5] Checking and installing dependencies...

REM Remove old dependencies.lock to force regeneration
if exist "dependencies.lock" (
    echo   - Removing old dependencies.lock for regeneration
    del /q "dependencies.lock" >nul 2>&1
)

REM Install dependencies using idf.py add-dependency
echo   - Installing espressif/led_strip...
idf.py add-dependency espressif/led_strip 2>nul
if errorlevel 1 (
    echo   ⚠ Warning: Could not add led_strip (may already be in idf_component.yml)
) else (
    echo   ✓ led_strip dependency added
)

echo   - Installing espressif/nvs_flash...
idf.py add-dependency espressif/nvs_flash 2>nul
if errorlevel 1 (
    echo   ⚠ Warning: Could not add nvs_flash (may already be in idf_component.yml)
) else (
    echo   ✓ nvs_flash dependency added
)

echo ✓ Dependencies checked
echo.

REM ============================================================================
REM Step 4: Clean and build firmware
REM ============================================================================
echo [4/5] Building firmware...
echo   - Running: idf.py fullclean
idf.py fullclean >nul 2>&1

echo   - Running: idf.py build
idf.py build
if errorlevel 1 (
    echo.
    echo ERROR: Build failed!
    echo Please check the error messages above
    exit /b 1
)

echo.
echo ✓ Build completed successfully
echo.

REM ============================================================================
REM Step 5: Verify binary was created
REM ============================================================================
echo [5/5] Verifying build output...

if exist "build\esp32s3_dualusb_fw.bin" (
    for /f "tokens=*" %%A in ('dir /b build\esp32s3_dualusb_fw.bin ^| findstr /R ".*"') do (
        for %%B in (build\esp32s3_dualusb_fw.bin) do set SIZE=%%~zB
    )
    echo ✓ Binary created: build\esp32s3_dualusb_fw.bin
    echo ✓ Binary size: !SIZE! bytes
) else (
    echo ERROR: Binary not found at build\esp32s3_dualusb_fw.bin
    exit /b 1
)

echo.
echo ============================================================================
echo ✅ BUILD SUCCESSFUL!
echo ============================================================================
echo.
echo Next steps:
echo   1. Flash firmware: flash-now.bat COM11
echo   2. Monitor output: idf.py -p COM11 monitor
echo.

exit /b 0

