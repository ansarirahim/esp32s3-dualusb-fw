# USB Host Mode (MSC) Documentation

## Overview

USB Host Mode allows the ESP32-S3 to act as a USB host and communicate with external USB Mass Storage devices (USB drives, external hard drives, etc.). This enables reading and writing files from/to external USB storage.

## Features

- **USB Host Mode (MSC)**: Full USB Host support for Mass Storage Class devices
- **External USB Drive Support**: Read/write files from external USB drives
- **File Operations**: Complete file read/write/list functionality
- **Device Detection**: Automatic detection of connected USB devices
- **Error Handling**: Comprehensive error handling and recovery
- **LED Indicators**: Visual feedback for host mode status
- **Thread-Safe**: All operations are thread-safe using FreeRTOS semaphores

## Hardware Requirements

### USB Host Pins (ESP32-S3)

The ESP32-S3 has built-in USB Host support on the following pins:

- **USB D+**: GPIO20
- **USB D-**: GPIO19
- **VBUS**: 5V power supply
- **GND**: Ground

### External USB Device

- Standard USB Mass Storage device (USB drive, external hard drive, etc.)
- USB-A to USB-C adapter cable (if needed)
- 5V power supply for high-power devices

## API Reference

### Initialization

```c
bool usb_host_init(void);
```

Initializes USB Host Mode. Must be called before any other USB Host functions.

**Returns**: `true` if successful, `false` otherwise

**Example**:
```c
if (usb_host_init()) {
    ESP_LOGI(TAG, "USB Host initialized");
}
```

### Deinitialization

```c
bool usb_host_deinit(void);
```

Cleans up USB Host Mode resources.

**Returns**: `true` if successful, `false` otherwise

### Device Detection

```c
bool usb_host_is_device_connected(void);
```

Checks if a USB device is currently connected and ready.

**Returns**: `true` if device is connected, `false` otherwise

**Example**:
```c
if (usb_host_is_device_connected()) {
    ESP_LOGI(TAG, "USB device connected");
}
```

### State Management

```c
usb_host_state_t usb_host_get_state(void);
```

Gets the current USB Host state.

**Returns**: Current state (IDLE, DEVICE_ATTACHED, DEVICE_READY, ERROR)

**States**:
- `USB_HOST_STATE_IDLE`: No device connected
- `USB_HOST_STATE_DEVICE_ATTACHED`: Device detected, initializing
- `USB_HOST_STATE_DEVICE_READY`: Device ready for operations
- `USB_HOST_STATE_ERROR`: Error state

### Device Information

```c
bool usb_host_get_device_info(usb_host_device_info_t *info);
```

Retrieves information about the connected USB device.

**Parameters**:
- `info`: Pointer to device info structure

**Returns**: `true` if successful, `false` otherwise

**Device Info Structure**:
```c
typedef struct {
    uint16_t vendor_id;        // USB Vendor ID
    uint16_t product_id;       // USB Product ID
    uint32_t total_sectors;    // Total sectors on device
    uint32_t sector_size;      // Sector size in bytes
    char manufacturer[64];     // Manufacturer name
    char product[64];          // Product name
    char serial[64];           // Serial number
} usb_host_device_info_t;
```

### File Operations

#### Read File

```c
int usb_host_read_file(const char *path, uint8_t *buffer, size_t max_size);
```

Reads a file from the external USB drive.

**Parameters**:
- `path`: File path (e.g., "/usb/test.txt")
- `buffer`: Buffer to store file contents
- `max_size`: Maximum bytes to read

**Returns**: Number of bytes read, or -1 on error

**Example**:
```c
uint8_t buffer[1024];
int bytes_read = usb_host_read_file("/usb/data.txt", buffer, sizeof(buffer));
if (bytes_read > 0) {
    ESP_LOGI(TAG, "Read %d bytes", bytes_read);
}
```

#### Write File

```c
int usb_host_write_file(const char *path, const uint8_t *buffer, size_t size);
```

Writes data to a file on the external USB drive.

**Parameters**:
- `path`: File path (e.g., "/usb/test.txt")
- `buffer`: Buffer containing data to write
- `size`: Number of bytes to write

**Returns**: Number of bytes written, or -1 on error

**Example**:
```c
uint8_t data[] = "Hello, USB!";
int bytes_written = usb_host_write_file("/usb/hello.txt", data, sizeof(data));
if (bytes_written > 0) {
    ESP_LOGI(TAG, "Wrote %d bytes", bytes_written);
}
```

#### List Files

```c
int usb_host_list_files(const char *path, char **files, int max_files);
```

Lists files in a directory on the external USB drive.

**Parameters**:
- `path`: Directory path (e.g., "/usb/")
- `files`: Array of file names
- `max_files`: Maximum number of files to list

**Returns**: Number of files listed, or -1 on error

### Device Ejection

```c
bool usb_host_eject_device(void);
```

Safely ejects the USB device.

**Returns**: `true` if successful, `false` otherwise

**Example**:
```c
if (usb_host_eject_device()) {
    ESP_LOGI(TAG, "Device ejected safely");
}
```

## Usage Example

```c
#include "usb_host.h"
#include "esp_log.h"

static const char *TAG = "app";

void app_main(void) {
    // Initialize USB Host Mode
    if (!usb_host_init()) {
        ESP_LOGE(TAG, "Failed to initialize USB Host");
        return;
    }
    
    // Wait for device connection
    vTaskDelay(pdMS_TO_TICKS(2000));
    
    // Check if device is connected
    if (usb_host_is_device_connected()) {
        ESP_LOGI(TAG, "USB device connected!");
        
        // Get device information
        usb_host_device_info_t info;
        if (usb_host_get_device_info(&info)) {
            ESP_LOGI(TAG, "Device: %s (%s)", info.product, info.manufacturer);
            ESP_LOGI(TAG, "Capacity: %u sectors", info.total_sectors);
        }
        
        // Write a file
        const char *data = "Hello from ESP32-S3!";
        int written = usb_host_write_file("/usb/test.txt", 
                                         (const uint8_t *)data, 
                                         strlen(data));
        if (written > 0) {
            ESP_LOGI(TAG, "Wrote %d bytes to /usb/test.txt", written);
        }
        
        // Read the file back
        uint8_t buffer[256];
        int read = usb_host_read_file("/usb/test.txt", buffer, sizeof(buffer));
        if (read > 0) {
            ESP_LOGI(TAG, "Read %d bytes: %s", read, (char *)buffer);
        }
        
        // Safely eject device
        usb_host_eject_device();
    } else {
        ESP_LOGW(TAG, "No USB device connected");
    }
    
    // Cleanup
    usb_host_deinit();
}
```

## LED Indicators

USB Host Mode uses LED indicators to show status:

- **Idle**: Slow blink (500ms ON / 1500ms OFF) - No device connected
- **Active**: Fast blink (200ms ON / 200ms OFF) - Device connected and active
- **Error**: Solid 3s then slow blink - Error state

## Error Handling

All USB Host functions return error codes:

- **Initialization**: Returns `false` on failure
- **File Operations**: Returns `-1` on failure
- **Device Operations**: Returns `false` on failure

Always check return values and handle errors appropriately.

## Thread Safety

All USB Host functions are thread-safe and can be called from multiple FreeRTOS tasks. Internal state is protected using semaphores.

## Limitations

- Supports only Mass Storage Class (MSC) devices
- File operations use standard POSIX file I/O
- Maximum file size depends on available RAM
- Device must be properly formatted (FAT32 recommended)

## Troubleshooting

### Device Not Detected

1. Verify USB cable connections
2. Check power supply (5V for VBUS)
3. Ensure device is properly formatted
4. Try a different USB device

### File Operations Fail

1. Verify device is connected: `usb_host_is_device_connected()`
2. Check file path is correct
3. Ensure sufficient disk space
4. Verify file permissions

### Performance Issues

1. Use larger buffer sizes for file operations
2. Minimize other task activity during transfers
3. Consider using DMA for large transfers

## Testing

USB Host Mode includes comprehensive unit tests:

```bash
# Run tests
./run_tests.sh

# Or on Windows
run_tests.ps1
```

Tests cover:
- Initialization and deinitialization
- Device detection
- State management
- File operations
- Error handling
- Edge cases

## References

- [ESP-IDF USB Host Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/usb_host.html)
- [TinyUSB Documentation](https://docs.tinyusb.org/)
- [ESP32-S3 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)

## Support

For issues or questions:
- Email: ansarirahim1@gmail.com
- GitHub: https://github.com/ansarirahim
- LinkedIn: https://www.linkedin.com/in/abdul-raheem-ansari-a6871320/

