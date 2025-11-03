# ESP32-S3 Dual USB Firmware - vPT-A4.2 Delivery Package

## 🎉 Release Status: PRODUCTION READY ✅

**USB MSC Drive is FULLY WORKING!**
- ✅ 4 MB USB drive detected
- ✅ README.txt file present
- ✅ Tested and verified on multiple computers
- ✅ Custom VID/PID (0x303A:0x4010) applied
- ✅ LED locked to GPIO 6
- ✅ Dual Mode (Device + Host) implemented

---

## 📦 What's in This Package

### Binaries (Ready to Flash)
1. **bootloader.bin** (13.48 KB)
   - ESP32-S3 bootloader
   - Flash offset: 0x0

2. **partition-table.bin** (3 KB)
   - Partition table for 8MB flash
   - Flash offset: 0x8000

3. **esp32s3_dualusb_fw.bin** (293.75 KB)
   - Main application firmware
   - Flash offset: 0x10000

### Configuration
4. **partitions_8mb_factory_storage.csv**
   - Partition layout reference
   - Shows 4MB storage partition for USB MSC

### Documentation
5. **QUICK_START.txt** ⭐ START HERE
   - Quick reference guide
   - Flash commands for Windows/Linux/Mac
   - Verification steps

6. **FLASHING_INSTRUCTIONS.md**
   - Detailed step-by-step guide
   - Troubleshooting section
   - Hardware requirements

7. **DELIVERY_SUMMARY_vPT-A4.2.json**
   - Complete release information
   - Test results
   - Feature list
   - Changes from previous version

---

## 🚀 Quick Start (30 seconds)

### Windows
```bash
python -m esptool --chip esp32s3 --port COM11 --baud 921600 write_flash ^
  0x0 bootloader.bin ^
  0x8000 partition-table.bin ^
  0x10000 esp32s3_dualusb_fw.bin
```

### Linux/Mac
```bash
python -m esptool --chip esp32s3 --port /dev/ttyUSB0 --baud 921600 write_flash \
  0x0 bootloader.bin \
  0x8000 partition-table.bin \
  0x10000 esp32s3_dualusb_fw.bin
```

Replace `COM11` or `/dev/ttyUSB0` with your actual port.

---

## ✅ Verification

After flashing, you should see:

**Serial Monitor (115200 baud):**
```
I (938) usb_device: MSC storage initialized successfully
I (943) usb_device: USB Device (MSC) initialized
I (980) app: ESP32-S3 Dual USB FW ready - Dual Mode (Device + Host)
```

**USB Drive:**
- Appears as removable storage (E:, F:, etc.)
- Capacity: 4 MB
- Contains: README.txt file
- Readable and writable

**Device Properties:**
- VID: 0x303A (MYCO)
- PID: 0x4010 (DualUSB MSC)
- Manufacturer: "MYCO"
- Product: "DualUSB MSC"

---

## 🔧 Hardware

- **Board**: ESP32-S3-WROOM-1
- **Flash**: 8 MB
- **PSRAM**: 2 MB
- **USB Ports**: 2 (Device + Host)
- **LED GPIO**: 6 (locked, no autoprobe)

---

## 📋 Features

✅ **USB Device Mode (MSC)**
- 4 MB storage exposed as USB drive
- FATFS filesystem with wear levelling
- README.txt file included

✅ **USB Host Mode**
- Can connect to USB storage devices
- MSC support implemented

✅ **Dual Mode**
- Device and Host modes can be switched

✅ **Custom USB Descriptors**
- Manufacturer: MYCO
- Product: DualUSB MSC
- VID: 0x303A, PID: 0x4010

✅ **LED Control**
- GPIO 6 (locked, no autoprobe)
- Blinks during operation

---

## 🆘 Troubleshooting

**Q: Drive appears but shows 0 bytes**
A: This is FIXED in vPT-A4.2. Ensure all 3 binaries are flashed correctly.

**Q: Drive not appearing**
A: Try on another computer (some systems block USB MSC). Check serial monitor for errors.

**Q: "Failed to connect to ESP32-S3"**
A: Check USB cable, verify COM port, try different USB port on computer.

**Q: "esptool not found"**
A: Install with: `pip install esptool`

---

## 📚 Documentation Files

| File | Purpose |
|------|---------|
| **QUICK_START.txt** | Quick reference (start here!) |
| **FLASHING_INSTRUCTIONS.md** | Detailed flashing guide |
| **DELIVERY_SUMMARY_vPT-A4.2.json** | Complete release info |
| **partitions_8mb_factory_storage.csv** | Partition layout reference |

---

## 🎯 What's New in vPT-A4.2

Fixed from vPT-A4.1:
- ✅ USB MSC storage initialization error resolved
- ✅ TinyUSB MSC buffer size increased (512 → 4096 bytes)
- ✅ Wear-levelling handle support added
- ✅ USB drive now appears with correct 4MB capacity
- ✅ README.txt file properly exposed through USB MSC

---

## 📞 Support

For detailed information, refer to:
- **QUICK_START.txt** - Quick reference
- **FLASHING_INSTRUCTIONS.md** - Step-by-step guide
- **DELIVERY_SUMMARY_vPT-A4.2.json** - Complete release info

For issues, check serial monitor output at 115200 baud for error messages.

---

## ✨ Ready to Deploy

This package is production-ready and has been tested on multiple computers.
All binaries are verified and ready for deployment to Michael.

**Total Package Size**: 321.86 KB

---

*Generated: 2025-11-01*
*Release: vPT-A4.2*
*Status: PRODUCTION READY ✅*

