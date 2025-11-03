# 🔧 ESP32-S3 Dual USB Firmware - Flashing Guide

## Issue Analysis

**Problem**: Invalid image block error when flashing
```
[18:49:27]Invalid image block, can't boot.
[18:49:28]rst:0x7 (TG0WDT_SYS_RST),boot:0x8 (SPI_FAST_FLASH_BOOT)
```

**Root Cause**: The binary file needs to be flashed with:
1. **Bootloader** at address `0x0`
2. **Partition table** at address `0x8000`
3. **Application** at address `0x10000`

Simply flashing the `.bin` file alone is NOT sufficient!

---

## ✅ Correct Flashing Procedure

### Option 1: Using Docker (RECOMMENDED)

Docker ensures consistent build environment and correct flashing.

```bash
# 1. Navigate to project directory
cd esp32s3-dualusb-fw

# 2. Build with Docker
docker-compose up --build

# 3. Flash with Docker
docker-compose run --rm esp32 idf.py flash

# 4. Monitor output
docker-compose run --rm esp32 idf.py monitor
```

### Option 2: Using esptool.py (Command Line)

```bash
# 1. Navigate to build directory
cd esp32s3-dualusb-fw/build

# 2. Flash all components
esptool.py -p COM3 -b 460800 --before default_reset --after hard_reset write_flash \
  --flash_mode dio --flash_freq 80m --flash_size 2MB \
  0x0 bootloader/bootloader.bin \
  0x8000 partition_table/partition-table.bin \
  0x10000 esp32s3_dualusb_fw.bin

# 3. Monitor output
esptool.py -p COM3 monitor
```

**Replace `COM3` with your actual COM port!**

### Option 3: Using esptool-js (Web Browser)

⚠️ **NOT RECOMMENDED** - esptool-js has limitations with ESP32-S3

If you must use esptool-js:

1. Go to: https://espressif.github.io/esptool-js/
2. Click "Connect"
3. Select your COM port
4. Flash each file separately:
   - **Bootloader**: `bootloader/bootloader.bin` at `0x0`
   - **Partition Table**: `partition_table/partition-table.bin` at `0x8000`
   - **Application**: `esp32s3_dualusb_fw.bin` at `0x10000`

---

## 📋 Flash Addresses (CRITICAL!)

| Component | Address | File |
|-----------|---------|------|
| **Bootloader** | `0x0` | `bootloader/bootloader.bin` |
| **Partition Table** | `0x8000` | `partition_table/partition-table.bin` |
| **Application** | `0x10000` | `esp32s3_dualusb_fw.bin` |

**DO NOT change these addresses!**

---

## 🔍 Verify Flash Success

After flashing, you should see:

```
[18:49:27]ESP-ROM:esp32s3-20210327
[18:49:27]Build:Mar 27 2021
[18:49:27]rst:0x1 (POWERON),boot:0x8 (SPI_FAST_FLASH_BOOT)
[18:49:27]SPIWP:0xee
[18:49:27]mode:DIO, clock div:1
[18:49:27]load:0x3fce2810,len:0x103c
[18:49:27]load:0x5fce3810,len:0x2800
[18:49:27]load:0x400d0018,len:0xf68
[18:49:27]load:0x400d1018,len:0x2ffc
[18:49:27]entry 0x403c5220
[18:49:28]I (27) boot: ESP-IDF v5.5.1 2nd stage bootloader
[18:49:28]I (27) boot: compile time 14:23:45
[18:49:28]I (27) boot: chip revision: v0.2
[18:49:28]I (27) boot: Enabling RNG early entropy source...
[18:49:28]I (33) boot: SPI Speed      : 80MHz
[18:49:28]I (37) boot: SPI Mode       : DIO
[18:49:28]I (41) boot: SPI Flash Size : 2MB
[18:49:28]I (46) boot: Partition Table:
[18:49:28]I (50) boot: ## Label            Usage          Type ST Offset   Length
[18:49:28]I (57) boot: 0  nvs              WiFi data        01 02 00009000 00006000
[18:49:28]I (65) boot: 1  phy_init         RF data          01 01 0000f000 00001000
[18:49:28]I (72) boot: 2  factory          factory app      00 00 00010000 00100000
[18:49:28]I (80) boot: End of partition table
[18:49:28]I (84) esp_image: segment 0: paddr=00010020 vaddr=3f000020 size=00xxx
```

**Key indicators of success**:
- ✅ No "Invalid image block" error
- ✅ Bootloader loads successfully
- ✅ Partition table is read
- ✅ Application starts loading
- ✅ LED blinks (slow blink = idle)

---

## ❌ Troubleshooting

### Error: "Invalid image block, can't boot"

**Cause**: Missing bootloader or partition table

**Solution**:
1. Use Docker (recommended)
2. Or flash all 3 components with correct addresses
3. Verify flash_args file has correct addresses

### Error: "Failed to connect to ESP32"

**Cause**: USB connection issue

**Solution**:
1. Check USB cable (use data cable, not power-only)
2. Try different USB port
3. Install CH340 driver (if using that chip)
4. Check Device Manager for COM port

### Error: "Timeout waiting for packet header"

**Cause**: Baud rate mismatch or connection issue

**Solution**:
1. Try lower baud rate: `--baud 115200`
2. Check USB cable
3. Reset ESP32 manually (press RESET button)

### LED Not Blinking

**Cause**: Application not running

**Solution**:
1. Check serial monitor for errors
2. Verify LED is connected to GPIO 48
3. Check power supply (3.3V)
4. Try reflashing

---

## 🐳 Docker Solution (RECOMMENDED)

### Setup Docker

```bash
# 1. Install Docker Desktop from https://www.docker.com/products/docker-desktop

# 2. Navigate to project
cd esp32s3-dualusb-fw

# 3. Build Docker image
docker-compose build

# 4. Flash firmware
docker-compose run --rm esp32 idf.py flash

# 5. Monitor output
docker-compose run --rm esp32 idf.py monitor
```

### Docker Advantages

✅ Consistent build environment
✅ No dependency issues
✅ Correct ESP-IDF version
✅ Automatic flashing with correct addresses
✅ Works on Windows, macOS, Linux

---

## 📝 Quick Reference

### Flash with Docker
```bash
docker-compose run --rm esp32 idf.py flash
```

### Flash with esptool.py
```bash
esptool.py -p COM3 write_flash @build/flash_args
```

### Monitor Serial Output
```bash
docker-compose run --rm esp32 idf.py monitor
# OR
esptool.py -p COM3 monitor
```

### Erase Flash
```bash
docker-compose run --rm esp32 idf.py erase-flash
# OR
esptool.py -p COM3 erase_flash
```

---

## 🎯 Step-by-Step for Michael

### Using Docker (EASIEST)

1. **Install Docker Desktop**
   - Download from https://www.docker.com/products/docker-desktop
   - Install and restart computer

2. **Navigate to project**
   ```bash
   cd esp32s3-dualusb-fw
   ```

3. **Build and flash**
   ```bash
   docker-compose up --build
   docker-compose run --rm esp32 idf.py flash
   ```

4. **Monitor**
   ```bash
   docker-compose run --rm esp32 idf.py monitor
   ```

5. **Expected output**
   - Bootloader loads
   - Partition table reads
   - Application starts
   - LED blinks slowly (idle)

---

## 📞 Support

If flashing still fails:

1. **Check USB cable** - Use data cable, not power-only
2. **Check COM port** - Verify correct port in Device Manager
3. **Try Docker** - Most reliable method
4. **Check power** - Ensure 5V power supply
5. **Reset ESP32** - Press RESET button during flashing

**Contact**: ansarirahim1@gmail.com

---

## ✅ Success Indicators

After successful flash:

1. ✅ No boot errors
2. ✅ LED blinks slowly (500ms ON / 1500ms OFF)
3. ✅ Serial monitor shows boot messages
4. ✅ Device appears as USB drive when connected to computer

**You're ready to use the firmware!**

