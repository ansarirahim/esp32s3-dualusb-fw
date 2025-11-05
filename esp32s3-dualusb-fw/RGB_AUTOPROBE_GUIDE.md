# WS2812 RGB LED Auto-Detection and Persistence Guide

## Overview

This feature implements **automatic GPIO pin detection** for WS2812 RGB LEDs with **NVS persistence**, allowing the same firmware binary to work on multiple hardware variants without source code changes.

## Problem Solved

Previously, the firmware had hard-coded GPIO pin assignments:
- Your board: GPIO 48
- Michael's board: GPIO 38
- Different hardware variants required manual source code edits

**Solution:** Auto-detect the correct pin on first boot and remember it permanently.

---

## How It Works

### Boot Sequence

1. **First Boot (No Saved Value)**
   - System initializes NVS and LED auto-probe
   - Reads configuration from `sdkconfig.defaults`
   - Tests candidate pins in order: `38, 48` (configurable)
   - When a pin responds (LED lights up), saves it to NVS
   - Uses that pin for all subsequent operations

2. **Subsequent Boots (Saved Value Exists)**
   - System reads saved GPIO from NVS
   - Skips auto-probe (fast boot)
   - Uses saved pin immediately

3. **Force Re-probe (Optional)**
   - Set `CONFIG_RGB_WS2812_FORCE_REPROBE=y` in `sdkconfig.defaults`
   - System re-probes all candidates on every boot
   - Useful for debugging or testing different hardware

### Auto-Probe Algorithm

```
1. Check NVS for saved GPIO
   ├─ If found and valid → Use it (fast path)
   └─ If not found → Continue to step 2

2. Parse candidate pins from CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES
   └─ Default: "38,48" (test GPIO 38 first, then GPIO 48)

3. For each candidate pin:
   ├─ Initialize WS2812 driver on that pin
   ├─ Send test pattern (dim white: RGB 10,10,10)
   ├─ Wait CONFIG_RGB_WS2812_AUTOPROBE_TIMEOUT_MS (default: 200ms)
   ├─ If successful → Save to NVS and return
   └─ If failed → Try next candidate

4. If all candidates fail:
   └─ Use CONFIG_RGB_WS2812_GPIO_DEFAULT (fallback)
```

---

## Configuration

### Kconfig Options

All options are in `main/Kconfig`:

```kconfig
CONFIG_RGB_WS2812_ENABLED
    Enable/disable WS2812 RGB LED support
    Default: y

CONFIG_RGB_WS2812_GPIO_DEFAULT
    Fallback GPIO if auto-probe fails
    Range: 0-48
    Default: 38

CONFIG_RGB_WS2812_AUTOPROBE
    Enable automatic GPIO detection
    Default: y

CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES
    Comma-separated list of GPIO pins to test
    Format: "38,48" or "48,38"
    Default: "38,48"

CONFIG_RGB_WS2812_AUTOPROBE_TIMEOUT_MS
    Time to wait for LED response per pin
    Range: 100-1000 ms
    Default: 200 ms

CONFIG_RGB_WS2812_FORCE_REPROBE
    Force re-probe on every boot (debugging only)
    Default: n
```

### sdkconfig.defaults

Default configuration for Michael's board (GPIO 38 preferred):

```
CONFIG_RGB_WS2812_ENABLED=y
CONFIG_RGB_WS2812_GPIO_DEFAULT=38
CONFIG_RGB_WS2812_AUTOPROBE=y
CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES="38,48"
CONFIG_RGB_WS2812_AUTOPROBE_TIMEOUT_MS=200
CONFIG_RGB_WS2812_FORCE_REPROBE=n
```

For your board (GPIO 48 preferred), modify:

```
CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES="48,38"
CONFIG_RGB_WS2812_GPIO_DEFAULT=48
```

---

## API Reference

### Initialization

```c
#include "led_autoprobe.h"

// Initialize auto-probe system (call once at startup)
esp_err_t led_autoprobe_init(void);

// Resolve GPIO pin (auto-detect or use saved value)
int gpio_pin = led_autoprobe_resolve_gpio();
```

### Usage in main.c

```c
void app_main(void) {
    // Initialize auto-probe
    if (led_autoprobe_init() != ESP_OK) {
        ESP_LOGW(TAG, "Failed to initialize LED auto-probe");
    }

    // Resolve GPIO (auto-detect or use saved)
    int rgb_gpio = led_autoprobe_resolve_gpio();
    ESP_LOGI(TAG, "Using RGB GPIO: %d", rgb_gpio);

    // Initialize LED with auto-detected GPIO
    led_init();  // Uses auto-detected GPIO internally
}
```

### Query Functions

```c
// Get currently detected/saved GPIO
int gpio = led_autoprobe_get_gpio();

// Force re-probe on next resolution
esp_err_t err = led_autoprobe_force_reprobe();

// Clear saved GPIO from NVS
esp_err_t err = led_autoprobe_clear_saved_gpio();

// Get diagnostic information
char diag[256];
led_autoprobe_get_diagnostics(diag, sizeof(diag));
ESP_LOGI(TAG, "%s", diag);
```

---

## Testing Procedure

### Test 1: Auto-Probe on First Boot

**Setup:**
1. Erase NVS: `idf.py erase-flash`
2. Build and flash: `idf.py build && idf.py -p COM7 flash`
3. Monitor: `idf.py -p COM7 monitor`

**Expected Output:**
```
[led_autoprobe] Initializing LED auto-probe system
[led_autoprobe] Starting auto-probe for WS2812 GPIO pin...
[led_autoprobe] Testing 2 candidate pins
[led_autoprobe] Testing WS2812 on GPIO 38...
[led_autoprobe] ✓ WS2812 detected on GPIO 38
[led_autoprobe] Saving detected GPIO 38 to NVS
[led_autoprobe] Using saved RGB GPIO from NVS: 38
```

### Test 2: Use Saved Value on Reboot

**Setup:**
1. Reboot device: Press reset button
2. Monitor: `idf.py -p COM7 monitor`

**Expected Output:**
```
[led_autoprobe] Using saved RGB GPIO from NVS: 38
```

Note: No re-probing, fast boot!

### Test 3: Force Re-Probe

**Setup:**
1. Set `CONFIG_RGB_WS2812_FORCE_REPROBE=y` in `sdkconfig.defaults`
2. Build and flash: `idf.py build && idf.py -p COM7 flash`
3. Monitor: `idf.py -p COM7 monitor`

**Expected Output:**
```
[led_autoprobe] Starting auto-probe for WS2812 GPIO pin...
[led_autoprobe] Testing WS2812 on GPIO 38...
[led_autoprobe] ✓ WS2812 detected on GPIO 38
```

### Test 4: Different Hardware Variant

**Setup:**
1. Modify `CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES="48,38"` (test GPIO 48 first)
2. Erase NVS: `idf.py erase-flash`
3. Build and flash on board with GPIO 48 LED
4. Monitor: `idf.py -p COM7 monitor`

**Expected Output:**
```
[led_autoprobe] Testing WS2812 on GPIO 48...
[led_autoprobe] ✓ WS2812 detected on GPIO 48
[led_autoprobe] Saving detected GPIO 48 to NVS
```

---

## NVS Storage

### Namespace: "led"

| Key | Type | Value | Description |
|-----|------|-------|-------------|
| `rgb_gpio` | i32 | 0-48 | Detected/saved GPIO pin number |

### Viewing NVS Contents

```bash
# Dump NVS partition
esptool.py -p COM7 read_flash 0x9000 0x6000 nvs_dump.bin

# Or use ESP-IDF NVS utility
python $IDF_PATH/components/nvs_flash/nvs_partition_gen/nvs_partition_gen.py \
    --input nvs_dump.bin --output nvs_dump.csv
```

---

## Troubleshooting

### LED Not Detected

**Symptom:** Auto-probe fails on all candidates, falls back to default GPIO

**Solutions:**
1. Verify LED is connected to one of the candidate pins
2. Check LED power supply (3.3V)
3. Verify LED data line is not damaged
4. Increase `CONFIG_RGB_WS2812_AUTOPROBE_TIMEOUT_MS` to 500ms
5. Add more candidate pins to `CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES`

### Wrong GPIO Detected

**Symptom:** System detects GPIO 48 but LED is on GPIO 38

**Solutions:**
1. Reorder candidates: `CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES="38,48"`
2. Erase NVS: `idf.py erase-flash`
3. Rebuild and reflash

### Slow Boot

**Symptom:** Boot takes 2+ seconds due to auto-probe

**Solutions:**
1. Reduce `CONFIG_RGB_WS2812_AUTOPROBE_TIMEOUT_MS` to 100ms
2. Reduce number of candidate pins
3. Disable `CONFIG_RGB_WS2812_FORCE_REPROBE` (should be off by default)

---

## Files Modified

1. **Created:**
   - `main/Kconfig` - Configuration options
   - `main/led_autoprobe.h` - Header file
   - `main/led_autoprobe.c` - Implementation (250+ lines)

2. **Modified:**
   - `main/CMakeLists.txt` - Added led_autoprobe.c and dependencies
   - `main/led_control.h` - Added led_init_with_gpio()
   - `main/led_control.c` - Updated to use auto-detected GPIO
   - `main/main.c` - Added auto-probe initialization
   - `sdkconfig.defaults` - Added RGB configuration

---

## Benefits

✅ **Zero Friction:** Same firmware works on multiple hardware variants
✅ **No Hard-Coding:** No need to edit source files for different boards
✅ **Self-Healing:** Automatically detects and remembers correct pin
✅ **Fast Boot:** Subsequent boots skip probing (uses saved value)
✅ **Persistent:** Pin is saved to NVS and remembered across reboots
✅ **Configurable:** All behavior controlled via Kconfig
✅ **Debuggable:** Comprehensive logging and diagnostics
✅ **Extensible:** Easy to add more candidate pins or features

---

## Future Enhancements

- Serial command to override GPIO: `LED:GPIO=<pin>`
- RGB LED state feedback for automator FSM
- Support for multiple RGB LEDs
- Automatic brightness adjustment
- Color palette configuration


