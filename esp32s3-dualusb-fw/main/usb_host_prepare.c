/**
 * @file usb_host_prepare.c
 * @brief USB Host Drive Preparation Implementation
 *
 * Implements USB drive preparation for the automation workflow:
 * - Format USB drive with FAT32
 * - Set volume label from configuration file
 * - Handle errors gracefully
 * - Provide LED status feedback
 *
 * @author A.R. Ansari <ansarirahim1@gmail.com>
 * @date 2025-11-06
 * @version 1.0.0
 */

#include "usb_host_prepare.h"
#include "usb_host.h"
#include "filesystem.h"
#include "led_control.h"
#include "esp_log.h"
#include "esp_err.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "usb_prepare";

/* Error message buffer */
static char g_error_msg[256] = {0};

/* USB drive mount point */
#define USB_MOUNT_POINT "/usb"

/* USB drive letter for FatFS */
#define USB_DRIVE_LETTER "0:"

/* Default label if fatlabel.txt not found */
#define DEFAULT_LABEL "STORAGE"

/* Maximum label length for FAT32 */
#define MAX_LABEL_LEN 11

/**
 * @brief Sanitize label for FAT32 compatibility
 *
 * Ensures label meets FAT32 requirements:
 * - Maximum 11 characters
 * - No invalid characters
 * - Uppercase only
 *
 * @param[in,out] label Label to sanitize
 * @return true if valid, false if invalid
 */
static bool sanitize_label(char *label) {
    if (!label || strlen(label) == 0) {
        return false;
    }

    if (strlen(label) > MAX_LABEL_LEN) {
        label[MAX_LABEL_LEN] = '\0';
    }

    /* Convert to uppercase and validate characters */
    for (int i = 0; label[i] != '\0'; i++) {
        char c = label[i];
        if ((c >= 'a' && c <= 'z')) {
            label[i] = c - 32;  /* Convert to uppercase */
        } else if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || 
                   c == '_' || c == '-' || c == ' ') {
            /* Valid characters */
            continue;
        } else {
            /* Invalid character */
            snprintf(g_error_msg, sizeof(g_error_msg),
                    "Invalid character in label: '%c'", c);
            return false;
        }
    }

    return true;
}

esp_err_t usb_host_prepare_init(void) {
    ESP_LOGI(TAG, "Initializing USB host preparation module");
    
    /* Initialize LED to IDLE state */
    led_set_state(LED_STATE_IDLE);
    
    return ESP_OK;
}

esp_err_t usb_host_prepare_read_label(char *label_buffer, size_t max_len) {
    if (!label_buffer || max_len < 2) {
        snprintf(g_error_msg, sizeof(g_error_msg), "Invalid buffer");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Reading FAT label from /storage/fatlabel.txt");

    /* Try to read label from file */
    FILE *f = fopen("/storage/fatlabel.txt", "r");
    if (f == NULL) {
        ESP_LOGW(TAG, "fatlabel.txt not found, using default label: %s", DEFAULT_LABEL);
        strncpy(label_buffer, DEFAULT_LABEL, max_len - 1);
        label_buffer[max_len - 1] = '\0';
        return ESP_OK;
    }

    /* Read label from file */
    char line[64] = {0};
    if (fgets(line, sizeof(line), f) == NULL) {
        fclose(f);
        ESP_LOGW(TAG, "Failed to read label, using default: %s", DEFAULT_LABEL);
        strncpy(label_buffer, DEFAULT_LABEL, max_len - 1);
        label_buffer[max_len - 1] = '\0';
        return ESP_OK;
    }

    fclose(f);

    /* Remove newline if present */
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }

    /* Trim whitespace */
    char *start = line;
    while (*start == ' ' || *start == '\t') start++;
    
    if (strlen(start) == 0) {
        ESP_LOGW(TAG, "Empty label in file, using default: %s", DEFAULT_LABEL);
        strncpy(label_buffer, DEFAULT_LABEL, max_len - 1);
        label_buffer[max_len - 1] = '\0';
        return ESP_OK;
    }

    /* Copy to output buffer */
    strncpy(label_buffer, start, max_len - 1);
    label_buffer[max_len - 1] = '\0';

    /* Sanitize label */
    if (!sanitize_label(label_buffer)) {
        ESP_LOGE(TAG, "Invalid label: %s", g_error_msg);
        strncpy(label_buffer, DEFAULT_LABEL, max_len - 1);
        label_buffer[max_len - 1] = '\0';
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Read label from file: %s", label_buffer);
    return ESP_OK;
}

bool usb_host_prepare_is_ready(void) {
    /* Check if USB device is connected */
    if (!usb_host_device_connected()) {
        snprintf(g_error_msg, sizeof(g_error_msg), "USB device not connected");
        return false;
    }

    /* Check if USB is mounted */
    if (!fs_exists(USB_MOUNT_POINT)) {
        snprintf(g_error_msg, sizeof(g_error_msg), "USB not mounted at %s", USB_MOUNT_POINT);
        return false;
    }

    return true;
}

esp_err_t usb_host_prepare_drive(const char *label) {
    if (!label) {
        snprintf(g_error_msg, sizeof(g_error_msg), "Label is NULL");
        led_set_state(LED_STATE_ERROR);
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Preparing USB drive with label: %s", label);
    
    /* Set LED to CYAN (preparing state) */
    led_set_state(LED_STATE_USB_PREPARE);

    /* Check if USB is ready */
    if (!usb_host_prepare_is_ready()) {
        ESP_LOGE(TAG, "USB not ready: %s", g_error_msg);
        led_set_state(LED_STATE_USB_MOUNT_ERROR);
        return ESP_FAIL;
    }

    /* Delete all files on USB drive */
    ESP_LOGI(TAG, "Deleting all files from USB drive");
    esp_err_t ret = fs_delete_all(USB_DRIVE_LETTER "/");
    if (ret != ESP_OK) {
        snprintf(g_error_msg, sizeof(g_error_msg), "Failed to delete files (0x%x)", ret);
        ESP_LOGE(TAG, "%s", g_error_msg);
        led_set_state(LED_STATE_USB_FORMAT_ERROR);
        return ret;
    }

    /* Format USB drive with FAT32 and set label */
    ESP_LOGI(TAG, "Formatting USB drive with FAT32");
    ret = fs_mkfs_usb_fat_with_label(USB_DRIVE_LETTER, label);
    if (ret != ESP_OK) {
        snprintf(g_error_msg, sizeof(g_error_msg), "Failed to format USB (0x%x)", ret);
        ESP_LOGE(TAG, "%s", g_error_msg);
        led_set_state(LED_STATE_USB_FORMAT_ERROR);
        return ret;
    }

    /* Sync filesystems to ensure data is written */
    ESP_LOGI(TAG, "Syncing filesystems");
    fs_sync_all();

    ESP_LOGI(TAG, "USB drive preparation complete");
    return ESP_OK;
}

const char* usb_host_prepare_get_error(void) {
    if (strlen(g_error_msg) == 0) {
        return "No error";
    }
    return g_error_msg;
}

esp_err_t usb_host_prepare_deinit(void) {
    ESP_LOGI(TAG, "Deinitializing USB host preparation module");
    memset(g_error_msg, 0, sizeof(g_error_msg));
    return ESP_OK;
}

