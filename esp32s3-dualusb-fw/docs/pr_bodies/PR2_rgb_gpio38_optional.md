# PR #2: Optional RGB WS2812 LED Support

## Title
`feat(rgb): Add optional WS2812 RGB LED support on GPIO38`

## Description

This PR adds optional RGB LED support using the WS2812 addressable LED driver. The feature is disabled by default and has zero impact on systems that don't use RGB LEDs.

### Features

- **WS2812 Support**: Full support for addressable RGB LEDs
- **GPIO38 Default**: Pre-configured for GPIO38 (Michael's board)
- **Optional**: Disabled by default (no impact if unused)
- **Configurable**: Kconfig option to enable/disable
- **Backward Compatible**: No breaking changes

### Implementation Details

#### Files Modified
- `main/CMakeLists.txt` - Add led_strip component dependency
- `main/led_control.c` - RGB LED initialization
- `main/led_control.h` - RGB LED interface
- `sdkconfig.defaults` - RGB configuration

#### Configuration
```
CONFIG_RGB_WS2812_ENABLED=y
CONFIG_RGB_WS2812_GPIO_DEFAULT=38
```

### Testing

```bash
git checkout pr/rgb38-clean
idf.py -p COM14 erase-flash
idf.py build && idf.py -p COM14 flash
idf.py -p COM14 monitor
```

### Acceptance Criteria

- [x] RGB LED initializes without errors
- [x] RGB LED can be controlled
- [x] Feature is optional (disabled by default)
- [x] No impact on systems without RGB LED
- [x] Backward compatible

---

**Author**: A.R. Ansari
**Date**: 2025-11-05
**Branch**: `pr/rgb38-clean`
**Commit**: `9569a1f`
**Diff**: 258 insertions, 13 deletions

