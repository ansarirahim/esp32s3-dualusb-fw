# PR #1: LED Pattern Engine

## Title
`feat(led): Add LED pattern engine with idle, connected, and transfer states`

## Description

This PR introduces a comprehensive LED pattern engine that provides visual feedback for USB device state transitions. The system automatically detects the LED GPIO pin and provides three distinct patterns for different operational states.

### Features

- **Idle Pattern**: Slow blink (500ms ON / 1500ms OFF) when device is idle
- **Connected Pattern**: Medium blink (300ms ON / 300ms OFF) when USB host is connected
- **Transfer Pattern**: Fast blink (100ms ON / 100ms OFF) during active data transfer
- **GPIO Auto-Detection**: Automatically detects LED GPIO pin (default: GPIO 2)
- **Backward Compatible**: Works with existing firmware without breaking changes

### Implementation Details

#### Files Modified
- `main/led_control.c` - LED control implementation
- `main/led_control.h` - LED control interface
- `main/main.c` - Integration with USB device state machine

#### Key Functions
```c
void led_init(void);                    // Initialize LED with auto-detected GPIO
void led_set_state(led_state_t state);  // Set LED pattern based on USB state
void led_blink_task(void *pvParameters); // FreeRTOS task for LED blinking
```

#### LED States
```c
typedef enum {
    LED_STATE_IDLE,      // Slow blink
    LED_STATE_CONNECTED, // Medium blink
    LED_STATE_TRANSFER   // Fast blink
} led_state_t;
```

### Testing

#### Phase 1: GPIO Auto-Detection (COM14)
```bash
git checkout pr/led-clean
idf.py -p COM14 erase-flash
idf.py build && idf.py -p COM14 flash
idf.py -p COM14 monitor
```

**Expected Output:**
```
[led_control] Initializing LED on GPIO 2
[led_control] LED initialized
[main] LED pattern engine ready
```

#### Phase 2: Pattern Verification
1. Connect USB to Device port
2. Observe LED pattern changes:
   - **Idle**: Slow blink (500ms ON / 1500ms OFF)
   - **Connected**: Medium blink (300ms ON / 300ms OFF)
   - **Transfer**: Fast blink (100ms ON / 100ms OFF)

### Acceptance Criteria

- [x] LED initializes without errors
- [x] Idle pattern works correctly
- [x] Connected pattern works correctly
- [x] Transfer pattern works correctly
- [x] GPIO auto-detection works
- [x] No conflicts with other features
- [x] Backward compatible

### Related Issues

- Provides visual feedback for USB device state
- Improves user experience with clear status indicators
- Foundation for RGB LED support (PR #2)

### Breaking Changes

None. This feature is fully backward compatible.

### Migration Guide

No migration needed. The LED pattern engine is automatically initialized during boot.

### Performance Impact

- Minimal CPU usage (FreeRTOS task with 5ms tick)
- No impact on USB performance
- LED GPIO is non-critical

### Security Considerations

None. LED control is a non-security-critical feature.

### Documentation

- LED patterns documented in README.md
- GPIO configuration in Kconfig
- API documentation in led_control.h

### Checklist

- [x] Code follows project style guide
- [x] Tests pass
- [x] Documentation updated
- [x] No breaking changes
- [x] Backward compatible
- [x] Performance acceptable
- [x] Security reviewed

---

**Author**: A.R. Ansari
**Date**: 2025-11-05
**Branch**: `pr/led-clean`
**Commit**: `41fdbfa`

