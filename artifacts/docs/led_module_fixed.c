/* From main/led_control.c - FIXED LED Implementation (WS2812 on GPIO38) */

#include "led_control.h"
#include "board_pins.h"
#include "led_strip.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "led";
static led_strip_handle_t s_strip = NULL;

/* Global state */
static led_state_t g_led_state = LED_STATE_IDLE;
static TaskHandle_t g_led_task_handle = NULL;

/**
 * @brief Set LED color (RGB)
 */
static void led_set_color(uint8_t r, uint8_t g, uint8_t b) {
    if (!s_strip) return;
    led_strip_set_pixel(s_strip, 0, r, g, b);
    led_strip_refresh(s_strip);
}

/**
 * @brief LED state task
 */
static void led_state_task(void *arg) {
    while (1) {
        switch (g_led_state) {
            case LED_STATE_IDLE:
                /* Green: idle */
                led_set_color(0, 255, 0);
                vTaskDelay(pdMS_TO_TICKS(500));
                led_set_color(0, 0, 0);
                vTaskDelay(pdMS_TO_TICKS(1500));
                break;

            case LED_STATE_BUSY:
                /* Blue: busy */
                led_set_color(0, 0, 255);
                vTaskDelay(pdMS_TO_TICKS(200));
                led_set_color(0, 0, 0);
                vTaskDelay(pdMS_TO_TICKS(200));
                break;

            case LED_STATE_ERROR:
                /* Red: error */
                led_set_color(255, 0, 0);
                vTaskDelay(pdMS_TO_TICKS(3000));
                led_set_color(0, 0, 0);
                vTaskDelay(pdMS_TO_TICKS(1500));
                break;

            default:
                vTaskDelay(pdMS_TO_TICKS(100));
                break;
        }
    }
}

void led_init(void) {
    ESP_LOGI(TAG, "Initializing WS2812 on GPIO %d", PIN_LED_WS2812);

    /* Configure LED strip */
    led_strip_config_t strip_config = {
        .strip_gpio_num = PIN_LED_WS2812,
        .max_leds = 1,
        .led_pixel_format = LED_PIXEL_FORMAT_GRB,
        .led_model = LED_MODEL_WS2812,
        .flags.invert_out = false,
    };

    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10000000,
        .mem_block_symbols = 64,
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &s_strip));

    /* Initialize LED to off */
    led_set_color(0, 0, 0);

    /* Create LED state task */
    xTaskCreate(led_state_task, "led_state", 2048, NULL, 5, &g_led_task_handle);
    ESP_LOGI(TAG, "LED initialized");
}

void led_set_state(led_state_t state) {
    g_led_state = state;
    ESP_LOGI(TAG, "LED state changed to %d", state);
}

led_state_t led_get_state(void) {
    return g_led_state;
}

/* CHANGES:
 * 1. Switched from GPIO6 to WS2812 on GPIO38
 * 2. Uses led_strip component (RMT-based)
 * 3. Color mapping: Idle=Green, Busy=Blue, Error=Red
 * 4. Preserved API: led_init(), led_set_state(), led_get_state()
 */

