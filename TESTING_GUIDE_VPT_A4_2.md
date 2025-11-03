# ESP32-S3 Dual USB Firmware - Testing Guide
## Release vPT-A4.2 - LED Autoprobe & 8MB Flash

---

## 🧪 Test 1: LED Autoprobe Detection

### What to Do:
1. **Connect ESP32-S3 to your computer via USB**
2. **Open serial monitor** at 115200 baud on COM11
3. **Watch for LED autoprobe messages**

### What to Look For:
```
I (267) led_autoprobe: Initializing LED autoprobe
I (271) led_autoprobe: Starting LED autoprobe on GPIO 6 and 38
I (377) led_autoprobe: Cycle 1: GPIO 6 ON, GPIO 38 OFF
I (577) led_autoprobe: Cycle 1: GPIO 6 OFF, GPIO 38 ON
I (777) led_autoprobe: Cycle 2: GPIO 6 ON, GPIO 38 OFF
... (5 cycles total)
I (2377) led_autoprobe: LED autoprobe complete - check physical LED
I (2389) led_autoprobe: If LED blinked on GPIO 6 cycles: LED active on GPIO 6
I (2563) led_autoprobe: If LED blinked on GPIO 38 cycles: LED active on GPIO 38
```

### Expected Result:
✅ **One of your LEDs should blink during the autoprobe cycles**
- If LED blinks during "GPIO 6 ON" cycles → **LED is on GPIO 6**
- If LED blinks during "GPIO 38 ON" cycles → **LED is on GPIO 38**

---

## 🧪 Test 2: 8MB Flash Detection

### What to Do:
1. **Look at the boot log** in serial monitor
2. **Find the flash size message**

### What to Look For:
```
I (39) boot.esp32s3: SPI Flash Size : 8MB
```

### Expected Result:
✅ **Should show "8MB"** (not 2MB or 4MB)

---

## 🧪 Test 3: Partition Table Verification

### What to Do:
1. **Look at the boot log** in serial monitor
2. **Find the partition table section**

### What to Look For:
```
I (47) boot: Partition Table:
I (50) boot: ## Label            Usage          Type ST Offset   Length
I (56) boot:  0 nvs              WiFi data        01 02 00009000 00006000   
I (63) boot:  1 phy_init         RF data          01 01 0000f000 00001000
I (69) boot:  2 factory          factory app      00 00 00010000 00100000   
I (76) boot: End of partition table
```

### Expected Result:
✅ **Should show 3 partitions** (nvs, phy_init, factory)
✅ **Storage partition (4MB at 0x210000) is configured but not shown in boot output**

---

## 🧪 Test 4: USB Device Mode (MSC)

### What to Do:
1. **Connect ESP32-S3 to your computer via USB**
2. **Wait for boot to complete** (about 3 seconds)
3. **Check if a new USB device appears** in Device Manager or File Explorer

### What to Look For in Serial Monitor:
```
I (2357) usb_device: Initializing USB Device (MSC)
I (2556) TinyUSB: TinyUSB Driver installed on port 0
I (2575) usb_device: USB Device (MSC) initialized
```

### Expected Result:
✅ **A new USB Mass Storage device should appear**
- On Windows: New drive letter (e.g., E:, F:, G:)
- On Linux: New device (e.g., /dev/sdb)
- On Mac: New volume on desktop

### How to Test:
1. **Try to access the USB drive** from your computer
2. **You should see it as a removable storage device**
3. **Note:** First boot may show as empty or unformatted

---

## 🧪 Test 5: USB Host Mode (MSC)

### What to Do:
1. **Connect a USB flash drive to the ESP32-S3's USB Host port**
2. **Watch the serial monitor** for host detection messages

### What to Look For in Serial Monitor:
```
I (2579) usb_host: Initializing USB Host (MSC)
I (2583) usb_host: USB Host task started
I (2590) usb_host: USB Host (MSC) initialized successfully
```

### Expected Result:
✅ **USB Host should initialize successfully**
✅ **If you connect a USB device, it should be detected**

### How to Test:
1. **Connect a USB flash drive to the USB Host port**
2. **Check serial monitor for detection messages**
3. **The device should be recognized as a Mass Storage device**

---

## 🧪 Test 6: Dual Mode Operation

### What to Do:
1. **Connect ESP32-S3 to your computer** (USB Device mode)
2. **Connect a USB flash drive to the ESP32-S3** (USB Host mode)
3. **Both should work simultaneously**

### What to Look For in Serial Monitor:
```
I (2612) app: ESP32-S3 Dual USB FW ready - Dual Mode (Device + Host)
```

### Expected Result:
✅ **Both USB Device and USB Host modes should be active**
✅ **You should see the ESP32-S3 as a USB drive on your computer**
✅ **The USB flash drive connected to ESP32-S3 should also be accessible**

---

## 🧪 Test 7: Stability Test

### What to Do:
1. **Let the firmware run for at least 5 minutes**
2. **Watch the serial monitor** for any error messages or crashes

### What to Look For:
```
I (3104) led: LED state changed to 0
I (3604) led: LED state changed to 0
I (4104) led: LED state changed to 0
... (continuous updates every 500ms)
```

### Expected Result:
✅ **No error messages**
✅ **No crashes or resets**
✅ **Continuous LED state updates every 500ms**
✅ **Firmware should run indefinitely without issues**

---

## 🧪 Test 8: Serial Monitor Output

### How to Open Serial Monitor:

**Option 1: Using ESP-IDF Monitor**
```bash
cd esp32s3-dualusb-fw
idf.py -p COM11 -b 115200 monitor
```

**Option 2: Using PuTTY**
1. Download PuTTY
2. Set Serial line to COM11
3. Set Speed to 115200
4. Click Open

**Option 3: Using Arduino IDE**
1. Tools → Serial Monitor
2. Set baud rate to 115200
3. Select COM11

---

## ✅ Complete Test Checklist

- [ ] **LED Autoprobe:** LED blinks during autoprobe cycles
- [ ] **Flash Size:** Shows 8MB in boot log
- [ ] **Partition Table:** Shows correct partitions
- [ ] **USB Device Mode:** Appears as USB drive on computer
- [ ] **USB Host Mode:** Can detect connected USB devices
- [ ] **Dual Mode:** Both modes work simultaneously
- [ ] **Stability:** No crashes after 5+ minutes
- [ ] **Serial Output:** Continuous updates, no errors

---

## 🐛 Troubleshooting

### Issue: LED doesn't blink during autoprobe
**Solution:** 
- Check if LED is connected to GPIO 6 or GPIO 38
- Check LED polarity (anode/cathode)
- Check if LED is working (test with multimeter)

### Issue: USB device not appearing
**Solution:**
- Try different USB cable
- Try different USB port on computer
- Check Device Manager for unknown devices
- Try reinstalling USB drivers

### Issue: Firmware crashes or resets
**Solution:**
- Check power supply (should be stable 5V)
- Check USB cable quality
- Try different USB port
- Check for loose connections

### Issue: Serial monitor shows garbage
**Solution:**
- Verify baud rate is 115200
- Try different USB cable
- Try different COM port
- Restart serial monitor

---

## 📊 Expected Serial Output

### Boot Sequence (First 3 seconds):
```
ESP-ROM:esp32s3-20210327
Build:Mar 27 2021
rst:0x1 (POWERON),boot:0x8 (SPI_FAST_FLASH_BOOT)
...
I (39) boot.esp32s3: SPI Flash Size : 8MB
I (47) boot: Partition Table:
...
I (262) app: ESP32-S3 Dual USB FW boot - vPT-A4.2
I (267) led_autoprobe: Initializing LED autoprobe
```

### LED Autoprobe Phase (2-3 seconds):
```
I (377) led_autoprobe: Cycle 1: GPIO 6 ON, GPIO 38 OFF
I (577) led_autoprobe: Cycle 1: GPIO 6 OFF, GPIO 38 ON
... (5 cycles)
I (2377) led_autoprobe: LED autoprobe complete
```

### USB Initialization (1-2 seconds):
```
I (2357) usb_device: Initializing USB Device (MSC)
I (2556) TinyUSB: TinyUSB Driver installed on port 0
I (2575) usb_device: USB Device (MSC) initialized
I (2579) usb_host: Initializing USB Host (MSC)
I (2590) usb_host: USB Host (MSC) initialized successfully
```

### Ready State:
```
I (2612) app: ESP32-S3 Dual USB FW ready - Dual Mode (Device + Host)
```

---

## 🎯 Success Criteria

**All tests passed if:**
1. ✅ LED blinks during autoprobe
2. ✅ 8MB flash detected
3. ✅ Partition table correct
4. ✅ USB Device mode works
5. ✅ USB Host mode works
6. ✅ Dual Mode operational
7. ✅ No crashes in 5+ minutes
8. ✅ Serial output is clean and continuous

---

## 📞 Need Help?

Refer to:
- Boot log: `artifacts/logs/com11_boot_and_app.log`
- Test report: `artifacts/docs/FINAL_TEST_REPORT_VPT_A4_2_LED_FATFS.json`
- Bridge protocol: `artifacts/docs/BRIDGE_PROTOCOL_LED_AUTOPROBE_COMPLETE.json`

---

**Happy Testing!** 🚀

