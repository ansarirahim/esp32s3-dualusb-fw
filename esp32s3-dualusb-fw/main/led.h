#ifndef LED_H
#define LED_H

#include <stdint.h>
#include "esp_err.h"

/**
 * @brief LED status patterns
 */
typedef enum {
    LED_PATTERN_OFF = 0,           /**< LED off */
    LED_PATTERN_DEVICE_HEARTBEAT,  /**< Device mode: slow heartbeat (500ms on, 500ms off) */
    LED_PATTERN_HOST_IDLE,         /**< Host mode: fast blink (200ms on, 200ms off) */
    LED_PATTERN_HOST_COPY,         /**< Host copy in progress: bursty (100ms on, 50ms off) */
    LED_PATTERN_OK,                /**< Operation successful: solid on */
    LED_PATTERN_ERROR              /**< Error state: rapid blink (100ms on, 100ms off) */
} led_pattern_t;

/**
 * @brief Initialize LED module
 * @param gpio_num GPIO pin number for LED
 * @return ESP_OK on success
 */
esp_err_t led_init(uint32_t gpio_num);

/**
 * @brief Set LED pattern
 * @param pattern LED pattern to display
 */
void led_set_pattern(led_pattern_t pattern);

/**
 * @brief Get current LED pattern
 * @return Current LED pattern
 */
led_pattern_t led_get_pattern(void);

/**
 * @brief Deinitialize LED module
 */
void led_deinit(void);

/* ---- Backward-compatibility shim (old LED_STATE API) ---- */
typedef enum {
    LED_STATE_IDLE = 0,
    LED_STATE_BUSY,
    LED_STATE_ERROR,
} led_state_t;

static inline void led_set_state(led_state_t s) {
    switch (s) {
        case LED_STATE_BUSY:  led_set_pattern(LED_PATTERN_HOST_IDLE);  break;
        case LED_STATE_ERROR: led_set_pattern(LED_PATTERN_ERROR); break;
        case LED_STATE_IDLE:
        default:              led_set_pattern(LED_PATTERN_DEVICE_HEARTBEAT);  break;
    }
}

#endif // LED_H

