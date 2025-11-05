@echo off
REM ============================================================================
REM ESP32-S3 Dual USB Firmware - Flash Script
REM ============================================================================
REM Usage: flash-now.bat [COM_PORT]
REM Example: flash-now.bat COM11
REM ============================================================================

setlocal enabledelayedexpansion

REM Get the directory where this script is located
set SCRIPT_DIR=%~dp0
cd /d "%SCRIPT_DIR%"

REM ============================================================================
REM Parse command line arguments
REM ============================================================================
set COM_PORT=%1

if "!COM_PORT!"=="" (
    echo.
    echo ERROR: COM port not specified
    echo.
    echo Usage: flash-now.bat [COM_PORT]
    echo Example: flash-now.bat COM11
    echo.
    exit /b 1
)

echo.
echo ============================================================================
echo ESP32-S3 Dual USB Firmware - Flash Script
echo ============================================================================
echo.
echo Target COM Port: !COM_PORT!
echo.

REM ============================================================================
REM Step 1: Verify binary exists
REM ============================================================================
echo [1/4] Verifying firmware binary...

if not exist "build\esp32s3_dualusb_fw.bin" (
    echo ERROR: Firmware binary not found at build\esp32s3_dualusb_fw.bin
    echo Please run build-now.bat first
    exit /b 1
)

for %%B in (build\esp32s3_dualusb_fw.bin) do set SIZE=%%~zB
echo ✓ Binary found: build\esp32s3_dualusb_fw.bin (!SIZE! bytes)
echo.

REM ============================================================================
REM Step 2: Source ESP-IDF environment
REM ============================================================================
echo [2/4] Sourcing ESP-IDF environment...

REM Detect IDF_PATH from common locations
if exist "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5\export.bat" (
    set "IDF_PATH=C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5"
) else if exist "%USERPROFILE%\esp-idf\export.bat" (
    set "IDF_PATH=%USERPROFILE%\esp-idf"
) else if exist "C:\esp-idf\export.bat" (
    set "IDF_PATH=C:\esp-idf"
) else (
    echo ERROR: ESP-IDF not found in expected locations
    exit /b 1
)

call "!IDF_PATH!\export.bat" >nul 2>&1
if errorlevel 1 (
    echo ERROR: Failed to source ESP-IDF environment
    exit /b 1
)

echo ✓ ESP-IDF environment sourced
echo.

REM ============================================================================
REM Step 3: Kill any existing serial monitor connections
REM ============================================================================
echo [3/4] Preparing device...

taskkill /F /IM python.exe >nul 2>&1
timeout /t 1 >nul

echo ✓ Device ready
echo.

REM ============================================================================
REM Step 4: Flash firmware
REM ============================================================================
echo [4/4] Flashing firmware to !COM_PORT!...
echo.

idf.py -p !COM_PORT! flash

if errorlevel 1 (
    echo.
    echo ERROR: Flash failed!
    echo Please check:
    echo   1. COM port is correct (!COM_PORT!)
    echo   2. Device is connected and powered
    echo   3. Device is in bootloader mode
    exit /b 1
)

echo.
echo ============================================================================
echo ✅ FLASH SUCCESSFUL!
echo ============================================================================
echo.
echo Next steps:
echo   1. Monitor output: idf.py -p !COM_PORT! monitor
echo   2. Or press RESET button on device to start
echo.

exit /b 0

