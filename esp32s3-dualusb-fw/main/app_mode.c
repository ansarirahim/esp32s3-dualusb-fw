/**
 * @file app_mode.c
 * @brief Application mode selection implementation
 *
 * Detects BOOT1 (GPIO0) state to select between DEVICE and HOST modes.
 */

#include "app_mode.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "app_mode";

#ifndef CONFIG_APP_BOOT1_GPIO
#define CONFIG_APP_BOOT1_GPIO 0
#endif

/**
 * @brief Select application mode based on BOOT1 (GPIO0)
 */
app_mode_t app_mode_select(void) {
    /* Configure BOOT1 as input with pull-up */
    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << CONFIG_APP_BOOT1_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);

    /* Brief delay for GPIO to settle */
    vTaskDelay(pdMS_TO_TICKS(10));

    /* Read BOOT1 level */
    int boot1_level = gpio_get_level(CONFIG_APP_BOOT1_GPIO);

    if (boot1_level == 0) {
        /* BOOT1 held LOW → HOST mode */
        ESP_LOGI(TAG, "BOOT1 held → HOST mode");
        return APP_MODE_HOST;
    } else {
        /* BOOT1 released (HIGH) → DEVICE mode (default) */
        ESP_LOGI(TAG, "BOOT1 released → DEVICE mode");
        return APP_MODE_DEVICE;
    }
}

