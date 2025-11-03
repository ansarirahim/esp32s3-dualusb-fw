ESP32-S3 DUAL USB FIRMWARE - FLASH & VERIFY GUIDE
================================================

FIRMWARE BINARIES
-----------------
The following binaries are required for flashing:

1. Bootloader:      build/bootloader/bootloader.bin
   Offset:          0x0000
   Size:            ~64 KB

2. Partition Table: build/partition_table/partition-table.bin
   Offset:          0x8000
   Size:            ~4 KB
   Contains:        nvs, phy_init, factory, storage (FAT)

3. Application:     build/esp32s3_dualusb_fw.bin
   Offset:          0x10000
   Size:            ~1 MB
   Contains:        Dual USB firmware with LED control


FLASH PROCEDURE
---------------

WINDOWS:
  1. Connect ESP32-S3 board to USB
  2. Identify COM port (e.g., COM5)
  3. Run: artifacts\scripts\flash_and_verify.bat COM5 921600
  4. Wait for "Flash complete!" message
  5. Check artifacts\logs\boot.log for verification

LINUX/MAC:
  1. Connect ESP32-S3 board to USB
  2. Identify port (e.g., /dev/ttyUSB0)
  3. Run: chmod +x artifacts/scripts/flash_and_verify.sh
  4. Run: artifacts/scripts/flash_and_verify.sh /dev/ttyUSB0 921600
  5. Wait for "Flash complete!" message
  6. Check artifacts/logs/boot.log for verification


MANUAL FLASH (if scripts fail)
------------------------------

Using esptool.py:

  esptool.py --chip esp32s3 --port COM5 erase_flash
  
  esptool.py --chip esp32s3 --port COM5 --baud 921600 write_flash \
    --flash_mode dio --flash_freq 80m --flash_size detect \
    0x0000   build/bootloader/bootloader.bin \
    0x8000   build/partition_table/partition-table.bin \
    0x10000  build/esp32s3_dualusb_fw.bin

  idf.py -p COM5 monitor


VERIFICATION CHECKLIST
----------------------

After flashing, the boot.log should contain:

✓ Partition Table output with "storage" partition
✓ "Initializing WS2812 on GPIO 38" message
✓ "FATFS mounted on /storage" message
✓ No error messages

Expected boot sequence:
  1. Bootloader starts
  2. Partition table loaded
  3. Application starts
  4. LED initialized (WS2812 on GPIO38)
  5. FATFS mounted on /storage
  6. USB mode initialized
  7. Ready for operation


LED VERIFICATION
----------------

After successful boot:

IDLE STATE:
  - LED shows GREEN (0, 255, 0)
  - Blinks: 500ms ON / 1500ms OFF

BUSY STATE:
  - LED shows BLUE (0, 0, 255)
  - Blinks: 200ms ON / 200ms OFF

ERROR STATE:
  - LED shows RED (255, 0, 0)
  - Solid 3s then slow blink


TROUBLESHOOTING
---------------

Issue: "Port not found"
  Solution: Check USB connection, verify COM port in Device Manager

Issue: "Erase failed"
  Solution: Try lower baud rate (115200), check USB cable

Issue: "Write failed"
  Solution: Ensure all three binaries exist in build/ directory

Issue: "LED not lighting"
  Solution: Verify GPIO38 connection, check WS2812 power supply

Issue: "FATFS mount failed"
  Solution: Check partition table, ensure storage partition exists

Issue: "No serial output"
  Solution: Check baud rate (921600), verify USB-to-UART driver


CONFIGURATION DETAILS
---------------------

Partition Table (partitions.csv):
  - nvs:      0x9000, 0x6000 (NVS storage)
  - phy_init: 0xf000, 0x1000 (PHY calibration)
  - factory:  0x10000, 1M (Application)
  - storage:  (auto), 1M (FAT filesystem)

FATFS Configuration:
  - Filesystem: FAT32
  - Sector Size: 4096 bytes (wear levelling)
  - Mount Point: /storage
  - Format on Mount Failure: Enabled

LED Configuration:
  - Type: WS2812 Addressable LED
  - GPIO: 38
  - Protocol: RMT (Remote Control)
  - Colors: RGB (GRB format)


SUPPORT
-------

For issues or questions:
  1. Check boot.log for error messages
  2. Verify all binaries are present
  3. Try manual flash procedure
  4. Check GPIO38 connection for LED
  5. Verify USB cable and power supply

