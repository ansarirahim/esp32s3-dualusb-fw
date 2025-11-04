/**
 * @file serial_config.h
 * @brief Serial Port Configuration Interface for LED Runtime Control
 *
 * Provides AT-style command interface for runtime LED configuration via USB CDC.
 * Allows real-time control of LED patterns, brightness, and other parameters.
 *
 * @author A.R. Ansari
 * @date 2025-11-04
 * @version 1.0.0
 */

#ifndef SERIAL_CONFIG_H
#define SERIAL_CONFIG_H

#include "esp_err.h"

/**
 * @brief Initialize serial configuration interface
 *
 * Sets up USB CDC for serial commands and creates FreeRTOS task
 * for command processing.
 *
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t serial_config_init(void);

/**
 * @brief Deinitialize serial configuration interface
 *
 * Stops command processing task and closes serial interface.
 *
 * @return ESP_OK on success
 */
esp_err_t serial_config_deinit(void);

/**
 * @brief Process a serial command
 *
 * Parses and executes a serial command string.
 * Called internally by the serial config task.
 *
 * @param[in] cmd Command string (null-terminated)
 * @return ESP_OK on success, ESP_FAIL on parse error
 */
esp_err_t serial_config_process_command(const char *cmd);

/**
 * @brief Get current LED configuration as JSON
 *
 * Returns current LED state in JSON format for status queries.
 *
 * @param[out] buffer Output buffer for JSON string
 * @param[in] bufsize Size of output buffer
 * @return Number of bytes written, or -1 on error
 */
int serial_config_get_status(char *buffer, size_t bufsize);

#endif // SERIAL_CONFIG_H

