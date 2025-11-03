#!/usr/bin/env bash
# Flash ESP32-S3 using flash_args file for guaranteed correct offsets
# Usage: ./flash_with_args.sh [PORT]
# Default: /dev/ttyUSB0

set -e

PORT=${1:-/dev/ttyUSB0}
BAUD=921600

echo ""
echo "╔═══════════════════════════════════════════════════════════════╗"
echo "║  ESP32-S3 Dual USB Firmware Flash (vPT-A4.2)                 ║"
echo "║  Using flash_args for guaranteed correct offsets             ║"
echo "╚═══════════════════════════════════════════════════════════════╝"
echo ""
echo "Port: $PORT"
echo "Baud: $BAUD"
echo ""

# Check if build/flash_args exists
if [ ! -f "build/flash_args" ]; then
    echo "ERROR: build/flash_args not found!"
    echo "Please run: idf.py build"
    exit 1
fi

echo "Erasing flash..."
esptool.py --chip esp32s3 --port "$PORT" erase_flash

echo ""
echo "Writing firmware using flash_args..."
esptool.py --chip esp32s3 --port "$PORT" --baud $BAUD write_flash @build/flash_args

echo ""
echo "╔═══════════════════════════════════════════════════════════════╗"
echo "║  Flash complete! Monitoring boot output...                   ║"
echo "╚═══════════════════════════════════════════════════════════════╝"
echo ""

# Create logs directory if it doesn't exist
mkdir -p artifacts/logs

# Monitor boot output
idf.py -p "$PORT" monitor | tee artifacts/logs/boot.log || true

echo ""
echo "Boot log saved to: artifacts/logs/boot.log"
echo ""

