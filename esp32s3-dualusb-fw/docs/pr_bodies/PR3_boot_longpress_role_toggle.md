# PR #3: BOOT Long-Press USB Role Toggle

## Title
`feat(usb): Add BOOT button long-press to toggle USB DEVICE ↔ HOST mode`

## Description

This PR adds the ability to toggle between USB Device and Host modes by holding the BOOT button for 3+ seconds. The selected mode persists across reboots via NVS storage.

### Features

- **Long-Press Detection**: Hold BOOT button for 3+ seconds to toggle
- **Mode Persistence**: Selected mode is saved to NVS and persists across reboots
- **Boot Banner**: Shows current USB mode at startup
- **Visual Feedback**: LED pattern changes based on mode
- **Backward Compatible**: No breaking changes

### Implementation Details

#### Files Modified
- `main/main.c` - BOOT button handler and mode toggle logic
- `main/usb_device.c` - USB device mode initialization
- `main/usb_host.c` - USB host mode initialization

#### Configuration
```
CONFIG_USB_ROLE_TOGGLE_ENABLED=y
CONFIG_USB_ROLE_TOGGLE_LONG_PRESS_MS=3000
```

### Usage

1. **Toggle Mode**: Hold BOOT button for 3+ seconds
2. **Verify**: Check boot banner for current mode
3. **Persist**: Mode is automatically saved to NVS

### Testing

```bash
git checkout pr/host-toggle-clean
idf.py -p COM14 erase-flash
idf.py build && idf.py -p COM14 flash
idf.py -p COM14 monitor
```

**Expected Output:**
```
[main] Boot banner: USB Role = DEVICE
[main] Hold BOOT button to toggle USB role
```

**After Long-Press:**
```
[main] BOOT button long-press detected
[main] Toggling USB role: DEVICE → HOST
[main] Saving USB role to NVS
[main] Rebooting...
```

### Acceptance Criteria

- [x] Long-press detection works
- [x] Mode toggle works
- [x] Mode persists across reboot
- [x] Boot banner shows current mode
- [x] No conflicts with other features
- [x] Backward compatible

---

**Author**: A.R. Ansari
**Date**: 2025-11-05
**Branch**: `pr/host-toggle-clean`
**Commit**: `c3a2130`
**Diff**: 664 insertions, 13 deletions

