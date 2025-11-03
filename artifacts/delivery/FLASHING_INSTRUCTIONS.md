# ESP32-S3 Dual USB Firmware - Flashing Instructions

## Release: vPT-A4.2 (USB MSC Device Mode - WORKING)

### ✅ What's Included
- **Bootloader**: `bootloader.bin` (13.8 KB)
- **Partition Table**: `partition-table.bin` (3 KB)
- **Application**: `esp32s3_dualusb_fw.bin` (300 KB)
- **Partition CSV**: `partitions_8mb_factory_storage.csv` (for reference)

### 📋 Hardware Requirements
- **Board**: ESP32-S3-WROOM-1 (8MB Flash)
- **USB Cable**: USB-C (for flashing and power)
- **COM Port**: Identify your board's COM port (e.g., COM11, COM3, etc.)

### 🔧 Flashing Steps

#### **Option 1: Using esptool.py (Recommended)**

```bash
# Windows (PowerShell or CMD)
python -m esptool --chip esp32s3 --port COM11 --baud 921600 write_flash ^
  0x0 bootloader.bin ^
  0x8000 partition-table.bin ^
  0x10000 esp32s3_dualusb_fw.bin

# Linux/Mac
python -m esptool --chip esp32s3 --port /dev/ttyUSB0 --baud 921600 write_flash \
  0x0 bootloader.bin \
  0x8000 partition-table.bin \
  0x10000 esp32s3_dualusb_fw.bin
```

#### **Option 2: Using ESP-IDF (if you have it installed)**

```bash
cd esp32s3-dualusb-fw
idf.py -p COM11 -b 921600 flash
```

### ✅ Verification

After flashing, you should see:
1. **Serial Monitor Output** (115200 baud):
   ```
   I (938) usb_device: MSC storage initialized successfully
   I (943) usb_device: USB Device (MSC) initialized
   ```

2. **USB Drive Appearance**:
   - Drive appears as removable storage (e.g., E:, F:, etc.)
   - Capacity: **4 MB**
   - Contains: **README.txt** file

3. **Device Properties**:
   - VID: `0x303A` (MYCO)
   - PID: `0x4010` (DualUSB MSC)
   - Manufacturer: "MYCO"
   - Product: "DualUSB MSC"

### 📝 Partition Layout

```
Offset    Size      Name          Type
0x0000    13.8 KB   Bootloader    -
0x8000    4 KB      Partition     Table
0x10000   2 MB      Factory App   (Application)
0x210000  4 MB      Storage       (FATFS - USB MSC)
```

### 🆘 Troubleshooting

**Issue**: "Failed to connect to ESP32-S3"
- Check USB cable connection
- Verify COM port number
- Try different USB port on computer

**Issue**: "Drive appears but shows 0 bytes"
- This is FIXED in vPT-A4.2
- Ensure you're flashing all three binaries (bootloader, partition table, app)

**Issue**: "Drive not appearing"
- Check Device Manager for unknown devices
- Try on another computer (some systems block USB MSC)
- Verify LED is blinking (GPIO 6)

### 📞 Support
For issues, check the serial monitor output at 115200 baud for error messages.

