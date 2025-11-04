/**
 * @file rgb_ws2812.c
 * @brief Optional RGB WS2812 LED support (disabled by default)
 *
 * This is a stub implementation for future RGB LED support.
 * Currently disabled via CONFIG_RGB_WS2812=n
 * Can be enabled later without affecting existing boards.
 */

#include "rgb_ws2812.h"
#include "esp_log.h"

#if CONFIG_RGB_WS2812

#include "driver/rmt.h"
#include "led_strip.h"

static const char *TAG = "RGB_WS2812";

static led_strip_t *strip = NULL;

esp_err_t rgb_init(uint32_t gpio_num, uint32_t num_leds) {
    ESP_LOGI(TAG, "Initializing RGB WS2812 on GPIO %lu with %lu LEDs", gpio_num, num_leds);

    /* RMT configuration for WS2812 */
    rmt_config_t config = RMT_DEFAULT_CONFIG_OUTPUT(gpio_num, RMT_CHANNEL_0);
    config.clk_div = 2;

    esp_err_t ret = rmt_config(&config);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "RMT config failed: %s", esp_err_to_name(ret));
        return ret;
    }

    ret = rmt_driver_install(config.channel, 0, 0);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "RMT driver install failed: %s", esp_err_to_name(ret));
        return ret;
    }

    /* LED strip configuration */
    led_strip_config_t strip_config = LED_STRIP_DEFAULT_CONFIG(num_leds, (led_strip_dev_t)config.channel);
    strip = led_strip_new_rmt_ws2812(&strip_config);
    if (!strip) {
        ESP_LOGE(TAG, "LED strip creation failed");
        return ESP_FAIL;
    }

    ret = led_strip_init(strip);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "LED strip init failed: %s", esp_err_to_name(ret));
        return ret;
    }

    ESP_LOGI(TAG, "RGB WS2812 initialized successfully");
    return ESP_OK;
}

esp_err_t rgb_set_color(uint32_t index, uint8_t red, uint8_t green, uint8_t blue) {
    if (!strip) {
        return ESP_ERR_INVALID_STATE;
    }

    return led_strip_set_pixel(strip, index, red, green, blue);
}

esp_err_t rgb_refresh(void) {
    if (!strip) {
        return ESP_ERR_INVALID_STATE;
    }

    return led_strip_refresh(strip);
}

esp_err_t rgb_clear(void) {
    if (!strip) {
        return ESP_ERR_INVALID_STATE;
    }

    return led_strip_clear(strip);
}

void rgb_deinit(void) {
    if (strip) {
        led_strip_del(strip);
        strip = NULL;
        ESP_LOGI(TAG, "RGB WS2812 deinitialized");
    }
}

#else

/* Stub implementations when RGB is disabled */

esp_err_t rgb_init(uint32_t gpio_num, uint32_t num_leds) {
    (void)gpio_num;
    (void)num_leds;
    return ESP_OK;
}

esp_err_t rgb_set_color(uint32_t index, uint8_t red, uint8_t green, uint8_t blue) {
    (void)index;
    (void)red;
    (void)green;
    (void)blue;
    return ESP_OK;
}

esp_err_t rgb_refresh(void) {
    return ESP_OK;
}

esp_err_t rgb_clear(void) {
    return ESP_OK;
}

void rgb_deinit(void) {
    /* No-op when disabled */
}

#endif /* CONFIG_RGB_WS2812 */

