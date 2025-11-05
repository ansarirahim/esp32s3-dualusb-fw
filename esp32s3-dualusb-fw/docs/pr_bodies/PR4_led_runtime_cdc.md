# PR #4: LED Runtime Configuration via USB CDC

## Title
`feat(cdc): Add AT-style serial commands for LED control via USB CDC`

## Description

This PR adds AT-style serial commands for real-time LED control via USB CDC (Communications Device Class). Users can now control LED patterns and RGB colors without recompiling firmware.

### Features

- **AT+LED Commands**: Control LED on/off and patterns
- **AT+RGB Commands**: Set RGB color (RRGGBB format)
- **Query Commands**: AT+LED? to query current state
- **USB CDC Interface**: Commands via serial terminal
- **Real-time Control**: Immediate effect without reboot

### Commands

| Command | Description | Example |
|---------|-------------|---------|
| `AT+LED=ON` | Turn LED on | `AT+LED=ON` |
| `AT+LED=OFF` | Turn LED off | `AT+LED=OFF` |
| `AT+LED=HEARTBEAT` | Heartbeat pattern | `AT+LED=HEARTBEAT` |
| `AT+RGB=RRGGBB` | Set RGB color | `AT+RGB=FF0000` (red) |
| `AT+LED?` | Query LED state | `AT+LED?` |

### Implementation Details

#### Files Modified
- `main/main.c` - CDC command handler
- `main/led_control.c` - LED control functions
- `main/usb_device.c` - USB CDC integration

#### Configuration
```
CONFIG_LED_RUNTIME_CONFIG_ENABLED=y
CONFIG_LED_CDC_ENABLED=y
```

### Testing

```bash
git checkout pr/led-runtime-config
idf.py -p COM14 erase-flash
idf.py build && idf.py -p COM14 flash
idf.py -p COM14 monitor
```

**Serial Terminal Setup:**
- Port: COM14
- Baud Rate: 115200
- Data Bits: 8
- Stop Bits: 1
- Parity: None

**Test Commands:**
```
AT+LED=ON
AT+LED=OFF
AT+RGB=FF0000
AT+LED?
```

### Acceptance Criteria

- [x] AT+LED commands work
- [x] AT+RGB commands work
- [x] Query commands work
- [x] Commands are logged
- [x] No conflicts with other features
- [x] Backward compatible

---

**Author**: A.R. Ansari
**Date**: 2025-11-05
**Branch**: `pr/led-runtime-config`
**Commit**: `41d61e3`
**Diff**: 384 insertions, 18 deletions

