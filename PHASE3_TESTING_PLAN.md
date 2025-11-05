# Phase 3: USB Host Automator FSM Testing Plan

## Hardware Setup
- **Board**: EWeAct ESP32-S3-DevKitC-1
- **Port**: COM11
- **RGB LED**: GPIO48 (soldered)
- **USB-OTG Pad**: Soldered
- **OTG Adapter**: Connected
- **USB Stick**: Available (FAT32 formatted)

## Test Sequence

### Test 1: Boot Sequence Verification
**Objective**: Verify firmware boots correctly with all components initialized

**Steps**:
1. Erase flash: `idf.py -p COM11 erase_flash`
2. Flash firmware: `idf.py -p COM11 flash`
3. Monitor serial: `idf.py -p COM11 monitor`
4. Wait for boot sequence to complete

**Expected Output**:
```
ESP32-S3 Dual USB FW ready - Dual Mode (Device + Host + Automator)
LED initialized on GPIO 48
USB Device Mode initialized
USB Host Mode initialized
USB Host Automator FSM initialized
FSM State: WAIT
```

**Acceptance Criteria**:
- ✅ Boot banner shows "Dual Mode (Device + Host + Automator)"
- ✅ LED initialized on GPIO48
- ✅ All components initialized without errors
- ✅ FSM enters WAIT state

---

### Test 2: BOOT Button Toggle
**Objective**: Verify BOOT button long-press toggles USB role

**Steps**:
1. Device is running in DEVICE mode (default)
2. Long-press BOOT button (~2 seconds)
3. Observe serial output
4. Long-press BOOT button again to toggle back

**Expected Output**:
```
[First long-press]
USB role toggle detected
Switching to HOST mode
Boot banner: ESP32-S3 Dual USB FW ready - HOST Mode

[Second long-press]
USB role toggle detected
Switching to DEVICE mode
Boot banner: ESP32-S3 Dual USB FW ready - DEVICE Mode
```

**Acceptance Criteria**:
- ✅ Role toggles on long-press
- ✅ Boot banner updates to show new role
- ✅ LED pattern changes (if implemented)
- ✅ No repeated toggles on single press

---

### Test 3: USB Host Automator FSM - First Insert
**Objective**: Verify FSM transitions correctly on first USB stick insert

**Prerequisites**:
- Device in HOST mode (from Test 2)
- USB stick NOT inserted yet

**Steps**:
1. Observe FSM state: WAIT
2. Insert USB stick into OTG adapter
3. Monitor FSM transitions
4. Wait for completion

**Expected Output**:
```
FSM State: WAIT
Waiting for USB device insertion...
[USB stick inserted]
USB device detected!
FSM State: PREPARE
Initializing USB host...
Mounting USB MSC at /usb...
FSM State: COPY
Copying files from SPIFFS to USB...
Copying: fatlabel.txt
Copying: input/README.txt
Copying: input/sample_data.txt
FSM State: SYNC
Syncing filesystem...
FSM State: SUCCESS
USB Host Automator completed successfully!
```

**Acceptance Criteria**:
- ✅ FSM transitions: WAIT → PREPARE → COPY → SYNC → SUCCESS
- ✅ All files copied to USB stick
- ✅ No errors during transitions
- ✅ Completion message displayed

---

### Test 4: USB Stick Verification (PC)
**Objective**: Verify USB stick contents on PC

**Steps**:
1. Remove USB stick from OTG adapter
2. Connect USB stick to PC
3. Check volume label
4. Check file contents

**Expected Results**:
- ✅ Volume label: "MICHAEL"
- ✅ Files present:
  - README.txt (content: "This is a test file")
  - sample_data.txt (content: "Sample data from SPIFFS")
- ✅ No errors reading files

---

### Test 5: USB Host Automator FSM - Re-insert
**Objective**: Verify idempotent behavior (MKFS skipped on re-insert)

**Prerequisites**:
- USB stick already formatted and contains files (from Test 3-4)
- Device still in HOST mode

**Steps**:
1. Re-insert USB stick into OTG adapter
2. Monitor FSM transitions
3. Verify MKFS is skipped

**Expected Output**:
```
FSM State: WAIT
Waiting for USB device insertion...
[USB stick re-inserted]
USB device detected!
FSM State: PREPARE
Initializing USB host...
Mounting USB MSC at /usb...
[MKFS skipped - already formatted]
FSM State: COPY
Copying files from SPIFFS to USB...
[Files already exist - skipped or overwritten]
FSM State: SYNC
Syncing filesystem...
FSM State: SUCCESS
USB Host Automator completed successfully!
```

**Acceptance Criteria**:
- ✅ FSM transitions correctly
- ✅ MKFS step is skipped (idempotent)
- ✅ No errors during re-insert
- ✅ Files remain intact on USB stick

---

### Test 6: Mode Switch Back to DEVICE
**Objective**: Verify device mode still works after host mode testing

**Steps**:
1. Long-press BOOT button to switch back to DEVICE mode
2. Connect Android phone via OTG cable
3. Verify phone recognizes USB mass storage

**Expected Output**:
```
USB role toggle detected
Switching to DEVICE mode
Boot banner: ESP32-S3 Dual USB FW ready - DEVICE Mode
USB Device Mode initialized
[Phone connects]
USB Device connected
MSC initialized
```

**Acceptance Criteria**:
- ✅ Role switches to DEVICE
- ✅ Phone recognizes USB mass storage
- ✅ Can read files from internal storage
- ✅ No errors

---

## Troubleshooting Guide

### Issue: USB Device Not Detected
**Symptoms**: FSM stuck in WAIT state, no "USB device detected!" message

**Solutions**:
1. Verify USB-OTG pad is really soldered
2. Check OTG adapter supplies 5V VBUS
3. Try different USB stick
4. Check USB cable connection

### Issue: MKFS Fails
**Symptoms**: Error during PREPARE state

**Solutions**:
1. Try different USB stick
2. Verify FATFS helpers are linked in build
3. Check USB stick is not write-protected

### Issue: COPY Fails
**Symptoms**: Error during COPY state

**Solutions**:
1. Verify SPIFFS assets exist in build
2. Check `assets/spiffs/fatlabel.txt` exists
3. Check `assets/spiffs/input/*` files exist
4. Verify USB stick has enough free space

### Issue: Device Still in DEVICE Mode
**Symptoms**: Role doesn't toggle after BOOT long-press

**Solutions**:
1. Re-long-press BOOT (~2 seconds) until HOST banner appears
2. Verify BOOT button is connected to GPIO0
3. Check boot logs for toggle detection

---

## Success Criteria Summary

**Phase 3 PASS requires ALL of the following**:
1. ✅ Boot sequence completes without errors
2. ✅ BOOT button toggles USB role correctly
3. ✅ FSM transitions: WAIT → PREPARE → COPY → SYNC → SUCCESS
4. ✅ USB stick volume label is "MICHAEL"
5. ✅ USB stick contains all copied files
6. ✅ Re-insert shows idempotent behavior (MKFS skipped)
7. ✅ Device mode still works after host mode testing

**Phase 3 FAIL if ANY of the following occur**:
- ❌ Build errors or warnings
- ❌ Boot sequence fails
- ❌ FSM stuck in any state
- ❌ USB stick not formatted correctly
- ❌ Files not copied to USB stick
- ❌ Device mode broken after host mode testing

---

## Next Steps After Phase 3 PASS

1. Create PRs in Michael's repo using `docs/pr_bodies/*`
2. Perform combined-branch smoke test
3. Generate final delivery package
4. Document all findings in JSON report

