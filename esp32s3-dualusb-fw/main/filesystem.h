/*
 * @file filesystem.h
 * @brief Internal FATFS filesystem interface
 *
 * Author: A.R. Ansari <ansarirahim1@gmail.com>
 * Date: 2025-10-20
 */

#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"

/* Mount point for internal FATFS volume */
#define MOUNT_POINT "/storage"

/**
 * @brief Initialize internal FATFS volume
 *
 * Mounts SPI flash at /storage with automatic format on first boot.
 * Creates README.txt on first boot.
 *
 * @return true if successful, false otherwise
 */
bool fs_init_internal(void);

/**
 * @brief Check if file exists
 *
 * @param path File path (e.g., "/storage/test.txt")
 * @return true if exists, false otherwise
 */
bool fs_exists(const char *path);

/**
 * @brief Write test file to filesystem
 *
 * @return true if successful, false otherwise
 */
bool fs_write_test_file(void);

/**
 * @brief Get filesystem statistics
 *
 * @param total_bytes Pointer to store total size
 * @param free_bytes Pointer to store free size
 * @return true if successful, false otherwise
 */
bool fs_get_stats(uint64_t *total_bytes, uint64_t *free_bytes);

/**
 * @brief Unmount filesystem
 *
 * @return true if successful, false otherwise
 */
bool fs_unmount(void);

/**
 * @brief Remount filesystem
 *
 * @return true if successful, false otherwise
 */
bool fs_remount(void);

/**
 * @brief Read label from SPIFFS
 *
 * Reads volume label from /spiffs/fatlabel.txt, sanitizes it for FAT32 (max 11 chars),
 * and returns it. Falls back to "ESP32USB" if file not found.
 *
 * @param[in] path Path to label file (e.g., "/spiffs/fatlabel.txt")
 * @param[out] out Output buffer for label
 * @param[in] out_sz Size of output buffer
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t fs_read_label_from_spiffs(const char *path, char *out, size_t out_sz);

/**
 * @brief Format USB drive and set label in one operation
 *
 * Uses f_mkfs() + f_setlabel() to format USB drive and set volume label.
 * Attempts Option B (combined) first, falls back to Option A (separate) if needed.
 *
 * @param[in] drv Drive letter (e.g., "0:")
 * @param[in] label Volume label (max 11 chars, will be sanitized)
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t fs_mkfs_usb_fat_with_label(const char *drv, const char *label);

/**
 * @brief Delete all files and directories recursively
 *
 * Recursively deletes all contents of a directory.
 *
 * @param[in] root Root directory path (e.g., "0:/")
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t fs_delete_all(const char *root);

/**
 * @brief Set volume label
 *
 * Sets the FAT32 volume label for a drive.
 *
 * @param[in] label Volume label (max 11 chars)
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t fs_set_label(const char *label);

/**
 * @brief Copy directory tree recursively
 *
 * Recursively copies all files and directories from source to destination.
 *
 * @param[in] src_root Source root directory (e.g., "/spiffs/input")
 * @param[in] dst_root Destination root directory (e.g., "0:/")
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t fs_copy_tree(const char *src_root, const char *dst_root);

/**
 * @brief Sync all filesystems
 *
 * Ensures all pending writes are flushed to storage.
 */
void fs_sync_all(void);

#endif /* FILESYSTEM_H */
