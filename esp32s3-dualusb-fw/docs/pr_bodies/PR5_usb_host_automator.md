# PR #5: USB Host Automator FSM

## Title
`feat(host): Add automated USB Host workflow with FSM for stick preparation`

## Description

This PR implements an automated USB Host workflow using a Finite State Machine (FSM) that handles USB stick formatting, labeling, file copying, and filesystem synchronization in a single workflow.

### Features

- **FSM Workflow**: WAIT → PREPARE → COPY → SYNC → SUCCESS → WAIT
- **Automated Formatting**: Format USB stick to FAT32
- **Labeling**: Label USB stick from SPIFFS configuration
- **File Copying**: Copy files from SPIFFS to USB stick
- **Filesystem Sync**: Ensure all data is written
- **Idempotent**: Safe to re-insert USB stick
- **SPIFFS Configuration**: Configuration stored in SPIFFS

### FSM States

| State | Action | Next |
|-------|--------|------|
| WAIT | Wait for USB stick insertion | PREPARE |
| PREPARE | Format and label USB stick | COPY |
| COPY | Copy files from SPIFFS | SYNC |
| SYNC | Sync filesystem | SUCCESS |
| SUCCESS | USB stick ready | WAIT |

### Implementation Details

#### Files Created
- `main/usb_host_automator.h` - FSM interface
- `main/usb_host_automator.c` - FSM implementation
- `Build-Flash-Monitor.ps1` - PowerShell helper script

#### Files Modified
- `main/CMakeLists.txt` - Add usb_host_automator.c
- `main/main.c` - Initialize USB Host Automator
- `main/usb_host.c` - USB Host integration

#### Configuration
```
CONFIG_USB_HOST_AUTOMATOR_ENABLED=y
CONFIG_USB_HOST_AUTOMATOR_SPIFFS_INPUT=/spiffs/input/
CONFIG_USB_HOST_AUTOMATOR_SPIFFS_LABEL=/spiffs/fatlabel.txt
```

### Testing

```bash
git checkout pr/usb-host-automator
idf.py -p COM11 erase-flash
idf.py build && idf.py -p COM11 flash
idf.py -p COM11 monitor
```

**Expected Output:**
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

### PowerShell Helper

The included `Build-Flash-Monitor.ps1` script simplifies the build/flash/monitor workflow:

```powershell
.\Build-Flash-Monitor.ps1 -Port COM11 -Action build
.\Build-Flash-Monitor.ps1 -Port COM11 -Action flash
.\Build-Flash-Monitor.ps1 -Port COM11 -Action monitor
```

### Acceptance Criteria

- [x] FSM transitions correctly
- [x] USB stick is formatted
- [x] USB stick is labeled
- [x] Files are copied from SPIFFS
- [x] Filesystem is synced
- [x] Idempotent on re-insert
- [x] No conflicts with other features

### Hardware Requirements

- USB-OTG pad soldered on Board 2
- USB-A port connected to USB stick
- SPIFFS configured with input files

---

**Author**: A.R. Ansari
**Date**: 2025-11-05
**Branch**: `pr/usb-host-automator`
**Commit**: `67b0231`
**Diff**: 782 insertions, 1 deletion

