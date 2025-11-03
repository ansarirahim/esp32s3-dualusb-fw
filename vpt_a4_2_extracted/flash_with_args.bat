@echo off
REM Flash ESP32-S3 using flash_args file for guaranteed correct offsets
REM Usage: flash_with_args.bat [COM_PORT]
REM Default: COM5

setlocal enabledelayedexpansion

set PORT=%1
if "%PORT%"=="" set PORT=COM5
set BAUD=921600

echo.
echo ╔═══════════════════════════════════════════════════════════════╗
echo ║  ESP32-S3 Dual USB Firmware Flash (vPT-A4.2)                 ║
echo ║  Using flash_args for guaranteed correct offsets             ║
echo ╚═══════════════════════════════════════════════════════════════╝
echo.
echo Port: %PORT%
echo Baud: %BAUD%
echo.

REM Check if build/flash_args exists
if not exist "build\flash_args" (
    echo ERROR: build\flash_args not found!
    echo Please run: idf.py build
    exit /b 1
)

echo Erasing flash...
esptool.py --chip esp32s3 --port %PORT% erase_flash
if errorlevel 1 (
    echo ERROR: Flash erase failed!
    exit /b 1
)

echo.
echo Writing firmware using flash_args...
esptool.py --chip esp32s3 --port %PORT% --baud %BAUD% write_flash @build\flash_args
if errorlevel 1 (
    echo ERROR: Flash write failed!
    exit /b 1
)

echo.
echo ╔═══════════════════════════════════════════════════════════════╗
echo ║  Flash complete! Monitoring boot output...                   ║
echo ╚═══════════════════════════════════════════════════════════════╝
echo.

REM Create logs directory if it doesn't exist
if not exist "artifacts\logs" mkdir artifacts\logs

REM Monitor boot output
idf.py -p %PORT% monitor > artifacts\logs\boot.log 2>&1

echo.
echo Boot log saved to: artifacts\logs\boot.log
echo.

