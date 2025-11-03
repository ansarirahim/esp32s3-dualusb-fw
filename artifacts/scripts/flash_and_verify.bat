@echo off
REM Flash and verify ESP32-S3 Dual USB Firmware
REM Usage: flash_and_verify.bat [PORT] [BAUD]
REM Example: flash_and_verify.bat COM5 921600

setlocal enabledelayedexpansion

set PORT=%1
if "%PORT%"=="" set PORT=COM5

set BAUD=%2
if "%BAUD%"=="" set BAUD=921600

echo.
echo ==========================================
echo ESP32-S3 Dual USB Firmware - Flash ^& Verify
echo ==========================================
echo Port: %PORT%
echo Baud: %BAUD%
echo.

REM Check if binaries exist
if not exist "build\bootloader\bootloader.bin" (
    echo ERROR: build\bootloader\bootloader.bin not found
    exit /b 1
)

if not exist "build\partition_table\partition-table.bin" (
    echo ERROR: build\partition_table\partition-table.bin not found
    exit /b 1
)

if not exist "build\esp32s3_dualusb_fw.bin" (
    echo ERROR: build\esp32s3_dualusb_fw.bin not found
    exit /b 1
)

echo [1/3] Erasing flash...
esptool.py --chip esp32s3 --port %PORT% erase_flash
if errorlevel 1 goto error

echo [2/3] Writing firmware...
esptool.py --chip esp32s3 --port %PORT% --baud %BAUD% write_flash ^
  --flash_mode dio --flash_freq 80m --flash_size detect ^
  0x0000   build\bootloader\bootloader.bin ^
  0x8000   build\partition_table\partition-table.bin ^
  0x10000  build\esp32s3_dualusb_fw.bin
if errorlevel 1 goto error

echo [3/3] Monitoring serial output...
if not exist "artifacts\logs" mkdir artifacts\logs
idf.py -p %PORT% monitor > artifacts\logs\boot.log 2>&1

echo.
echo ==========================================
echo Flash complete! Check artifacts\logs\boot.log
echo ==========================================
exit /b 0

:error
echo.
echo ERROR: Flash failed!
exit /b 1

