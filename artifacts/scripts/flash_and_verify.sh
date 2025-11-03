#!/usr/bin/env bash
# Flash and verify ESP32-S3 Dual USB Firmware
# Usage: ./flash_and_verify.sh [PORT] [BAUD]
# Example: ./flash_and_verify.sh /dev/ttyUSB0 921600

set -e

PORT=${1:-/dev/ttyUSB0}
BAUD=${2:-921600}

echo "=========================================="
echo "ESP32-S3 Dual USB Firmware - Flash & Verify"
echo "=========================================="
echo "Port: $PORT"
echo "Baud: $BAUD"
echo ""

# Check if port exists
if [ ! -e "$PORT" ]; then
    echo "ERROR: Port $PORT not found"
    exit 1
fi

# Check if binaries exist
if [ ! -f "build/bootloader/bootloader.bin" ]; then
    echo "ERROR: build/bootloader/bootloader.bin not found"
    exit 1
fi

if [ ! -f "build/partition_table/partition-table.bin" ]; then
    echo "ERROR: build/partition_table/partition-table.bin not found"
    exit 1
fi

if [ ! -f "build/esp32s3_dualusb_fw.bin" ]; then
    echo "ERROR: build/esp32s3_dualusb_fw.bin not found"
    exit 1
fi

echo "[1/3] Erasing flash..."
esptool.py --chip esp32s3 --port "$PORT" erase_flash

echo "[2/3] Writing firmware..."
esptool.py --chip esp32s3 --port "$PORT" --baud $BAUD write_flash \
  --flash_mode dio --flash_freq 80m --flash_size detect \
  0x0000   build/bootloader/bootloader.bin \
  0x8000   build/partition_table/partition-table.bin \
  0x10000  build/esp32s3_dualusb_fw.bin

echo "[3/3] Monitoring serial output..."
mkdir -p artifacts/logs
idf.py -p "$PORT" monitor | tee artifacts/logs/boot.log || true

echo ""
echo "=========================================="
echo "Flash complete! Check artifacts/logs/boot.log"
echo "=========================================="

