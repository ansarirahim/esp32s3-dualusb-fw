@echo off
REM Phase 1 Test Runner - RGB Auto-Probe on COM14 (GPIO38)

setlocal enabledelayedexpansion

set PORT=COM14
set PROJECT_DIR=C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
set IDF_PATH=C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5
set LOG_DIR=%PROJECT_DIR%\tests\logs

echo.
echo ========================================
echo Phase 1: RGB Auto-Probe Validation
echo Target: GPIO38 on %PORT%
echo ========================================
echo.

REM Source ESP-IDF environment
echo [1/5] Sourcing ESP-IDF environment...
call "%IDF_PATH%\export.bat"
echo.

REM Navigate to project
echo [2/5] Navigating to project...
cd /d "%PROJECT_DIR%"
echo Current directory: %cd%
echo.

REM Verify branch
echo [3/5] Verifying branch...
for /f "tokens=*" %%i in ('git rev-parse --abbrev-ref HEAD') do set BRANCH=%%i
echo Current branch: %BRANCH%
echo.

REM Erase flash
echo [4/5] Erasing flash on %PORT%...
idf.py -p %PORT% erase_flash > "%LOG_DIR%\com14_erase.txt" 2>&1
if errorlevel 1 (
    echo ERROR: Failed to erase flash
    exit /b 1
)
echo Flash erased successfully
echo.

REM Build
echo [5/5] Building firmware...
idf.py build > "%LOG_DIR%\com14_build.txt" 2>&1
if errorlevel 1 (
    echo ERROR: Build failed
    exit /b 1
)
echo Build successful
echo.

REM Flash and monitor
echo Flashing and monitoring on %PORT%...
echo Capturing output to: %LOG_DIR%\com14_rgb_autoprobe.txt
echo Press Ctrl+C to stop monitoring after seeing 'Using RGB GPIO: 38'
echo.

idf.py -p %PORT% flash monitor > "%LOG_DIR%\com14_rgb_autoprobe.txt" 2>&1

echo.
echo ========================================
echo Phase 1 Test Complete
echo ========================================
echo.

REM Check results
echo Checking for success indicators...
findstr /C:"Detected GPIO: 38" "%LOG_DIR%\com14_rgb_autoprobe.txt" > nul
if errorlevel 1 (
    echo WARNING: GPIO38 detection not found in logs
) else (
    echo SUCCESS: GPIO38 detected!
)

findstr /C:"Using RGB GPIO: 38" "%LOG_DIR%\com14_rgb_autoprobe.txt" > nul
if errorlevel 1 (
    echo WARNING: RGB GPIO usage not found in logs
) else (
    echo SUCCESS: RGB GPIO 38 in use!
)

echo.
echo Log files created:
dir "%LOG_DIR%\com14_*"

echo.
echo Next steps:
echo 1. Review logs in %LOG_DIR%
echo 2. Power-cycle the board to verify NVS fast-path
echo 3. Proceed to Phase 2 after soldering RGB pad on Board 2

endlocal

