/**
 * @file led_autoprobe.h
 * @brief WS2812 RGB LED GPIO Auto-Detection and Persistence
 *
 * Provides automatic GPIO pin detection for WS2812 RGB LEDs with NVS persistence.
 * Supports multiple hardware variants without source code changes.
 *
 * @author A.R. Ansari
 * @date 2025-11-05
 * @version 1.0.0
 */

#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize LED auto-probe system
 *
 * Must be called before any LED operations.
 * Initializes NVS and prepares for GPIO detection.
 *
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t led_autoprobe_init(void);

/**
 * @brief Resolve WS2812 GPIO pin with MAC address detection, NVS persistence, and fallback
 *
 * Attempts to determine the correct GPIO pin for WS2812 RGB LED using a 4-step process:
 * 1. MAC address-based detection (most reliable - maps chip MAC to GPIO)
 * 2. Previously saved value in NVS (if available and MAC not matched)
 * 3. Auto-probe of candidate pins (if enabled and no saved value)
 * 4. Fallback to CONFIG_RGB_WS2812_GPIO_DEFAULT
 *
 * MAC address mapping allows automatic detection without unreliable GPIO probing.
 * Add your board's MAC address to the mapping table in led_autoprobe.c.
 *
 * On successful detection, the pin is saved to NVS for future boots.
 *
 * @return GPIO pin number (0-48) on success, -1 on error
 */
int led_autoprobe_resolve_gpio(void);

/**
 * @brief Get the currently detected/saved GPIO pin
 *
 * Returns the GPIO pin that was detected or saved in NVS.
 * Must be called after led_autoprobe_resolve_gpio().
 *
 * @return GPIO pin number (0-48), or -1 if not yet resolved
 */
int led_autoprobe_get_gpio(void);

/**
 * @brief Force re-probe of all candidate pins
 *
 * Clears NVS saved value and forces re-detection on next call to
 * led_autoprobe_resolve_gpio(). Useful for testing or hardware changes.
 *
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t led_autoprobe_force_reprobe(void);

/**
 * @brief Clear saved GPIO value from NVS
 *
 * Removes the saved GPIO pin from NVS, forcing re-detection on next boot.
 *
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t led_autoprobe_clear_saved_gpio(void);

/**
 * @brief Get diagnostic information about auto-probe
 *
 * Returns a string with information about the detected pin and probe status.
 * Useful for debugging.
 *
 * @param buf Output buffer for diagnostic string
 * @param buf_size Size of output buffer
 * @return Number of characters written (excluding null terminator)
 */
int led_autoprobe_get_diagnostics(char *buf, size_t buf_size);

#ifdef __cplusplus
}
#endif

