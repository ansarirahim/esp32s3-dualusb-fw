# USB Host Automation Implementation Plan

**Project**: ESP32-S3 Dual USB Firmware - USB Host Automation Workflow  
**Client**: Michael Steinmann  
**Baseline Branch**: `feature/ws2812b-rmt-driver` (RGB LED RMT implementation)  
**Status**: Planning & Design Phase  

---

## 1. CURRENT STATUS VERIFICATION ✅

### Branch Status
- **Current Branch**: `feature/ws2812b-rmt-driver`
- **GitHub Status**: ✅ Pushed to ansarirahim repository
- **RGB LED**: ✅ Fully functional on both boards
  - COM11 (EWeAct): GPIO 48 ✓
  - COM14 (Espressif): GPIO 38 ✓
- **Uncommitted Changes**: Other files modified (filesystem.c, led_autoprobe.c, etc.) - will be handled separately

---

## 2. BRANCHING STRATEGY

### Branch Naming Conventions
```
feature/usb-host-automation          # Main integration branch
├── feature/usb-host-step1-prepare   # Step 1: Prepare USB drive
├── feature/usb-host-step2-copy      # Step 2: Copy files
├── feature/usb-host-step3-eject     # Step 3: Eject & wait
├── feature/usb-host-led-status      # RGB LED status indicators
└── feature/usb-host-config          # Configuration file handling
```

### Merge Strategy
1. Create feature branches from `feature/ws2812b-rmt-driver`
2. Implement & test locally on both COM11 and COM14
3. Push to ansarirahim GitHub
4. Request Michael's approval/testing
5. Merge to `feature/usb-host-automation` (integration branch)
6. After all features complete, merge to `master`

---

## 3. RGB LED STATUS INDICATORS

### Current LED States (Existing)
- **IDLE**: Green slow blink (500ms ON / 1500ms OFF)
- **BUSY**: Blue fast blink (200ms ON / 200ms OFF)
- **ERROR**: Red solid 3s, then off

### Proposed Extended States for USB Host Automation
```c
typedef enum {
    LED_STATE_IDLE,              // Green slow blink - waiting for USB
    LED_STATE_BUSY,              // Blue fast blink - general activity
    LED_STATE_ERROR,             // Red solid 3s - error state
    LED_STATE_USB_PREPARE,       // Cyan blink - preparing USB drive
    LED_STATE_USB_COPY,          // Yellow blink - copying files
    LED_STATE_USB_EJECT,         // Magenta blink - ejecting USB
    LED_STATE_USB_SUCCESS,       // Green solid 2s - cycle complete
    LED_STATE_USB_MOUNT_ERROR,   // Red fast blink - mount failed
    LED_STATE_USB_FORMAT_ERROR,  // Red + Blue alternate - format failed
    LED_STATE_USB_COPY_ERROR,    // Red + Yellow alternate - copy failed
} led_state_t;
```

### Color Mapping
- **Green** (0, 255, 0): Idle/Success
- **Blue** (0, 0, 255): Busy/Activity
- **Red** (255, 0, 0): Error
- **Cyan** (0, 255, 255): USB Prepare
- **Yellow** (255, 255, 0): USB Copy
- **Magenta** (255, 0, 255): USB Eject

---

## 4. REQUIREMENTS BREAKDOWN

### Step 1: Prepare USB Drive
**Branch**: `feature/usb-host-step1-prepare`

**Tasks**:
- [ ] Read `fatlabel.txt` from `/storage/fatlabel.txt`
- [ ] Implement Option B: Delete partition table + Create FAT32 + Format
- [ ] Set volume label from config file
- [ ] Handle errors gracefully
- [ ] Set LED to CYAN (preparing state)

**Acceptance Criteria**:
- USB drive is formatted with correct label
- No files remain on USB drive
- Works on both COM11 and COM14
- LED shows CYAN during operation

### Step 2: Copy Files
**Branch**: `feature/usb-host-step2-copy`

**Tasks**:
- [ ] List all files in `/storage`
- [ ] Skip `fatlabel.txt` (exclude from copy)
- [ ] Copy each file to USB drive root
- [ ] Call `fsync()` after each file
- [ ] Verify file integrity (optional: checksum)
- [ ] Set LED to YELLOW (copying state)

**Acceptance Criteria**:
- All files copied except `fatlabel.txt`
- Files physically written to USB (fsync called)
- Works on both boards
- LED shows YELLOW during operation

### Step 3: Eject & Wait
**Branch**: `feature/usb-host-step3-eject`

**Tasks**:
- [ ] Unmount USB filesystem
- [ ] Send SCSI STOP UNIT command
- [ ] Detect USB device removal
- [ ] Wait for next USB insertion
- [ ] Set LED to MAGENTA (ejecting state)
- [ ] Return to IDLE when ready

**Acceptance Criteria**:
- USB safely ejected
- Firmware waits for removal
- Detects next insertion
- Repeats workflow automatically

### Step 4: Configuration File Handling
**Branch**: `feature/usb-host-config`

**Tasks**:
- [ ] Create/read `fatlabel.txt` from internal storage
- [ ] Parse volume label name
- [ ] Handle missing file (use default label)
- [ ] Allow runtime configuration updates

### Step 5: LED Status Integration
**Branch**: `feature/usb-host-led-status`

**Tasks**:
- [ ] Extend `led_state_t` enum with new states
- [ ] Update `led_animation_task()` with new patterns
- [ ] Integrate LED status into automation workflow
- [ ] Test all LED patterns on both boards

---

## 5. IMPLEMENTATION ROADMAP

### Phase 1: Foundation (Week 1)
1. ✅ RGB LED RMT implementation (DONE)
2. Create integration branch `feature/usb-host-automation`
3. Implement Step 1 (Prepare USB drive)
4. Test on both boards

### Phase 2: File Operations (Week 2)
5. Implement Step 2 (Copy files)
6. Implement configuration file handling
7. Test file copy integrity

### Phase 3: Automation Loop (Week 3)
8. Implement Step 3 (Eject & wait)
9. Implement LED status indicators
10. Full end-to-end testing

### Phase 4: Polish & Delivery (Week 4)
11. Error handling & recovery
12. Documentation & user guide
13. Final testing on Michael's hardware

---

## 6. TECHNICAL CHALLENGES & SOLUTIONS

### Challenge 1: Partition Table Manipulation
- **Issue**: Deleting partition table requires low-level disk access
- **Solution**: Use `diskio` component + `ff.h` (FatFS) for partition operations
- **Alternative**: Use `esp_partition` API if available

### Challenge 2: FAT32 Formatting
- **Issue**: Need to format USB drive with specific label
- **Solution**: Use FatFS `f_mkfs()` function with label parameter
- **Reference**: ESP-IDF FatFS examples

### Challenge 3: USB Device Detection
- **Issue**: Detecting USB insertion/removal events
- **Solution**: Use TinyUSB host callbacks or polling mechanism
- **Reference**: Existing `usb_host.c` implementation

### Challenge 4: File Integrity
- **Issue**: Ensuring files are physically written to USB
- **Solution**: Call `fsync()` after each file + verify file size
- **Reference**: POSIX file I/O standards

---

## 7. REQUIRED ESP-IDF COMPONENTS

- `esp_driver_rmt` ✅ (already added)
- `fatfs` (FatFS filesystem)
- `diskio` (disk I/O abstraction)
- `tinyusb` ✅ (already present)
- `nvs_flash` (for configuration storage)
- `vfs` (virtual filesystem)

---

## 8. ANSWERS TO MICHAEL'S QUESTIONS

### Q1: How do I switch to Host Mode?
**Answer**: 
- **Current**: Compile-time configuration (USB_MODE_HOST in sdkconfig)
- **Recommended**: GPIO button press (BOOT button long-press)
- **Implementation**: Add mode switching logic to detect button press on startup
- **User Experience**: Press BOOT button for 3+ seconds to toggle between Device/Host mode

### Q2: Why is the green LED blinking constantly?
**Answer**:
- **Expected Behavior**: Green slow blink (500ms ON / 1500ms OFF) indicates IDLE state
- **Meaning**: Firmware is running and waiting for USB device
- **This is Normal**: Confirms RGB LED is working correctly
- **Customization**: Can be changed if needed (e.g., solid green, different pattern)

### Q3: RGB LED Functionality Confirmation
**Answer**:
- ✅ **RGB LED is now fully functional** with proper RMT-based WS2812B driver
- ✅ **Green blinking confirms** the LED is working and firmware is running
- ✅ **Full control available** for custom patterns and colors
- ✅ **Ready for automation** workflow with distinct LED indicators for each step

---

## 9. NEXT STEPS

1. **Verify & Clean**: Confirm branch status and clean working directory
2. **Create Integration Branch**: `feature/usb-host-automation` from `feature/ws2812b-rmt-driver`
3. **Start Phase 1**: Implement USB drive preparation (Step 1)
4. **Test & Iterate**: Test on both boards, push to GitHub, request Michael's approval
5. **Continue Phases**: Follow roadmap for Steps 2, 3, and LED integration

---

## 10. COMMUNICATION WITH MICHAEL

**Key Messages**:
- ✅ RGB LED is working correctly (green blinking is normal)
- ✅ USB Device Mode is confirmed working (4MB storage, file copy successful)
- 🚀 Starting USB Host automation implementation
- 📅 Estimated delivery: 3-4 weeks with iterative testing
- 🔄 Will request testing/approval at each milestone


