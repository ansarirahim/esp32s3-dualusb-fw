# Dual-Board Validation Plan: RGB Auto-Probe & Host Automator

## Hardware Setup

### Board 1: Secondary (Espressif Official DevKitC-1-N8R8)
- **UART Port:** COM14
- **RGB GPIO:** 38 (factory wired)
- **RGB Status:** ✅ Verified working with factory firmware
- **USB OTG Pad:** Fixed routing
- **Role:** Primary validation target for GPIO38 auto-probe

### Board 2: Primary (EWeAct/Sunton Rev 6.0.0)
- **UART Port:** COM11
- **RGB GPIO:** 48 (pad OPEN - needs solder bridge)
- **RGB Status:** ⚠️ Inactive until pad is shorted
- **USB OTG Pad:** OPEN (short before host-mode tests)
- **Role:** Secondary validation target for GPIO48 auto-probe

### Michael's Board (Confirmed)
- **RGB GPIO:** 38 (confirmed by Michael)
- **Auto-Probe:** Will detect GPIO38 first (candidate order: 38, 48)
- **Status:** Ready for deployment

---

## Phase 1: RGB Auto-Probe Validation (COM14 - GPIO38)

### Prerequisites
- ✅ Board 1 connected to COM14
- ✅ RGB LED verified working with factory firmware
- ✅ `pr/rgb-autoprobe` branch ready

### Test Steps

#### Step 1: Erase NVS and Flash
```bash
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw

# Checkout pr/rgb-autoprobe branch
git checkout pr/rgb-autoprobe

# Erase NVS (force clean auto-probe)
idf.py -p COM14 erase-flash

# Build and flash
idf.py build
idf.py -p COM14 flash

# Monitor with logging
idf.py -p COM14 monitor > tests/logs/com14_rgb_autoprobe.txt 2>&1
```

#### Step 2: Verify Auto-Probe Logs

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

**Validation Checklist:**
- [ ] Auto-probe starts
- [ ] Tests GPIO 38 first
- [ ] LED lights up (test pattern visible)
- [ ] GPIO 38 saved to NVS
- [ ] Boot completes successfully

#### Step 3: Verify LED Pattern Engine (PR#1)

**Expected Behavior:**
- LED shows idle pattern (slow blink or dim)
- Pattern changes when USB is connected
- Pattern changes when data is transferred

**Test:**
```bash
# Connect USB to Device port
# Observe LED pattern change
# Verify pattern matches PR#1 documentation
```

#### Step 4: Verify NVS Persistence (Fast Boot)

**Test:**
```bash
# Power-cycle board (press reset button)
# Monitor output
idf.py -p COM14 monitor
```

**Expected Output:**
```
[led_autoprobe] Initializing LED auto-probe system
[led_autoprobe] Using saved RGB GPIO from NVS: 38
[led_control] Initializing LED on GPIO 38
[main] Using RGB GPIO: 38
```

**Validation:**
- [ ] No auto-probe delay (instant boot)
- [ ] Uses saved GPIO 38 from NVS
- [ ] LED initializes immediately

#### Step 5: Verify BOOT Button Toggle (PR#3)

**Test:**
```bash
# Hold BOOT button for 3+ seconds
# Release and observe
# Check logs for role change
```

**Expected Behavior:**
- Boot banner shows current mode (DEVICE or HOST)
- Long-press toggles mode
- Mode persists across reboot

#### Step 6: Verify CDC LED Commands (PR#4)

**Test:**
```bash
# Use serial terminal (e.g., PuTTY, Tera Term)
# Connect to COM14 at 115200 baud
# Send commands:
AT+LED=ON
AT+LED=OFF
AT+RGB=FF0000
AT+RGB=00FF00
AT+RGB=0000FF
```

**Expected Behavior:**
- LED responds to commands
- RGB colors change as specified
- Responses are logged

---

## Phase 2: GPIO48 Auto-Probe Validation (COM11)

### Prerequisites
- ⚠️ **CRITICAL:** Solder-bridge RGB pad on Board 2 (GPIO48)
- ⚠️ **OPTIONAL:** Solder-bridge USB-OTG pad for host-mode tests
- ✅ `pr/rgb-autoprobe` branch ready

### Preparation Steps

#### Step 1: Solder RGB Pad (GPIO48)

**Location:** Board 2 (EWeAct/Sunton)
- Find RGB pad near GPIO48
- Solder bridge to enable onboard WS2812
- Verify continuity with multimeter

#### Step 2: Solder USB-OTG Pad (Optional)

**Location:** Board 2 (EWeAct/Sunton)
- Find USB-OTG pad
- Solder bridge to enable host mode
- Verify continuity with multimeter

### Test Steps

#### Step 1: Erase NVS and Flash
```bash
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw

# Checkout pr/rgb-autoprobe branch
git checkout pr/rgb-autoprobe

# Erase NVS (force clean auto-probe)
idf.py -p COM11 erase-flash

# Build and flash
idf.py build
idf.py -p COM11 flash

# Monitor with logging
idf.py -p COM11 monitor > tests/logs/com11_rgb48_retest.txt 2>&1
```

#### Step 2: Verify Auto-Probe Logs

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

**Validation Checklist:**
- [ ] Auto-probe starts
- [ ] Tests GPIO 38 first (not found)
- [ ] Tests GPIO 48 second (found!)
- [ ] LED lights up on GPIO 48
- [ ] GPIO 48 saved to NVS
- [ ] Boot completes successfully

#### Step 3: Verify NVS Persistence

**Test:**
```bash
# Power-cycle board (press reset button)
# Monitor output
idf.py -p COM11 monitor
```

**Expected Output:**
```
[led_autoprobe] Using saved RGB GPIO from NVS: 48
```

**Validation:**
- [ ] No auto-probe delay
- [ ] Uses saved GPIO 48 from NVS
- [ ] LED initializes immediately

---

## Phase 3: USB Host Automator Validation (COM11 - Optional)

### Prerequisites
- ✅ RGB pad soldered on Board 2
- ✅ USB-OTG pad soldered on Board 2
- ✅ `pr/usb-host-automator` branch ready
- ✅ USB stick available for testing

### Test Steps

#### Step 1: Switch to HOST Mode
```bash
# Hold BOOT button for 3+ seconds
# Release and observe
# Verify logs show HOST mode
```

#### Step 2: Insert USB Stick
```bash
# Insert USB stick into USB-A port
# Observe FSM state transitions
# Expected sequence: WAIT → PREPARE → COPY → SYNC → SUCCESS → WAIT
```

**Expected Logs:**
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

#### Step 3: Verify USB Stick Contents
```bash
# Remove USB stick
# Connect to PC
# Verify:
#   - Filesystem is FAT32
#   - Label matches /spiffs/fatlabel.txt
#   - Files copied from /spiffs/input/
```

#### Step 4: Test Idempotency
```bash
# Re-insert same USB stick
# Verify FSM handles existing filesystem gracefully
# Expected: Format and re-copy (or skip if already done)
```

---

## Acceptance Criteria

### RGB Auto-Probe
- ✅ Detects GPIO 38 on Board 1 (COM14)
- ✅ Detects GPIO 48 on Board 2 (COM11) after pad short
- ✅ Saves detected GPIO to NVS
- ✅ Uses saved GPIO on subsequent boots (fast path)
- ✅ Logs are clear and informative

### LED Pattern Engine (PR#1)
- ✅ All patterns work as documented
- ✅ Patterns change based on USB state
- ✅ No conflicts with auto-probe

### BOOT Toggle (PR#3)
- ✅ Long-press toggles between DEVICE and HOST
- ✅ Mode persists across reboot
- ✅ Boot banner shows current mode

### CDC LED Commands (PR#4)
- ✅ AT+LED commands work
- ✅ AT+RGB commands work
- ✅ Commands are logged

### USB Host Automator (PR#5)
- ✅ FSM transitions correctly
- ✅ USB stick is formatted and labeled
- ✅ Files are copied from SPIFFS
- ✅ Filesystem is synced
- ✅ Idempotent on re-insert

---

## Troubleshooting

### RGB Not Detected
- Verify pad is soldered correctly
- Check LED power supply (3.3V)
- Verify LED data line is not damaged
- Increase `CONFIG_RGB_WS2812_AUTOPROBE_TIMEOUT_MS` to 500ms

### Auto-Probe Takes Too Long
- Reduce `CONFIG_RGB_WS2812_AUTOPROBE_TIMEOUT_MS` to 100ms
- Reduce number of candidate pins
- Disable `CONFIG_RGB_WS2812_FORCE_REPROBE`

### USB Host Automator Fails
- Verify USB-OTG pad is soldered
- Verify USB stick is FAT-capable
- Check SPIFFS contains /input files and fatlabel.txt
- Review logs for specific error

---

## Log Locations

```
tests/logs/com14_rgb_autoprobe.txt      # Phase 1 validation
tests/logs/com11_rgb48_retest.txt       # Phase 2 validation
```

---

## Summary

This dual-board validation plan ensures:
1. ✅ RGB auto-probe works on both GPIO 38 and GPIO 48
2. ✅ NVS persistence works correctly
3. ✅ All six PR features work together
4. ✅ Ready for deployment to Michael

**Estimated Time:** 2-3 hours for full validation


