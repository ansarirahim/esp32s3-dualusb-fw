# USB Device Mode (MSC) Documentation

## Overview

USB Device Mode allows the ESP32-S3 to act as a USB Mass Storage device. A host computer can connect and access the internal FATFS volume as if it were a USB drive.

## Features

- **USB Device Mode (MSC)**: Full USB Device support for Mass Storage Class
- **Internal FATFS**: 1 MB internal FATFS volume
- **Block Device**: Sector-level read/write operations (512-byte sectors)
- **SCSI Support**: Full SCSI START/STOP UNIT handling for safe eject
- **I/O Monitoring**: Real-time I/O activity monitoring
- **LED Indicators**: Visual feedback for device status
- **Thread-Safe**: All operations are thread-safe using FreeRTOS semaphores

## Hardware Requirements

### USB Device Pins (ESP32-S3)

- **USB D+**: GPIO20
- **USB D-**: GPIO19
- **VBUS**: 5V power supply
- **GND**: Ground

### Host Computer

- USB-A port
- Windows, macOS, or Linux operating system
- No special drivers required (standard USB MSC support)

## API Reference

### Initialization

```c
bool usb_device_init(void);
```

Initializes USB Device Mode. Must be called after filesystem initialization.

**Returns**: `true` if successful, `false` otherwise

**Example**:
```c
if (usb_device_init()) {
    ESP_LOGI(TAG, "USB Device initialized");
}
```

### Deinitialization

```c
bool usb_device_deinit(void);
```

Cleans up USB Device Mode resources.

**Returns**: `true` if successful, `false` otherwise

### Device Status

```c
bool usb_device_is_connected(void);
```

Checks if a host computer is currently connected.

**Returns**: `true` if connected, `false` otherwise

**Example**:
```c
if (usb_device_is_connected()) {
    ESP_LOGI(TAG, "Host connected");
}
```

## Usage Example

```c
#include "usb_device.h"
#include "esp_log.h"

static const char *TAG = "app";

void app_main(void) {
    // Initialize filesystem first
    if (!fs_init_internal()) {
        ESP_LOGE(TAG, "Failed to initialize filesystem");
        return;
    }
    
    // Initialize USB Device Mode
    if (!usb_device_init()) {
        ESP_LOGE(TAG, "Failed to initialize USB device");
        return;
    }
    
    ESP_LOGI(TAG, "USB Device Mode ready");
    
    // Wait for host connection
    while (!usb_device_is_connected()) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
    
    ESP_LOGI(TAG, "Host connected!");
    
    // Keep running
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
```

## LED Indicators

USB Device Mode uses LED indicators to show status:

- **Idle**: Slow blink (500ms ON / 1500ms OFF) - No host connected
- **Active**: Fast blink (200ms ON / 200ms OFF) - Host connected and active
- **Error**: Solid 3s then slow blink - Error state

## File Operations

### Accessing Files from Host

When connected to a host computer, the ESP32-S3 appears as a USB drive. You can:

1. **Copy files to ESP32-S3**: Drag and drop files from your computer
2. **Copy files from ESP32-S3**: Drag and drop files to your computer
3. **Create folders**: Create new folders on the device
4. **Delete files**: Delete files and folders
5. **Format device**: Format the device (not recommended)

### Safe Eject

Always safely eject the device before disconnecting:

- **Windows**: Right-click drive → Eject
- **macOS**: Drag device to Trash or use Eject button
- **Linux**: Use `umount` command or file manager eject

## Performance

### Transfer Speed

- **Read**: ~500 KB/s (typical)
- **Write**: ~300 KB/s (typical)
- **Varies based on**: File size, filesystem state, host system

### Capacity

- **Total**: 1 MB internal FATFS
- **Usable**: ~900 KB (after filesystem overhead)

## Troubleshooting

### Device Not Detected

1. Verify USB cable connections
2. Check power supply (5V for VBUS)
3. Try a different USB port
4. Try a different host computer

### Files Not Visible

1. Refresh file manager (F5)
2. Safely eject and reconnect
3. Check filesystem is initialized
4. Check logs for errors

### Slow Transfer Speed

1. Use larger files for transfer
2. Close other applications
3. Try a different USB port
4. Check USB cable quality

### Device Disconnects

1. Check USB cable connections
2. Verify power supply is stable
3. Check logs for error messages
4. Try a different host computer

## References

- [ESP-IDF USB Device Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/usb_device.html)
- [TinyUSB Documentation](https://docs.tinyusb.org/)
- [ESP32-S3 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)

## Support

For issues or questions:
- Email: ansarirahim1@gmail.com
- GitHub: https://github.com/ansarirahim
- LinkedIn: https://www.linkedin.com/in/abdul-raheem-ansari-a6871320/

