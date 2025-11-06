# USB Host Automation - Detailed Task Breakdown

**Baseline**: `feature/ws2812b-rmt-driver` (RGB LED RMT implementation)  
**Integration Branch**: `feature/usb-host-automation`  

---

## PHASE 1: FOUNDATION & USB DRIVE PREPARATION

### Task 1.1: Create Integration Branch
**Branch**: `feature/usb-host-automation`  
**Parent**: `feature/ws2812b-rmt-driver`  
**Effort**: 15 minutes

**Steps**:
1. Create branch from `feature/ws2812b-rmt-driver`
2. Push to ansarirahim GitHub
3. Verify branch is clean and ready

**Acceptance Criteria**:
- [ ] Branch created and pushed
- [ ] No uncommitted changes
- [ ] Ready for feature branches

---

### Task 1.2: Implement USB Drive Preparation (Step 1)
**Branch**: `feature/usb-host-step1-prepare`  
**Parent**: `feature/ws2812b-rmt-driver`  
**Effort**: 3-4 days

**Requirements**:
- Read `fatlabel.txt` from `/storage/fatlabel.txt`
- Implement Option B: Delete partition table + Create FAT32 + Format
- Set volume label from config file
- Handle errors gracefully
- Set LED to CYAN (preparing state)

**Implementation Details**:
```c
// New functions needed:
int usb_host_prepare_drive(const char *label);
  - Detect USB drive
  - Delete partition table
  - Create new FAT32 partition
  - Format with label
  - Return status code

int config_read_fatlabel(char *label_buffer, size_t max_len);
  - Read /storage/fatlabel.txt
  - Parse label name
  - Handle missing file (default: "STORAGE")
  - Return status code
```

**Testing**:
- [ ] Format USB drive on COM11
- [ ] Format USB drive on COM14
- [ ] Verify label is set correctly
- [ ] Test with missing fatlabel.txt (use default)
- [ ] Test error handling (USB not detected, format failed)
- [ ] LED shows CYAN during operation

**Acceptance Criteria**:
- [ ] USB drive formatted with correct label
- [ ] No files remain on USB drive
- [ ] Works on both COM11 and COM14
- [ ] LED shows CYAN during operation
- [ ] Error handling works correctly
- [ ] Code follows project style

---

### Task 1.3: Test & Merge Step 1
**Effort**: 1 day

**Steps**:
1. Build firmware on both boards
2. Test on COM11 and COM14
3. Push to GitHub
4. Request Michael's approval
5. Merge to `feature/usb-host-automation`

---

## PHASE 2: FILE OPERATIONS & CONFIGURATION

### Task 2.1: Implement File Copy (Step 2)
**Branch**: `feature/usb-host-step2-copy`  
**Parent**: `feature/usb-host-automation`  
**Effort**: 3-4 days

**Requirements**:
- List all files in `/storage`
- Skip `fatlabel.txt` (exclude from copy)
- Copy each file to USB drive root
- Call `fsync()` after each file
- Verify file integrity (optional: checksum)
- Set LED to YELLOW (copying state)

**Implementation Details**:
```c
// New functions needed:
int usb_host_copy_files(const char *source_dir, const char *dest_dir);
  - List files in source_dir
  - Skip fatlabel.txt
  - Copy each file to dest_dir
  - Call fsync() after each file
  - Return number of files copied or error code

int file_copy_with_verify(const char *src, const char *dst);
  - Copy file from src to dst
  - Verify file size matches
  - Optional: verify checksum
  - Return status code
```

**Testing**:
- [ ] Copy files on COM11
- [ ] Copy files on COM14
- [ ] Verify all files copied (except fatlabel.txt)
- [ ] Verify file sizes match
- [ ] Test with large files (>1MB)
- [ ] Test with multiple files
- [ ] LED shows YELLOW during operation

**Acceptance Criteria**:
- [ ] All files copied except `fatlabel.txt`
- [ ] Files physically written to USB (fsync called)
- [ ] Works on both boards
- [ ] LED shows YELLOW during operation
- [ ] File integrity verified

---

### Task 2.2: Implement Configuration File Handling
**Branch**: `feature/usb-host-config`  
**Parent**: `feature/usb-host-automation`  
**Effort**: 1-2 days

**Requirements**:
- Create/read `fatlabel.txt` from internal storage
- Parse volume label name
- Handle missing file (use default label)
- Allow runtime configuration updates

**Implementation Details**:
```c
// New functions needed:
int config_init(void);
  - Initialize configuration system
  - Create default fatlabel.txt if missing
  - Return status code

int config_read_fatlabel(char *label_buffer, size_t max_len);
  - Read /storage/fatlabel.txt
  - Parse label name (max 11 chars for FAT32)
  - Handle missing file (default: "STORAGE")
  - Return status code

int config_write_fatlabel(const char *label);
  - Write new label to /storage/fatlabel.txt
  - Validate label (max 11 chars)
  - Return status code
```

**Testing**:
- [ ] Read default label when file missing
- [ ] Read custom label from file
- [ ] Write new label to file
- [ ] Validate label length (max 11 chars)
- [ ] Handle invalid characters

**Acceptance Criteria**:
- [ ] Configuration file handling works
- [ ] Default label used when file missing
- [ ] Custom labels read correctly
- [ ] Label validation works

---

## PHASE 3: AUTOMATION LOOP & EJECTION

### Task 3.1: Implement USB Eject & Wait (Step 3)
**Branch**: `feature/usb-host-step3-eject`  
**Parent**: `feature/usb-host-automation`  
**Effort**: 3-4 days

**Requirements**:
- Unmount USB filesystem
- Send SCSI STOP UNIT command
- Detect USB device removal
- Wait for next USB insertion
- Set LED to MAGENTA (ejecting state)
- Return to IDLE when ready

**Implementation Details**:
```c
// New functions needed:
int usb_host_eject_drive(void);
  - Unmount USB filesystem
  - Send SCSI STOP UNIT command
  - Return status code

int usb_host_wait_removal(uint32_t timeout_ms);
  - Wait for USB device removal
  - Timeout if not removed
  - Return status code

int usb_host_wait_insertion(uint32_t timeout_ms);
  - Wait for USB device insertion
  - Timeout if not inserted
  - Return status code
```

**Testing**:
- [ ] Eject USB on COM11
- [ ] Eject USB on COM14
- [ ] Detect USB removal
- [ ] Detect USB insertion
- [ ] LED shows MAGENTA during eject
- [ ] LED returns to IDLE after eject

**Acceptance Criteria**:
- [ ] USB safely ejected
- [ ] Firmware waits for removal
- [ ] Detects next insertion
- [ ] Repeats workflow automatically

---

### Task 3.2: Implement Complete Automation Loop
**Branch**: `feature/usb-host-automation-loop`  
**Parent**: `feature/usb-host-automation`  
**Effort**: 2-3 days

**Requirements**:
- Combine Steps 1, 2, 3 into single workflow
- Handle errors and recovery
- Implement state machine
- Add timeout handling

**Implementation Details**:
```c
// New functions needed:
int usb_host_automation_run(void);
  - Execute complete automation workflow
  - Handle errors and recovery
  - Return status code

typedef enum {
    USB_AUTO_STATE_IDLE,
    USB_AUTO_STATE_PREPARE,
    USB_AUTO_STATE_COPY,
    USB_AUTO_STATE_EJECT,
    USB_AUTO_STATE_WAIT,
    USB_AUTO_STATE_ERROR,
} usb_auto_state_t;
```

**Testing**:
- [ ] Full workflow on COM11
- [ ] Full workflow on COM14
- [ ] Multiple cycles (insert, copy, eject, repeat)
- [ ] Error recovery
- [ ] Timeout handling

**Acceptance Criteria**:
- [ ] Complete workflow executes correctly
- [ ] Repeats automatically
- [ ] Errors handled gracefully
- [ ] Works on both boards

---

## PHASE 4: LED STATUS INTEGRATION & POLISH

### Task 4.1: Extend LED State Machine
**Branch**: `feature/usb-host-led-status`  
**Parent**: `feature/usb-host-automation`  
**Effort**: 2 days

**Requirements**:
- Extend `led_state_t` enum with new states
- Update `led_animation_task()` with new patterns
- Integrate LED status into automation workflow
- Test all LED patterns on both boards

**Implementation Details**:
- Add new enum values to `led_state_t`
- Add new cases to `led_animation_task()` switch statement
- Implement color/pattern definitions
- Update `led_set_state()` calls in automation workflow

**Testing**:
- [ ] All LED colors display correctly on COM11
- [ ] All LED colors display correctly on COM14
- [ ] Blink patterns have correct timing
- [ ] Transitions between states are smooth
- [ ] Error states are clearly distinguishable

**Acceptance Criteria**:
- [ ] All LED patterns working
- [ ] Correct colors and timings
- [ ] Integrated with automation workflow

---

### Task 4.2: Error Handling & Recovery
**Branch**: `feature/usb-host-error-handling`  
**Parent**: `feature/usb-host-automation`  
**Effort**: 2-3 days

**Requirements**:
- Implement error detection for each step
- Implement recovery mechanisms
- Set appropriate LED error states
- Log errors for debugging

**Error Cases**:
- USB mount failed → LED_STATE_USB_MOUNT_ERROR
- USB format failed → LED_STATE_USB_FORMAT_ERROR
- File copy failed → LED_STATE_USB_COPY_ERROR
- Eject failed → LED_STATE_ERROR

**Testing**:
- [ ] Test each error condition
- [ ] Verify recovery works
- [ ] Verify LED shows correct error state
- [ ] Verify logs contain error details

**Acceptance Criteria**:
- [ ] All error cases handled
- [ ] Recovery mechanisms work
- [ ] LED shows appropriate error state

---

### Task 4.3: Documentation & Final Testing
**Branch**: `feature/usb-host-automation`  
**Effort**: 2-3 days

**Requirements**:
- Create user guide for USB Host automation
- Document configuration file format
- Create troubleshooting guide
- Final end-to-end testing

**Deliverables**:
- USB_HOST_AUTOMATION_USER_GUIDE.md
- Configuration file examples
- Troubleshooting guide
- Test results on both boards

**Testing**:
- [ ] Full workflow on COM11 (multiple cycles)
- [ ] Full workflow on COM14 (multiple cycles)
- [ ] Error recovery
- [ ] LED patterns
- [ ] Configuration file handling

**Acceptance Criteria**:
- [ ] All features working correctly
- [ ] Documentation complete
- [ ] Ready for Michael's testing

---

## DEPENDENCY GRAPH

```
Task 1.1 (Integration Branch)
    ↓
Task 1.2 (USB Prepare) → Task 1.3 (Test & Merge)
    ↓
Task 2.1 (File Copy) → Task 2.2 (Config) → Task 3.1 (Eject)
    ↓
Task 3.2 (Automation Loop)
    ↓
Task 4.1 (LED Status) → Task 4.2 (Error Handling) → Task 4.3 (Documentation)
```

---

## TIMELINE ESTIMATE

- **Phase 1**: 1 week (Tasks 1.1-1.3)
- **Phase 2**: 1 week (Tasks 2.1-2.2)
- **Phase 3**: 1 week (Tasks 3.1-3.2)
- **Phase 4**: 1 week (Tasks 4.1-4.3)
- **Total**: 4 weeks


