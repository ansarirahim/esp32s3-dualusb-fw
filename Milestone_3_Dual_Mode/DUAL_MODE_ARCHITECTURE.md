# Dual-Mode Architecture Design

## Overview

The ESP32-S3 Dual USB Firmware supports three operational modes:
1. **Device Mode Only** - ESP32-S3 acts as a USB Mass Storage device
2. **Host Mode Only** - ESP32-S3 acts as a USB host to read external USB drives
3. **Dual Mode** - Both Device and Host modes run simultaneously

---

## System Architecture

### Current Implementation (M1 + M2)

```
┌─────────────────────────────────────────────────────────┐
│                    ESP32-S3 Firmware                     │
├─────────────────────────────────────────────────────────┤
│                                                           │
│  ┌──────────────────────────────────────────────────┐   │
│  │           Shared Resources                       │   │
│  ├──────────────────────────────────────────────────┤   │
│  │ • LED Control (GPIO 48)                          │   │
│  │ • Internal FATFS (/storage)                      │   │
│  │ • FreeRTOS Tasks & Semaphores                    │   │
│  │ • TinyUSB Stack (single instance)                │   │
│  └──────────────────────────────────────────────────┘   │
│                                                           │
│  ┌──────────────────┐      ┌──────────────────┐         │
│  │  USB Device Mode │      │  USB Host Mode   │         │
│  ├──────────────────┤      ├──────────────────┤         │
│  │ • MSC Driver     │      │ • Device Monitor │         │
│  │ • I/O Monitor    │      │ • File Ops       │         │
│  │ • Block Device   │      │ • State Machine  │         │
│  │ • SCSI Handler   │      │ • LED Updates    │         │
│  └──────────────────┘      └──────────────────┘         │
│                                                           │
│  ┌──────────────────────────────────────────────────┐   │
│  │           USB Peripheral (TinyUSB)               │   │
│  ├──────────────────────────────────────────────────┤   │
│  │ • USB D+/D- (GPIO 20/19)                         │   │
│  │ • VBUS (5V)                                      │   │
│  │ • Device Stack OR Host Stack (not both)          │   │
│  └──────────────────────────────────────────────────┘   │
│                                                           │
└─────────────────────────────────────────────────────────┘
```

---

## Resource Sharing Analysis

### Shared Resources

| Resource | Device Mode | Host Mode | Conflict? |
|----------|------------|-----------|-----------|
| **LED Control** | Yes (I/O monitor) | Yes (state updates) | ⚠️ YES |
| **Internal FATFS** | Yes (block device) | Yes (file ops) | ⚠️ YES |
| **FreeRTOS Tasks** | io_monitor (4) | usb_host (5) | ✅ NO |
| **Semaphores** | io_semaphore | state_mutex | ✅ NO |
| **TinyUSB Stack** | Device stack | Host stack | ❌ CONFLICT |

### Conflict Analysis

#### 1. **TinyUSB Stack Conflict** ❌
- **Issue**: TinyUSB can only run in Device OR Host mode, not both
- **Solution**: Implement mode switching to toggle between modes
- **Impact**: Cannot run truly simultaneous Device + Host modes
- **Workaround**: Implement rapid mode switching or use separate USB controllers

#### 2. **LED Control Conflict** ⚠️
- **Issue**: Both modes update LED state independently
- **Solution**: Implement LED priority system (Device > Host > Idle)
- **Impact**: LED state may be inconsistent
- **Workaround**: Centralized LED state management

#### 3. **FATFS Conflict** ⚠️
- **Issue**: Device mode exposes internal FATFS; Host mode reads external FATFS
- **Solution**: Use separate mount points (/storage for internal, /usb for external)
- **Impact**: No conflict if mount points are separate
- **Status**: ✅ Already implemented

---

## Dual-Mode Implementation Strategy

### Option 1: Mode Switching (Recommended)
- Switch between Device and Host modes based on USB connection
- Automatic detection of connected USB device
- Seamless mode switching with minimal downtime

### Option 2: Simultaneous Modes (Advanced)
- Requires dual USB controllers or USB hub
- Not feasible on single ESP32-S3 USB controller
- Would need external hardware

### Option 3: Hybrid Mode
- Device mode always active
- Host mode activated on demand
- Requires TinyUSB reconfiguration

---

## Proposed Dual-Mode Control System

### Mode Enumeration

```c
typedef enum {
    USB_MODE_DEVICE_ONLY,    // Device mode only
    USB_MODE_HOST_ONLY,      // Host mode only
    USB_MODE_DUAL_AUTO,      // Auto-switch based on connection
    USB_MODE_DUAL_MANUAL,    // Manual mode switching
} usb_mode_t;
```

### Mode Switching Logic

```
┌─────────────────────────────────────────────────────┐
│         USB Mode Switching State Machine             │
├─────────────────────────────────────────────────────┤
│                                                      │
│  DEVICE_MODE                                        │
│    ↓                                                │
│  [Check for external USB device]                    │
│    ↓                                                │
│  [Device detected?]                                 │
│    ├─ YES → Switch to HOST_MODE                     │
│    └─ NO  → Stay in DEVICE_MODE                     │
│                                                      │
│  HOST_MODE                                          │
│    ↓                                                │
│  [Check for host connection]                        │
│    ↓                                                │
│  [Host connected?]                                  │
│    ├─ YES → Stay in HOST_MODE                       │
│    └─ NO  → Switch to DEVICE_MODE                   │
│                                                      │
└─────────────────────────────────────────────────────┘
```

### LED State Priority

```
Priority 1: ERROR (highest)
Priority 2: DEVICE_ACTIVE (Device mode I/O)
Priority 3: HOST_ACTIVE (Host mode I/O)
Priority 4: IDLE (lowest)
```

---

## Implementation Plan

### Phase 1: Mode Control System
- Create `usb_mode.h` with mode enumeration and control functions
- Implement `usb_mode_set()` and `usb_mode_get()` functions
- Add mode switching logic with proper cleanup

### Phase 2: Automatic Mode Detection
- Implement USB device detection
- Implement host connection detection
- Add automatic mode switching based on connections

### Phase 3: LED Priority System
- Implement LED priority management
- Update LED state based on active mode
- Handle LED conflicts

### Phase 4: Integration Testing
- Test mode switching
- Test LED state transitions
- Test file operations in each mode
- Test rapid mode switching

---

## API Design

### Mode Control Functions

```c
// Set USB mode
bool usb_mode_set(usb_mode_t mode);

// Get current USB mode
usb_mode_t usb_mode_get(void);

// Check if mode switching is in progress
bool usb_mode_is_switching(void);

// Wait for mode switch to complete
bool usb_mode_wait_ready(uint32_t timeout_ms);
```

### Mode Status Functions

```c
// Check if device mode is active
bool usb_mode_is_device_active(void);

// Check if host mode is active
bool usb_mode_is_host_active(void);

// Get mode status string
const char* usb_mode_get_status_string(void);
```

---

## Resource Cleanup Strategy

### When Switching from Device to Host

1. Stop I/O monitor task
2. Unmount internal FATFS
3. Uninstall MSC driver
4. Uninstall TinyUSB device stack
5. Initialize USB Host mode
6. Mount external FATFS
7. Start host detection task

### When Switching from Host to Device

1. Stop host detection task
2. Unmount external FATFS
3. Deinitialize USB Host mode
4. Initialize TinyUSB device stack
5. Install MSC driver
6. Mount internal FATFS
7. Start I/O monitor task

---

## Error Handling

### Mode Switch Failures

- Log error with reason
- Revert to previous mode
- Set LED to ERROR state
- Retry after timeout

### Resource Conflicts

- Detect conflicts during initialization
- Gracefully handle resource unavailability
- Provide fallback modes

---

## Performance Considerations

### Mode Switch Time

- Target: < 1 second
- Includes cleanup, initialization, and mount operations
- May vary based on filesystem state

### Memory Usage

- Device mode: ~50 KB
- Host mode: ~40 KB
- Shared: ~30 KB
- Total: ~120 KB (within ESP32-S3 limits)

---

## Testing Strategy

### Unit Tests

- Mode switching logic
- LED priority system
- Resource cleanup
- Error handling

### Integration Tests

- Device mode → Host mode switching
- Host mode → Device mode switching
- Rapid mode switching
- File operations in each mode
- LED state transitions

### Hardware Tests

- USB device connection/disconnection
- External USB device connection/disconnection
- Mode switching with active I/O
- LED indicator accuracy

---

## Future Enhancements

1. **Dual USB Controllers**: Support simultaneous Device + Host modes
2. **USB Hub Support**: Connect multiple external USB devices
3. **Mode Profiles**: Save and restore mode configurations
4. **Performance Optimization**: Reduce mode switch time
5. **Advanced LED Patterns**: More detailed status indication

---

## References

- [ESP-IDF USB Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/usb_host.html)
- [TinyUSB Documentation](https://docs.tinyusb.org/)
- [ESP32-S3 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)

