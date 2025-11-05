# Build and Flash Guide - One-Command Success

## Quick Start

### For CMD Users
```bash
# Build firmware
build-now.bat

# Flash to COM11
flash-now.bat COM11
```

### For PowerShell Users
```powershell
# Build firmware
.\build.ps1

# Flash to COM11
.\flash.ps1 -ComPort COM11
```

## What These Scripts Do

### build-now.bat / build.ps1
1. ✅ Detects ESP-IDF installation automatically
2. ✅ Sources ESP-IDF environment correctly
3. ✅ Auto-installs missing dependencies (led_strip, nvs_flash)
4. ✅ Performs clean build
5. ✅ Verifies binary was created
6. ✅ Displays clear success/failure messages

### flash-now.bat / flash.ps1
1. ✅ Accepts COM port as parameter
2. ✅ Verifies firmware binary exists
3. ✅ Sources ESP-IDF environment
4. ✅ Kills any existing serial connections
5. ✅ Flashes firmware to device
6. ✅ Displays clear progress and completion

## Features

### Automatic IDF_PATH Detection
Scripts automatically detect ESP-IDF in these locations (in order):
1. `C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5`
2. `%USERPROFILE%\esp-idf`
3. `C:\esp-idf`

If ESP-IDF is in a different location, set the `IDF_PATH` environment variable:
```bash
set IDF_PATH=C:\path\to\esp-idf
```

### Automatic Dependency Resolution
Scripts automatically install required components:
- `espressif/led_strip` - For RGB LED support
- `espressif/nvs_flash` - For NVS storage

### Path Handling
Scripts correctly handle paths with spaces:
- ✅ "Michael USB OTG" directory names
- ✅ Spaces in user profile paths
- ✅ Spaces in component paths

### Shell Compatibility
- ✅ Works in CMD.exe
- ✅ Works in PowerShell
- ✅ Works in PowerShell ISE
- ✅ Works in Windows Terminal

## Usage Examples

### Build Only
```bash
# CMD
build-now.bat

# PowerShell
.\build.ps1
```

### Flash Only (after build)
```bash
# CMD - Flash to COM11
flash-now.bat COM11

# PowerShell - Flash to COM11
.\flash.ps1 -ComPort COM11
```

### Flash with Monitor
```bash
# PowerShell - Flash and start monitor
.\flash.ps1 -ComPort COM11 -Monitor
```

### Clean Build
```bash
# PowerShell - Force clean build
.\build.ps1 -Clean
```

## Troubleshooting

### "ESP-IDF not found"
**Solution**: Set IDF_PATH environment variable
```bash
set IDF_PATH=C:\path\to\esp-idf
```

### "COM port not found"
**Solution**: Verify device is connected and check COM port
```bash
# List available COM ports
mode
```

### "Build failed"
**Solution**: Check error messages and ensure:
1. All dependencies are installed
2. No other build is running
3. Disk space is available

### "Flash failed"
**Solution**: Ensure:
1. Device is connected
2. Device is powered
3. COM port is correct
4. Device is in bootloader mode (hold BOOT button while resetting)

## Environment Variables

### IDF_PATH
Set to ESP-IDF installation directory:
```bash
set IDF_PATH=C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5
```

### IDF_TOOLS_PATH
Set to ESP-IDF tools directory (optional):
```bash
set IDF_TOOLS_PATH=%USERPROFILE%\.espressif
```

## Advanced Usage

### Verbose Output
```powershell
# PowerShell - Show detailed output
.\build.ps1 -Verbose
```

### Custom IDF Path
```bash
# CMD - Set custom IDF path before running
set IDF_PATH=C:\custom\path\to\esp-idf
build-now.bat
```

## Success Indicators

### Build Success
```
============================================================================
✅ BUILD SUCCESSFUL!
============================================================================

Next steps:
  1. Flash firmware: flash-now.bat COM11
  2. Monitor output: idf.py -p COM11 monitor
```

### Flash Success
```
============================================================================
✅ FLASH SUCCESSFUL!
============================================================================

Next steps:
  1. Monitor output: idf.py -p COM11 monitor
  2. Or press RESET button on device to start
```

## Next Steps After Flash

### Monitor Serial Output
```bash
idf.py -p COM11 monitor
```

### Reset Device
Press the RESET button on the ESP32-S3 board to start the firmware.

### Verify LED
- RGB LED should blink with status patterns
- Check GPIO48 for EWeAct board
- Check GPIO38 for Espressif DevKitC-1

## Support

For issues or questions:
1. Check error messages in script output
2. Verify ESP-IDF installation
3. Check device connection and COM port
4. Review troubleshooting section above

