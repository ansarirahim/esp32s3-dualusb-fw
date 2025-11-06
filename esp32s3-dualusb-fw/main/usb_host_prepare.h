/**
 * @file usb_host_prepare.h
 * @brief USB Host Drive Preparation Interface
 *
 * Provides functions to prepare USB drives for the automation workflow:
 * - Format USB drive with FAT32
 * - Set volume label from configuration file
 * - Handle errors gracefully
 * - Provide LED status feedback
 *
 * @author A.R. Ansari <ansarirahim1@gmail.com>
 * @date 2025-11-06
 * @version 1.0.0
 */

#ifndef USB_HOST_PREPARE_H
#define USB_HOST_PREPARE_H

#include "esp_err.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize USB host preparation module
 *
 * Sets up the USB host preparation system and initializes LED status.
 * Must be called before any other usb_host_prepare_* functions.
 *
 * @return ESP_OK if successful, error code otherwise
 */
esp_err_t usb_host_prepare_init(void);

/**
 * @brief Read FAT volume label from configuration file
 *
 * Reads the volume label from /storage/fatlabel.txt.
 * Falls back to default label "STORAGE" if file not found.
 * Sanitizes label to FAT32 requirements (max 11 characters).
 *
 * @param[out] label_buffer Buffer to store label (must be at least 12 bytes)
 * @param[in] max_len Maximum length of label_buffer
 * @return ESP_OK if successful, ESP_FAIL if error
 */
esp_err_t usb_host_prepare_read_label(char *label_buffer, size_t max_len);

/**
 * @brief Prepare USB drive for automation workflow
 *
 * Performs the following steps:
 * 1. Detect USB drive (must be mounted at /usb)
 * 2. Delete all existing files/partitions
 * 3. Create new FAT32 partition
 * 4. Format with specified volume label
 * 5. Set LED to CYAN (preparing state)
 *
 * This is Option B implementation: Delete partition table + Create FAT32 + Format
 *
 * @param[in] label Volume label to set on USB drive (max 11 chars)
 * @return ESP_OK if successful, error code otherwise
 *
 * Error codes:
 * - ESP_FAIL: General failure
 * - ESP_ERR_NOT_FOUND: USB drive not found
 * - ESP_ERR_INVALID_ARG: Invalid label
 */
esp_err_t usb_host_prepare_drive(const char *label);

/**
 * @brief Check if USB drive is ready for preparation
 *
 * Verifies that:
 * - USB device is connected
 * - USB device is mounted at /usb
 * - USB device is accessible
 *
 * @return true if USB drive is ready, false otherwise
 */
bool usb_host_prepare_is_ready(void);

/**
 * @brief Get last error message
 *
 * Returns a human-readable error message from the last operation.
 * Useful for debugging and logging.
 *
 * @return Pointer to error message string (static buffer)
 */
const char* usb_host_prepare_get_error(void);

/**
 * @brief Cleanup USB host preparation module
 *
 * Releases resources allocated by usb_host_prepare_init().
 *
 * @return ESP_OK if successful, error code otherwise
 */
esp_err_t usb_host_prepare_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* USB_HOST_PREPARE_H */

