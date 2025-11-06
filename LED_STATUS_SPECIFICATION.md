# RGB LED Status Indicators - Technical Specification

**Purpose**: Define RGB LED colors and patterns for USB Host automation workflow  
**Target Hardware**: WS2812B addressable RGB LED on GPIO 48 (COM11) and GPIO 38 (COM14)  
**Implementation**: RMT peripheral with GRB color format  

---

## LED STATE DEFINITIONS

### Existing States (Current Implementation)

| State | Color | Pattern | Duration | Meaning |
|-------|-------|---------|----------|---------|
| `LED_STATE_IDLE` | Green | Slow blink | 500ms ON / 1500ms OFF | Waiting for USB device |
| `LED_STATE_BUSY` | Blue | Fast blink | 200ms ON / 200ms OFF | General activity/I/O |
| `LED_STATE_ERROR` | Red | Solid then off | 3s ON / 1.5s OFF | Error state |

### New States for USB Host Automation

| State | Color | Pattern | Duration | Meaning |
|-------|-------|---------|----------|---------|
| `LED_STATE_USB_PREPARE` | Cyan | Blink | 300ms ON / 300ms OFF | Preparing USB drive |
| `LED_STATE_USB_COPY` | Yellow | Blink | 400ms ON / 400ms OFF | Copying files |
| `LED_STATE_USB_EJECT` | Magenta | Blink | 250ms ON / 250ms OFF | Ejecting USB device |
| `LED_STATE_USB_SUCCESS` | Green | Solid | 2s ON | Cycle completed successfully |
| `LED_STATE_USB_MOUNT_ERROR` | Red | Fast blink | 150ms ON / 150ms OFF | USB mount failed |
| `LED_STATE_USB_FORMAT_ERROR` | Red+Blue | Alternate | 200ms each | USB format failed |
| `LED_STATE_USB_COPY_ERROR` | Red+Yellow | Alternate | 200ms each | File copy failed |

---

## COLOR DEFINITIONS (GRB Format)

**Note**: WS2812B uses GRB byte order, not RGB

```c
// Primary Colors
#define COLOR_RED       {255, 0, 0}      // GRB: (0, 255, 0)
#define COLOR_GREEN     {0, 255, 0}      // GRB: (255, 0, 0)
#define COLOR_BLUE      {0, 0, 255}      // GRB: (0, 0, 255)

// Secondary Colors
#define COLOR_CYAN      {0, 255, 255}    // GRB: (255, 255, 0)
#define COLOR_MAGENTA   {255, 0, 255}    // GRB: (0, 255, 255)
#define COLOR_YELLOW    {255, 255, 0}    // GRB: (255, 0, 255)

// Special
#define COLOR_OFF       {0, 0, 0}        // GRB: (0, 0, 0)
```

---

## PATTERN DEFINITIONS

### Slow Blink (Idle)
```
ON:  500ms
OFF: 1500ms
Total cycle: 2000ms
Use case: Waiting for USB device
```

### Fast Blink (Busy/Error)
```
ON:  200ms
OFF: 200ms
Total cycle: 400ms
Use case: Active I/O or error condition
```

### Prepare Blink (USB Prepare)
```
ON:  300ms
OFF: 300ms
Total cycle: 600ms
Use case: Formatting/preparing USB drive
```

### Copy Blink (File Copy)
```
ON:  400ms
OFF: 400ms
Total cycle: 800ms
Use case: Copying files to USB
```

### Eject Blink (USB Eject)
```
ON:  250ms
OFF: 250ms
Total cycle: 500ms
Use case: Ejecting USB device
```

### Success Solid (Cycle Complete)
```
ON:  2000ms (solid)
OFF: 0ms
Total cycle: 2000ms
Use case: Automation cycle completed
```

### Alternate Blink (Error States)
```
Color1: 200ms
Color2: 200ms
Total cycle: 400ms
Use case: Specific error conditions
```

---

## IMPLEMENTATION APPROACH

### Option 1: Extend Existing LED State Machine
- Add new enum values to `led_state_t`
- Extend `led_animation_task()` with new pattern cases
- Minimal changes to existing code
- **Recommended**: Simpler, maintains backward compatibility

### Option 2: Create Separate LED Status Module
- New module: `led_status.c` / `led_status.h`
- Separate state machine for automation workflow
- More modular but requires more refactoring
- **Not recommended**: Adds complexity

---

## INTEGRATION POINTS

### In USB Host Automation Workflow

```
1. Firmware starts
   → LED_STATE_IDLE (green slow blink)

2. USB device detected
   → LED_STATE_USB_PREPARE (cyan blink)
   → Prepare USB drive (format, label)

3. Files ready to copy
   → LED_STATE_USB_COPY (yellow blink)
   → Copy files from /storage to USB

4. Copy complete
   → LED_STATE_USB_EJECT (magenta blink)
   → Unmount and eject USB

5. Cycle complete
   → LED_STATE_USB_SUCCESS (green solid 2s)
   → Return to LED_STATE_IDLE

6. Error occurs
   → LED_STATE_USB_MOUNT_ERROR (red fast blink)
   → or LED_STATE_USB_FORMAT_ERROR (red+blue alternate)
   → or LED_STATE_USB_COPY_ERROR (red+yellow alternate)
   → Return to LED_STATE_IDLE after timeout
```

---

## TESTING CHECKLIST

- [ ] All LED colors display correctly on COM11 (GPIO 48)
- [ ] All LED colors display correctly on COM14 (GPIO 38)
- [ ] Blink patterns have correct timing
- [ ] Transitions between states are smooth
- [ ] Error states are clearly distinguishable
- [ ] Success state is clearly visible
- [ ] LED responds to state changes immediately
- [ ] No LED flickering or glitches

---

## NOTES

- All timings are approximate and can be adjusted based on user preference
- Colors can be adjusted for better visibility (e.g., brightness levels)
- Consider adding brightness control for different lighting conditions
- Future enhancement: Configurable LED patterns via configuration file


