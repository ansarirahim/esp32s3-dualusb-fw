/**
 * @file usb_host_automator.c
 * @brief USB Host Automator Implementation
 *
 * Implements FSM for automated USB stick preparation workflow.
 * Handles format, label, copy, and sync operations with RGB LED feedback.
 *
 * @author A.R. Ansari
 * @date 2025-11-04
 * @version 1.0.0
 */

#include "usb_host_automator.h"
#include "usb_host.h"
#include "filesystem.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

static const char *TAG = "automator";
static TaskHandle_t g_automator_task = NULL;
static automator_state_t g_current_state = AUTOMATOR_STATE_WAIT;

/**
 * @brief Get state name as string
 */
const char *usb_host_automator_state_name(automator_state_t state) {
    switch (state) {
        case AUTOMATOR_STATE_WAIT: return "WAIT";
        case AUTOMATOR_STATE_PREPARE: return "PREPARE";
        case AUTOMATOR_STATE_COPY: return "COPY";
        case AUTOMATOR_STATE_SYNC: return "SYNC";
        case AUTOMATOR_STATE_SUCCESS: return "SUCCESS";
        case AUTOMATOR_STATE_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

/**
 * @brief Set state and log transition
 */
static void set_state(automator_state_t new_state) {
    if (g_current_state != new_state) {
        ESP_LOGI(TAG, "State transition: %s -> %s",
                 usb_host_automator_state_name(g_current_state),
                 usb_host_automator_state_name(new_state));
        g_current_state = new_state;
    }
}

/**
 * @brief Wait for USB insertion
 *
 * Polls for USB MSC device attachment.
 * Returns true when USB is detected.
 */
static bool wait_for_usb(void) {
    ESP_LOGI(TAG, "Waiting for USB device insertion...");

    /* Poll for USB device connection with timeout */
    int timeout_ms = 30000;  /* 30 second timeout */
    int poll_interval_ms = 100;
    int elapsed_ms = 0;

    while (elapsed_ms < timeout_ms) {
        if (usb_host_device_connected()) {
            ESP_LOGI(TAG, "USB device detected!");
            return true;
        }

        vTaskDelay(pdMS_TO_TICKS(poll_interval_ms));
        elapsed_ms += poll_interval_ms;
    }

    ESP_LOGW(TAG, "USB device detection timeout");
    return false;
}

/**
 * @brief Prepare USB drive (format + label)
 */
static bool prepare_usb(void) {
    ESP_LOGI(TAG, "Preparing USB drive...");

    // Read label from SPIFFS
    char label[16];
    if (fs_read_label_from_spiffs("/spiffs/fatlabel.txt", label, sizeof(label)) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to read label from SPIFFS");
        return false;
    }

    // Format USB and set label
    if (fs_mkfs_usb_fat_with_label("0:", label) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to format USB drive");
        return false;
    }

    ESP_LOGI(TAG, "USB drive prepared successfully");
    return true;
}

/**
 * @brief Copy files from SPIFFS to USB
 */
static bool copy_files(void) {
    ESP_LOGI(TAG, "Copying files from SPIFFS to USB...");

    if (fs_copy_tree("/spiffs/input", "0:/") != ESP_OK) {
        ESP_LOGE(TAG, "Failed to copy files");
        return false;
    }

    ESP_LOGI(TAG, "Files copied successfully");
    return true;
}

/**
 * @brief Sync filesystems
 */
static bool sync_filesystems(void) {
    ESP_LOGI(TAG, "Syncing filesystems...");
    fs_sync_all();
    vTaskDelay(pdMS_TO_TICKS(500));  // Brief delay for sync
    ESP_LOGI(TAG, "Sync complete");
    return true;
}

/**
 * @brief Handle success state
 */
static void handle_success(void) {
    ESP_LOGI(TAG, "USB workflow completed successfully!");
    // TODO: Flash white RGB LED
    vTaskDelay(pdMS_TO_TICKS(2000));  // Brief delay before returning to WAIT
}

/**
 * @brief Handle error state
 */
static void handle_error(void) {
    ESP_LOGE(TAG, "USB workflow encountered an error");
    // TODO: Set RGB LED to error state
    vTaskDelay(pdMS_TO_TICKS(3000));  // Delay before retry
}

/**
 * @brief Main automator FSM task
 */
static void automator_task(void *arg) {
    ESP_LOGI(TAG, "USB Host Automator task started");

    while (1) {
        switch (g_current_state) {
            case AUTOMATOR_STATE_WAIT:
                set_state(AUTOMATOR_STATE_WAIT);
                if (wait_for_usb()) {
                    set_state(AUTOMATOR_STATE_PREPARE);
                }
                break;

            case AUTOMATOR_STATE_PREPARE:
                set_state(AUTOMATOR_STATE_PREPARE);
                if (prepare_usb()) {
                    set_state(AUTOMATOR_STATE_COPY);
                } else {
                    set_state(AUTOMATOR_STATE_ERROR);
                }
                break;

            case AUTOMATOR_STATE_COPY:
                set_state(AUTOMATOR_STATE_COPY);
                if (copy_files()) {
                    set_state(AUTOMATOR_STATE_SYNC);
                } else {
                    set_state(AUTOMATOR_STATE_ERROR);
                }
                break;

            case AUTOMATOR_STATE_SYNC:
                set_state(AUTOMATOR_STATE_SYNC);
                if (sync_filesystems()) {
                    set_state(AUTOMATOR_STATE_SUCCESS);
                } else {
                    set_state(AUTOMATOR_STATE_ERROR);
                }
                break;

            case AUTOMATOR_STATE_SUCCESS:
                set_state(AUTOMATOR_STATE_SUCCESS);
                handle_success();
                set_state(AUTOMATOR_STATE_WAIT);
                break;

            case AUTOMATOR_STATE_ERROR:
                set_state(AUTOMATOR_STATE_ERROR);
                handle_error();
                set_state(AUTOMATOR_STATE_WAIT);
                break;

            default:
                set_state(AUTOMATOR_STATE_WAIT);
                break;
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

/**
 * @brief Initialize USB Host Automator
 */
esp_err_t usb_host_automator_init(void) {
    ESP_LOGI(TAG, "Initializing USB Host Automator");

    BaseType_t ret = xTaskCreate(
        automator_task,
        "usb_automator",
        4096,  // Stack size
        NULL,
        2,     // Priority (higher than serial config)
        &g_automator_task
    );

    if (ret != pdPASS) {
        ESP_LOGE(TAG, "Failed to create automator task");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "USB Host Automator initialized");
    return ESP_OK;
}

/**
 * @brief Deinitialize USB Host Automator
 */
esp_err_t usb_host_automator_deinit(void) {
    if (g_automator_task) {
        vTaskDelete(g_automator_task);
        g_automator_task = NULL;
    }
    return ESP_OK;
}

/**
 * @brief Get current automator state
 */
automator_state_t usb_host_automator_get_state(void) {
    return g_current_state;
}

