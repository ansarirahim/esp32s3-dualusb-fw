/**
 * @file usb_host.h
 * @brief USB Host Mode Interface
 *
 * @author A.R. Ansari
 * @date 2025-11-05
 * @version 1.0.0
 */

#ifndef USB_HOST_H
#define USB_HOST_H

#include "esp_err.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize USB Host Mode
 *
 * Initializes the USB Host stack for MSC (Mass Storage Class) support.
 * This enables the ESP32-S3 to act as a USB host and communicate with
 * external USB mass storage devices.
 *
 * @return true if initialization successful, false otherwise
 */
bool usb_host_init(void);

/**
 * @brief Deinitialize USB Host Mode
 *
 * Cleans up USB Host resources and stops the host stack.
 *
 * @return ESP_OK if successful, error code otherwise
 */
esp_err_t usb_host_deinit(void);

/**
 * @brief Check if USB device is connected
 *
 * Polls the USB host stack to determine if a USB device is currently
 * connected to the host port.
 *
 * @return true if USB device is connected, false otherwise
 */
bool usb_host_device_connected(void);

/**
 * @brief Mount USB mass storage device
 *
 * Mounts the connected USB mass storage device at the specified mount point.
 *
 * @param mount_point Mount point path (e.g., "/usb")
 * @return ESP_OK if successful, error code otherwise
 */
esp_err_t usb_host_mount_msc(const char *mount_point);

/**
 * @brief Unmount USB mass storage device
 *
 * Unmounts the USB mass storage device from the specified mount point.
 *
 * @param mount_point Mount point path (e.g., "/usb")
 * @return ESP_OK if successful, error code otherwise
 */
esp_err_t usb_host_unmount_msc(const char *mount_point);

#ifdef __cplusplus
}
#endif

#endif /* USB_HOST_H */

