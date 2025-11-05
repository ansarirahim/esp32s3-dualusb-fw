# Phase 3: Implementation Details

## Branch Merge Strategy

### Step 1: Create Combined Branch
```bash
git checkout -b feature/dual-mode-host-automator origin/main
```

### Step 2: Merge pr/host-toggle-clean
```bash
git merge pr/host-toggle-clean
# Result: Fast-forward merge (no conflicts)
```

### Step 3: Merge pr/usb-host-automator
```bash
git merge pr/usb-host-automator
# Result: Conflicts in main.c and CMakeLists.txt
```

### Step 4: Resolve Conflicts
**main.c conflicts**:
- Combined includes from both branches
- Merged initialization code
- Kept all function calls in proper order

**CMakeLists.txt conflicts**:
- Added all source files from both branches
- Final SRCS list includes:
  - main.c, usb_device.c, usb_host.c, usb_mode.c
  - filesystem.c, led_control.c, led_autoprobe.c
  - app_mode.c, usb_host_automator.c

---

## USB Host Detection Implementation

### usb_host.h - API Declarations
```c
#ifndef USB_HOST_H
#define USB_HOST_H

#include <esp_err.h>
#include <stdbool.h>

// Initialize USB Host Mode
bool usb_host_init(void);

// Deinitialize USB Host Mode
esp_err_t usb_host_deinit(void);

// Check if USB device is connected
bool usb_host_device_connected(void);

// Mount USB MSC at specified mount point
esp_err_t usb_host_mount_msc(const char *mount_point);

// Unmount USB MSC from specified mount point
esp_err_t usb_host_unmount_msc(const char *mount_point);

#endif // USB_HOST_H
```

### usb_host.c - Implementation
```c
#include "usb_host.h"
#include "esp_log.h"

static const char *TAG = "USB_HOST";
static bool host_initialized = false;
static bool device_connected = false;
static uint8_t device_addr = 0;

bool usb_host_init(void) {
    ESP_LOGI(TAG, "Initializing USB Host Mode");
    if (host_initialized) {
        ESP_LOGW(TAG, "USB Host already initialized");
        return true;
    }
    // TODO: Install USB Host driver using esp_usb_host API
    host_initialized = true;
    ESP_LOGI(TAG, "USB Host initialized successfully");
    return true;
}

bool usb_host_device_connected(void) {
    if (!host_initialized) {
        return false;
    }
    // TODO: Query USB host stack for device connection status
    return device_connected;
}

// ... other functions ...
```

### usb_host_automator.c - wait_for_usb() Implementation
```c
static bool wait_for_usb(void) {
    ESP_LOGI(TAG, "Waiting for USB device insertion...");
    
    // Poll for USB device connection with timeout
    int timeout_ms = 30000;  // 30 second timeout
    int poll_interval_ms = 100;
    int elapsed_ms = 0;
    
    while (elapsed_ms < timeout_ms) {
        if (usb_host_device_connected()) {
            ESP_LOGI(TAG, "USB device detected!");
            return true;
        }
        
        vTaskDelay(pdMS_TO_TICKS(poll_interval_ms));
        elapsed_ms += poll_interval_ms;
    }
    
    ESP_LOGW(TAG, "USB device detection timeout");
    return false;
}
```

---

## SDK Configuration Changes

### sdkconfig.defaults - USB Host Config
```
# USB Host Configuration
CONFIG_TINYUSB_HOST_ENABLED=y
CONFIG_TINYUSB_HOST_MSC_ENABLED=y
CONFIG_TINYUSB_HOST_HUB=y
CONFIG_TINYUSB_HOST_POWER_MONITORING_ENABLED=y
```

### Why These Settings?
- `CONFIG_TINYUSB_HOST_ENABLED=y` - Enable USB Host mode
- `CONFIG_TINYUSB_HOST_MSC_ENABLED=y` - Enable Mass Storage Class support
- `CONFIG_TINYUSB_HOST_HUB=y` - Enable USB Hub support (for OTG adapters)
- `CONFIG_TINYUSB_HOST_POWER_MONITORING_ENABLED=y` - Monitor USB power

---

## Main.c Initialization Order

### Final Boot Sequence
```c
void app_main(void) {
    // 1. LED autoprobe (GPIO38 or GPIO48)
    led_autoprobe_init();
    
    // 2. LED control task
    led_control_init();
    
    // 3. Internal FATFS (/storage)
    filesystem_init();
    
    // 4. USB Device Mode (MSC)
    usb_device_init();
    
    // 5. USB Host Mode
    usb_host_init();
    
    // 6. USB Mode Control (BOOT toggle)
    usb_mode_init();
    
    // 7. USB Host Automator FSM
    usb_host_automator_init();
    
    // Boot message
    ESP_LOGI(TAG, "ESP32-S3 Dual USB FW ready - Dual Mode (Device + Host + Automator)");
}
```

---

## SPIFFS Assets Structure

### Directory Layout
```
assets/
└── spiffs/
    ├── fatlabel.txt          (Volume label: "MICHAEL")
    └── input/
        ├── README.txt        (Test file)
        └── sample_data.txt   (Test file)
```

### File Contents
**fatlabel.txt**:
```
MICHAEL
```

**input/README.txt**:
```
This is a test file copied from SPIFFS to USB stick.
```

**input/sample_data.txt**:
```
Sample data from SPIFFS embedded filesystem.
```

---

## FSM State Transitions

### State Machine Flow
```
START
  ↓
WAIT (wait_for_usb)
  ↓ [USB detected]
PREPARE (init host, mount)
  ↓ [Success]
COPY (copy files from SPIFFS)
  ↓ [Success]
SYNC (sync filesystem)
  ↓ [Success]
SUCCESS (done)
  ↓
WAIT (ready for next insert)

[On error at any state]
  ↓
ERROR
  ↓
WAIT (ready for retry)
```

### Idempotent Behavior
- **First insert**: MKFS → SET_LABEL → COPY_TREE → SYNC
- **Re-insert**: Skip MKFS (already formatted) → COPY_TREE → SYNC
- **Result**: Safe to re-insert without data loss

---

## Build Configuration

### CMakeLists.txt - Final SRCS List
```cmake
idf_component_register(SRCS
    "main.c"
    "usb_device.c"
    "usb_host.c"
    "usb_mode.c"
    "filesystem.c"
    "led_control.c"
    "led_autoprobe.c"
    "app_mode.c"
    "usb_host_automator.c"
INCLUDE_DIRS "."
REQUIRES esp_tinyusb usb)
```

### Build Output
- **Binary Size**: 316,704 bytes
- **Errors**: 0
- **Warnings**: 4 (acceptable)
- **Status**: ✅ SUCCESS

---

## Testing Verification Points

### Boot Sequence
- [ ] LED initializes on GPIO48
- [ ] All components initialize without errors
- [ ] FSM enters WAIT state
- [ ] Boot banner shows "Dual Mode (Device + Host + Automator)"

### BOOT Button Toggle
- [ ] Long-press (~2s) toggles role
- [ ] Boot banner updates
- [ ] LED pattern changes (if implemented)

### FSM Transitions
- [ ] WAIT → PREPARE on USB insert
- [ ] PREPARE → COPY on successful mount
- [ ] COPY → SYNC on file copy
- [ ] SYNC → SUCCESS on completion

### USB Stick Verification
- [ ] Volume label: "MICHAEL"
- [ ] Files present: README.txt, sample_data.txt
- [ ] Files readable on PC

### Idempotent Behavior
- [ ] Re-insert skips MKFS
- [ ] Files remain intact
- [ ] No errors on re-insert

---

## Future Enhancement: Actual USB Host Detection

### Current Placeholder
```c
bool usb_host_device_connected(void) {
    return device_connected;  // Always false initially
}
```

### Required Implementation
```c
bool usb_host_device_connected(void) {
    // Query USB host stack for connected devices
    // Use esp_usb_host_device_open() to enumerate devices
    // Return true if MSC device found
}
```

### ESP-IDF USB Host API Reference
- `esp_usb_host_install()` - Install USB host driver
- `esp_usb_host_device_open()` - Open USB device
- `usb_host_device_info_t` - Device information
- `usb_host_client_handle_events()` - Handle USB events

---

## Troubleshooting Reference

### Build Issues
- **Error**: "esp_tinyusb not found"
  - Solution: Run `idf.py add-dependency esp_tinyusb`

- **Error**: "usb_host.h not found"
  - Solution: Verify usb_host.h is in main/ directory

### Flash Issues
- **Error**: "Failed to connect to COM11"
  - Solution: Check USB cable, verify COM port in Device Manager

### Runtime Issues
- **FSM stuck in WAIT**: USB detection not implemented (expected)
- **MKFS fails**: Try different USB stick
- **COPY fails**: Verify SPIFFS assets exist in build

---

## Commit Reference

**Final Commit**: 4864d4d
```
Merge branch 'pr/usb-host-automator' into feature/dual-mode-host-automator
```

**Branch**: feature/dual-mode-host-automator
**Base**: origin/main (commit 153be41)
**Merged Branches**:
- pr/host-toggle-clean (commit c3a2130)
- pr/usb-host-automator (commit 67b0231)

