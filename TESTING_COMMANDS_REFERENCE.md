# Testing Commands Reference - Copy & Paste Ready

## Phase 1: RGB Auto-Probe on GPIO38 (COM14)

### Step 1: Checkout Branch
```bash
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
git checkout pr/rgb-autoprobe
```

### Step 2: Erase NVS and Flash
```bash
idf.py -p COM14 erase-flash
idf.py build
idf.py -p COM14 flash
```

### Step 3: Monitor Logs
```bash
idf.py -p COM14 monitor
```

**Expected Output:**
```
[led_autoprobe] Initializing LED auto-probe system
[led_autoprobe] Starting auto-probe for WS2812 GPIO pin...
[led_autoprobe] Testing 2 candidate pins
[led_autoprobe] Testing WS2812 on GPIO 38...
[led_autoprobe] ✓ WS2812 detected on GPIO 38
[led_autoprobe] Saving detected GPIO 38 to NVS
[led_autoprobe] Using saved RGB GPIO from NVS: 38
[led_control] Initializing LED on GPIO 38
[main] Using RGB GPIO: 38
[main] ESP32-S3 Dual USB FW ready - Device Mode (MSC)
```

### Step 4: Verify NVS Persistence (Power Cycle)
```bash
# Press reset button on board
# Monitor output
idf.py -p COM14 monitor
```

**Expected Output:**
```
[led_autoprobe] Using saved RGB GPIO from NVS: 38
[led_control] Initializing LED on GPIO 38
[main] Using RGB GPIO: 38
```

### Step 5: Test LED Patterns (PR#1)
```bash
# Connect USB to Device port
# Observe LED pattern change
# Verify pattern matches documentation
```

### Step 6: Test BOOT Toggle (PR#3)
```bash
# Hold BOOT button for 3+ seconds
# Release and observe logs
# Verify mode toggle
```

### Step 7: Test CDC Commands (PR#4)
```bash
# Open serial terminal (PuTTY, Tera Term)
# Connect to COM14 at 115200 baud
# Send commands:
AT+LED=ON
AT+LED=OFF
AT+RGB=FF0000
AT+RGB=00FF00
AT+RGB=0000FF
AT+LED?
```

---

## Phase 2: RGB Auto-Probe on GPIO48 (COM11)

### Prerequisites
```bash
# CRITICAL: Solder RGB pad on Board 2 (GPIO48)
# Verify continuity with multimeter
```

### Step 1: Checkout Branch
```bash
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
git checkout pr/rgb-autoprobe
```

### Step 2: Erase NVS and Flash
```bash
idf.py -p COM11 erase-flash
idf.py build
idf.py -p COM11 flash
```

### Step 3: Monitor Logs
```bash
idf.py -p COM11 monitor
```

**Expected Output:**
```
[led_autoprobe] Initializing LED auto-probe system
[led_autoprobe] Starting auto-probe for WS2812 GPIO pin...
[led_autoprobe] Testing 2 candidate pins
[led_autoprobe] Testing WS2812 on GPIO 38...
[led_autoprobe] ✗ WS2812 not detected on GPIO 38
[led_autoprobe] Testing WS2812 on GPIO 48...
[led_autoprobe] ✓ WS2812 detected on GPIO 48
[led_autoprobe] Saving detected GPIO 48 to NVS
[led_autoprobe] Using saved RGB GPIO from NVS: 48
[led_control] Initializing LED on GPIO 48
[main] Using RGB GPIO: 48
[main] ESP32-S3 Dual USB FW ready - Device Mode (MSC)
```

### Step 4: Verify NVS Persistence (Power Cycle)
```bash
# Press reset button on board
# Monitor output
idf.py -p COM11 monitor
```

**Expected Output:**
```
[led_autoprobe] Using saved RGB GPIO from NVS: 48
[led_control] Initializing LED on GPIO 48
[main] Using RGB GPIO: 48
```

---

## Phase 3: USB Host Automator (COM11)

### Prerequisites
```bash
# CRITICAL: Solder USB-OTG pad on Board 2
# Verify continuity with multimeter
# Have USB stick ready
```

### Step 1: Checkout Branch
```bash
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
git checkout pr/usb-host-automator
```

### Step 2: Build and Flash
```bash
idf.py build
idf.py -p COM11 flash
```

### Step 3: Switch to HOST Mode
```bash
# Monitor logs
idf.py -p COM11 monitor

# Hold BOOT button for 3+ seconds
# Release and observe mode change
```

**Expected Output:**
```
[main] Boot banner: USB Role = HOST
```

### Step 4: Insert USB Stick
```bash
# Insert USB stick into USB-A port
# Observe FSM state transitions
```

**Expected Output:**
```
[usb_host_automator] FSM: WAIT → PREPARE
[usb_host_automator] Formatting USB stick...
[usb_host_automator] Labeling USB stick...
[usb_host_automator] FSM: PREPARE → COPY
[usb_host_automator] Copying files from SPIFFS...
[usb_host_automator] FSM: COPY → SYNC
[usb_host_automator] Syncing filesystem...
[usb_host_automator] FSM: SYNC → SUCCESS
[usb_host_automator] USB stick ready!
[usb_host_automator] FSM: SUCCESS → WAIT
```

### Step 5: Verify USB Stick Contents
```bash
# Remove USB stick
# Connect to PC
# Verify:
#   - Filesystem is FAT32
#   - Label matches /spiffs/fatlabel.txt
#   - Files copied from /spiffs/input/
```

### Step 6: Test Idempotency
```bash
# Re-insert same USB stick
# Observe FSM handles existing filesystem
# Expected: Format and re-copy
```

---

## Testing All Features Together

### Sequential Merge and Test
```bash
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw

# Start from main
git checkout origin/main

# Merge all features
git merge pr/led-clean
git merge pr/rgb38-clean
git merge pr/host-toggle-clean
git merge pr/led-runtime-config
git merge pr/usb-host-automator
git merge pr/rgb-autoprobe

# Build and test
idf.py build
idf.py -p COM14 erase-flash
idf.py -p COM14 flash
idf.py -p COM14 monitor
```

---

## Troubleshooting Commands

### Check Branch Status
```bash
git branch -v
git status
```

### View Diff for a Branch
```bash
git diff origin/main pr/rgb-autoprobe
git diff --stat origin/main pr/rgb-autoprobe
```

### View Commit History
```bash
git log --oneline -10
git log --oneline pr/rgb-autoprobe
```

### Reset to Clean State
```bash
git checkout origin/main
git clean -fd
```

### Erase All NVS Data
```bash
idf.py -p COM14 erase-flash
idf.py -p COM11 erase-flash
```

### View Serial Output to File
```bash
idf.py -p COM14 monitor > logs/com14_test.txt 2>&1
idf.py -p COM11 monitor > logs/com11_test.txt 2>&1
```

---

## Quick Test Summary

### 5-Minute Quick Test (GPIO38 only)
```bash
git checkout pr/rgb-autoprobe
idf.py -p COM14 erase-flash
idf.py build && idf.py -p COM14 flash
idf.py -p COM14 monitor
# Verify: Auto-probe detects GPIO38, saves to NVS
# Power-cycle: Verify fast boot
```

### 30-Minute Full Test (GPIO38)
```bash
# Phase 1 complete test
# All 7 steps from Phase 1 section above
```

### 1-Hour Full Test (GPIO38 + GPIO48)
```bash
# Phase 1 complete test (30 min)
# Phase 2 complete test (30 min)
# Requires soldering RGB pad on Board 2
```

### 2-Hour Complete Test (GPIO38 + GPIO48 + USB Host)
```bash
# Phase 1 complete test (30 min)
# Phase 2 complete test (30 min)
# Phase 3 complete test (30 min)
# Requires soldering RGB and USB-OTG pads on Board 2
```

---

## Log File Locations

```
tests/logs/com14_rgb_autoprobe.txt      # Phase 1 validation
tests/logs/com11_rgb48_retest.txt       # Phase 2 validation
tests/logs/com11_usb_host_automator.txt # Phase 3 validation
```

---

## Serial Terminal Setup (for CDC Commands)

### PuTTY Configuration
- **Port:** COM14 (or COM11)
- **Baud Rate:** 115200
- **Data Bits:** 8
- **Stop Bits:** 1
- **Parity:** None
- **Flow Control:** None

### Tera Term Configuration
- **Port:** COM14 (or COM11)
- **Baud Rate:** 115200
- **Data:** 8 bit
- **Parity:** none
- **Stop:** 1 bit
- **Flow Control:** none

---

## Success Criteria

✅ **Phase 1 (GPIO38):** Auto-probe detects GPIO38, NVS persistence works
✅ **Phase 2 (GPIO48):** Auto-probe detects GPIO48, NVS persistence works
✅ **Phase 3 (USB Host):** FSM completes, USB stick formatted and labeled

All three phases passing = **Ready for deployment to Michael**


