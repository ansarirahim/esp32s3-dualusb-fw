/* WS2812B LED Strip Example for ESP32-S3 DevKitC-1
 * This example uses the RMT peripheral to drive WS2812B LEDs
 */

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/rmt_tx.h"
#include "led_strip_encoder.h"

static const char *TAG = "WS2812B";

// GPIO pin connected to WS2812B data line
#define LED_STRIP_GPIO  GPIO_NUM_48  // Change to your GPIO pin

// Number of LEDs in your strip
#define LED_STRIP_LED_COUNT 8

// RMT resolution (10MHz = 0.1us per tick)
#define LED_STRIP_RMT_RES_HZ  (10 * 1000 * 1000)

// LED strip handle
static rmt_channel_handle_t led_chan = NULL;
static rmt_encoder_handle_t led_encoder = NULL;

/**
 * @brief Simple helper function, converting HSV color space to RGB color space
 */
static void led_strip_hsv2rgb(uint32_t h, uint32_t s, uint32_t v, uint32_t *r, uint32_t *g, uint32_t *b)
{
    h %= 360; // h -> [0,360]
    uint32_t rgb_max = v * 2.55f;
    uint32_t rgb_min = rgb_max * (100 - s) / 100.0f;

    uint32_t i = h / 60;
    uint32_t diff = h % 60;

    // RGB adjustment amount by hue
    uint32_t rgb_adj = (rgb_max - rgb_min) * diff / 60;

    switch (i) {
    case 0:
        *r = rgb_max;
        *g = rgb_min + rgb_adj;
        *b = rgb_min;
        break;
    case 1:
        *r = rgb_max - rgb_adj;
        *g = rgb_max;
        *b = rgb_min;
        break;
    case 2:
        *r = rgb_min;
        *g = rgb_max;
        *b = rgb_min + rgb_adj;
        break;
    case 3:
        *r = rgb_min;
        *g = rgb_max - rgb_adj;
        *b = rgb_max;
        break;
    case 4:
        *r = rgb_min + rgb_adj;
        *g = rgb_min;
        *b = rgb_max;
        break;
    default:
        *r = rgb_max;
        *g = rgb_min;
        *b = rgb_max - rgb_adj;
        break;
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Initializing WS2812B LED strip on GPIO %d", LED_STRIP_GPIO);

    // Configure RMT TX channel
    rmt_tx_channel_config_t tx_chan_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .gpio_num = LED_STRIP_GPIO,
        .mem_block_symbols = 64,
        .resolution_hz = LED_STRIP_RMT_RES_HZ,
        .trans_queue_depth = 4,
    };
    ESP_ERROR_CHECK(rmt_new_tx_channel(&tx_chan_config, &led_chan));

    // Install LED strip encoder
    led_strip_encoder_config_t encoder_config = {
        .resolution = LED_STRIP_RMT_RES_HZ,
    };
    ESP_ERROR_CHECK(rmt_new_led_strip_encoder(&encoder_config, &led_encoder));

    // Enable RMT TX channel
    ESP_ERROR_CHECK(rmt_enable(led_chan));

    // Allocate buffer for LED data (GRB format)
    uint8_t *led_data = malloc(LED_STRIP_LED_COUNT * 3);

    // Prepare transmission config
    rmt_transmit_config_t tx_config = {
        .loop_count = 0, // no loop
    };

    uint32_t hue = 0;
    uint32_t brightness = 30; // 0-100%

    ESP_LOGI(TAG, "Starting rainbow effect with %d LEDs", LED_STRIP_LED_COUNT);

    while (1) {
        // Generate rainbow effect
        for (int i = 0; i < LED_STRIP_LED_COUNT; i++) {
            uint32_t r, g, b;
            // Calculate hue for this LED (offset by position)
            uint32_t pixel_hue = (hue + (i * 360 / LED_STRIP_LED_COUNT)) % 360;
            led_strip_hsv2rgb(pixel_hue, 100, brightness, &r, &g, &b);
            
            // WS2812B uses GRB format
            led_data[i * 3 + 0] = g;
            led_data[i * 3 + 1] = r;
            led_data[i * 3 + 2] = b;
        }

        // Transmit LED data
        ESP_ERROR_CHECK(rmt_transmit(led_chan, led_encoder, led_data, 
                                     LED_STRIP_LED_COUNT * 3, &tx_config));
        
        // Wait for transmission complete
        ESP_ERROR_CHECK(rmt_tx_wait_all_done(led_chan, portMAX_DELAY));

        // Update hue for next iteration
        hue = (hue + 1) % 360;

        // Delay for smooth animation
        vTaskDelay(pdMS_TO_TICKS(20));
    }

    // Cleanup (never reached in this example)
    free(led_data);
}
