# Dual-Mode Operation Guide

## Overview

The ESP32-S3 Dual USB Firmware supports three operational modes:
1. **Device Mode Only** - ESP32-S3 acts as a USB Mass Storage device
2. **Host Mode Only** - ESP32-S3 acts as a USB host to read external USB drives
3. **Dual Mode** - Both Device and Host modes with automatic switching

---

## Operating Modes

### Device Mode Only

ESP32-S3 acts as a USB Mass Storage device. A host computer can connect and access the internal FATFS volume.

**Use Case**: File transfer from computer to ESP32-S3

**LED Indicator**:
- Idle: Slow blink (500ms ON / 1500ms OFF)
- Active: Fast blink (200ms ON / 200ms OFF)
- Error: Solid 3s then slow blink

### Host Mode Only

ESP32-S3 acts as a USB host. An external USB drive can be connected to read/write files.

**Use Case**: Reading data from external USB drives

**LED Indicator**:
- Idle: Slow blink (500ms ON / 1500ms OFF)
- Active: Fast blink (200ms ON / 200ms OFF)
- Error: Solid 3s then slow blink

### Dual Mode (Automatic)

Both Device and Host modes run simultaneously with automatic switching based on connections.

**Behavior**:
- Starts in Device Mode
- Automatically switches to Host Mode when external USB device is detected
- Automatically switches back to Device Mode when external device is disconnected
- Allows rapid switching between modes

**LED Indicator**:
- Shows status of active mode
- Priority: Device > Host > Idle

---

## API Reference

### Initialization

```c
bool usb_mode_init(void);
```

Initializes the USB mode control system. Must be called after USB Device and Host modes are initialized.

**Example**:
```c
if (usb_mode_init()) {
    ESP_LOGI(TAG, "USB Mode initialized");
}
```

### Mode Control

#### Set Mode

```c
bool usb_mode_set(usb_mode_t mode);
```

Sets the USB operation mode.

**Parameters**:
- `USB_MODE_DEVICE_ONLY` - Device mode only
- `USB_MODE_HOST_ONLY` - Host mode only
- `USB_MODE_DUAL_AUTO` - Dual mode with automatic switching
- `USB_MODE_DUAL_MANUAL` - Dual mode with manual switching

**Example**:
```c
// Set to dual mode with automatic switching
usb_mode_set(USB_MODE_DUAL_AUTO);
```

#### Get Mode

```c
usb_mode_t usb_mode_get(void);
```

Returns the currently configured USB operation mode.

### State Management

#### Get State

```c
usb_mode_state_t usb_mode_get_state(void);
```

Returns the current operational state:
- `USB_MODE_STATE_IDLE` - Idle, no active mode
- `USB_MODE_STATE_DEVICE` - Device mode active
- `USB_MODE_STATE_HOST` - Host mode active
- `USB_MODE_STATE_SWITCHING` - Mode switching in progress
- `USB_MODE_STATE_ERROR` - Error state

#### Check if Switching

```c
bool usb_mode_is_switching(void);
```

Returns true if a mode switch is currently in progress.

#### Wait for Ready

```c
bool usb_mode_wait_ready(uint32_t timeout_ms);
```

Blocks until the USB mode is ready or timeout expires.

**Parameters**:
- `timeout_ms` - Timeout in milliseconds (0 = no timeout)

**Returns**: true if ready, false if timeout

### Mode Status

#### Check Device Mode Active

```c
bool usb_mode_is_device_active(void);
```

Returns true if device mode is currently active.

#### Check Host Mode Active

```c
bool usb_mode_is_host_active(void);
```

Returns true if host mode is currently active.

#### Get Status

```c
bool usb_mode_get_status(usb_mode_status_t *status);
```

Retrieves detailed status information.

**Status Structure**:
```c
typedef struct {
    usb_mode_t mode;                /**< Current mode setting */
    usb_mode_state_t state;         /**< Current operational state */
    bool device_connected;          /**< Device mode: host connected */
    bool host_connected;            /**< Host mode: external device connected */
    uint32_t mode_switch_count;     /**< Number of mode switches */
    uint32_t last_switch_time_ms;   /**< Time of last mode switch */
} usb_mode_status_t;
```

#### Get Status String

```c
const char* usb_mode_get_status_string(void);
```

Returns a human-readable status string (e.g., "Device Mode", "Host Mode", "Switching...").

### Connection Notifications

These functions are called internally by USB Device and Host modes to notify the mode control system of connection changes.

```c
void usb_mode_notify_device_connected(void);
void usb_mode_notify_device_disconnected(void);
void usb_mode_notify_host_device_connected(void);
void usb_mode_notify_host_device_disconnected(void);
```

---

## Usage Examples

### Example 1: Device Mode Only

```c
#include "usb_mode.h"

void app_main(void) {
    // Initialize USB systems
    usb_device_init();
    usb_host_init();
    usb_mode_init();
    
    // Set to device mode only
    usb_mode_set(USB_MODE_DEVICE_ONLY);
    
    // Wait for mode to be ready
    usb_mode_wait_ready(5000);
    
    // Check if device mode is active
    if (usb_mode_is_device_active()) {
        ESP_LOGI(TAG, "Device mode active");
    }
}
```

### Example 2: Host Mode Only

```c
void app_main(void) {
    // Initialize USB systems
    usb_device_init();
    usb_host_init();
    usb_mode_init();
    
    // Set to host mode only
    usb_mode_set(USB_MODE_HOST_ONLY);
    
    // Wait for mode to be ready
    usb_mode_wait_ready(5000);
    
    // Check if host mode is active
    if (usb_mode_is_host_active()) {
        ESP_LOGI(TAG, "Host mode active");
    }
}
```

### Example 3: Dual Mode with Automatic Switching

```c
void app_main(void) {
    // Initialize USB systems
    usb_device_init();
    usb_host_init();
    usb_mode_init();
    
    // Set to dual mode with automatic switching
    usb_mode_set(USB_MODE_DUAL_AUTO);
    
    // Wait for mode to be ready
    usb_mode_wait_ready(5000);
    
    // Monitor mode status
    while (1) {
        usb_mode_status_t status;
        if (usb_mode_get_status(&status)) {
            ESP_LOGI(TAG, "Mode: %s", usb_mode_get_status_string());
            ESP_LOGI(TAG, "Device connected: %d", status.device_connected);
            ESP_LOGI(TAG, "Host connected: %d", status.host_connected);
        }
        
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
```

### Example 4: Manual Mode Switching

```c
void app_main(void) {
    // Initialize USB systems
    usb_device_init();
    usb_host_init();
    usb_mode_init();
    
    // Start in device mode
    usb_mode_set(USB_MODE_DEVICE_ONLY);
    usb_mode_wait_ready(5000);
    
    // ... do device mode operations ...
    
    // Switch to host mode
    usb_mode_set(USB_MODE_HOST_ONLY);
    usb_mode_wait_ready(5000);
    
    // ... do host mode operations ...
    
    // Switch back to device mode
    usb_mode_set(USB_MODE_DEVICE_ONLY);
    usb_mode_wait_ready(5000);
}
```

---

## LED Indicators

### Device Mode

- **Idle**: Slow blink (500ms ON / 1500ms OFF) - No host connected
- **Active**: Fast blink (200ms ON / 200ms OFF) - Host connected and active
- **Error**: Solid 3s then slow blink - Error state

### Host Mode

- **Idle**: Slow blink (500ms ON / 1500ms OFF) - No external device connected
- **Active**: Fast blink (200ms ON / 200ms OFF) - External device connected and active
- **Error**: Solid 3s then slow blink - Error state

### Dual Mode

- **Idle**: Slow blink - No connections
- **Active**: Fast blink - Any connection active
- **Error**: Solid 3s then slow blink - Error state

---

## Performance Characteristics

### Mode Switch Time

- Target: < 1 second
- Includes cleanup, initialization, and mount operations
- May vary based on filesystem state

### Memory Usage

- Device mode: ~50 KB
- Host mode: ~40 KB
- Mode control: ~10 KB
- Total: ~100 KB

### CPU Usage

- Idle: < 1% CPU
- Active: 5-10% CPU (depending on I/O activity)
- Mode switching: 20-30% CPU (temporary)

---

## Troubleshooting

### Mode Switch Fails

1. Check logs for error messages
2. Verify USB devices are properly connected
3. Try manual mode switching
4. Check available memory

### LED Not Updating

1. Verify LED is properly connected
2. Check GPIO configuration
3. Verify LED control system is initialized

### Device Not Detected in Host Mode

1. Verify USB device is properly formatted (FAT32 recommended)
2. Check USB cable connections
3. Try a different USB device
4. Check logs for error messages

### Host Not Detecting Device

1. Verify ESP32-S3 is properly powered
2. Check USB cable connections
3. Try a different host computer
4. Check logs for error messages

---

## References

- [USB Device Mode Documentation](USB_DEVICE_MODE.md)
- [USB Host Mode Documentation](USB_HOST_MODE.md)
- [Dual-Mode Architecture](DUAL_MODE_ARCHITECTURE.md)
- [ESP-IDF USB Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/usb_host.html)
- [TinyUSB Documentation](https://docs.tinyusb.org/)

---

## Support

For issues or questions:
- Email: ansarirahim1@gmail.com
- GitHub: https://github.com/ansarirahim
- LinkedIn: https://www.linkedin.com/in/abdul-raheem-ansari-a6871320/

