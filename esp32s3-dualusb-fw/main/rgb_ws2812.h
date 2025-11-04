#ifndef RGB_WS2812_H
#define RGB_WS2812_H

#include <stdint.h>
#include "esp_err.h"

/**
 * @brief Initialize RGB WS2812 LED strip
 * @param gpio_num GPIO pin number for data line
 * @param num_leds Number of LEDs in the strip
 * @return ESP_OK on success, or error code if disabled
 */
esp_err_t rgb_init(uint32_t gpio_num, uint32_t num_leds);

/**
 * @brief Set color of a single LED
 * @param index LED index (0-based)
 * @param red Red component (0-255)
 * @param green Green component (0-255)
 * @param blue Blue component (0-255)
 * @return ESP_OK on success
 */
esp_err_t rgb_set_color(uint32_t index, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief Refresh/update the LED strip display
 * @return ESP_OK on success
 */
esp_err_t rgb_refresh(void);

/**
 * @brief Clear all LEDs (turn off)
 * @return ESP_OK on success
 */
esp_err_t rgb_clear(void);

/**
 * @brief Deinitialize RGB WS2812 module
 */
void rgb_deinit(void);

#endif // RGB_WS2812_H

