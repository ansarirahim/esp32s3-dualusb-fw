/*
 * @file led_control.c
 * @brief WS2812B RGB LED control implementation for ESP32-S3 Dual USB Firmware
 *
 * Uses RMT peripheral for proper WS2812B protocol timing (GRB format)
 * Based on Michael's working reference implementation
 *
 * Author: A.R. Ansari <ansarirahim1@gmail.com>
 * Date: 2025-11-06
 */

#include "led_control.h"
#include "led_autoprobe.h"
#include "board_pins.h"
#include "driver/rmt_tx.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "led";

/* RMT resolution (10MHz = 0.1us per tick) */
#define LED_STRIP_RMT_RES_HZ  (10 * 1000 * 1000)

/* Number of LEDs (usually 1 for RGB LED) */
#define LED_STRIP_LED_COUNT 1

/* Global state */
static led_state_t g_led_state = LED_STATE_IDLE;
static rmt_channel_handle_t g_led_chan = NULL;
static rmt_encoder_handle_t g_led_encoder = NULL;
static uint8_t *g_led_data = NULL;
static TaskHandle_t g_led_task_handle = NULL;

/**
 * @brief RMT LED strip encoder (from Michael's reference)
 */
typedef struct {
    rmt_encoder_t base;
    rmt_encoder_t *bytes_encoder;
    rmt_encoder_t *copy_encoder;
    int state;
    rmt_symbol_word_t reset_code;
} rmt_led_strip_encoder_t;

RMT_ENCODER_FUNC_ATTR
static size_t rmt_encode_led_strip(rmt_encoder_t *encoder, rmt_channel_handle_t channel,
                                   const void *primary_data, size_t data_size,
                                   rmt_encode_state_t *ret_state)
{
    rmt_led_strip_encoder_t *led_encoder = __containerof(encoder, rmt_led_strip_encoder_t, base);
    rmt_encoder_handle_t bytes_encoder = led_encoder->bytes_encoder;
    rmt_encoder_handle_t copy_encoder = led_encoder->copy_encoder;
    rmt_encode_state_t session_state = RMT_ENCODING_RESET;
    rmt_encode_state_t state = RMT_ENCODING_RESET;
    size_t encoded_symbols = 0;

    switch (led_encoder->state) {
    case 0: // send RGB data
        encoded_symbols += bytes_encoder->encode(bytes_encoder, channel, primary_data, data_size, &session_state);
        if (session_state & RMT_ENCODING_COMPLETE) {
            led_encoder->state = 1;
        }
        if (session_state & RMT_ENCODING_MEM_FULL) {
            state |= RMT_ENCODING_MEM_FULL;
            goto out;
        }
    // fall-through
    case 1: // send reset code
        encoded_symbols += copy_encoder->encode(copy_encoder, channel, &led_encoder->reset_code,
                                                sizeof(led_encoder->reset_code), &session_state);
        if (session_state & RMT_ENCODING_COMPLETE) {
            led_encoder->state = RMT_ENCODING_RESET;
            state |= RMT_ENCODING_COMPLETE;
        }
        if (session_state & RMT_ENCODING_MEM_FULL) {
            state |= RMT_ENCODING_MEM_FULL;
            goto out;
        }
    }
out:
    *ret_state = state;
    return encoded_symbols;
}

static esp_err_t rmt_del_led_strip_encoder(rmt_encoder_t *encoder)
{
    rmt_led_strip_encoder_t *led_encoder = __containerof(encoder, rmt_led_strip_encoder_t, base);
    rmt_del_encoder(led_encoder->bytes_encoder);
    rmt_del_encoder(led_encoder->copy_encoder);
    free(led_encoder);
    return ESP_OK;
}

RMT_ENCODER_FUNC_ATTR
static esp_err_t rmt_led_strip_encoder_reset(rmt_encoder_t *encoder)
{
    rmt_led_strip_encoder_t *led_encoder = __containerof(encoder, rmt_led_strip_encoder_t, base);
    rmt_encoder_reset(led_encoder->bytes_encoder);
    rmt_encoder_reset(led_encoder->copy_encoder);
    led_encoder->state = RMT_ENCODING_RESET;
    return ESP_OK;
}

static esp_err_t rmt_new_led_strip_encoder(rmt_encoder_handle_t *ret_encoder)
{
    esp_err_t ret = ESP_OK;
    rmt_led_strip_encoder_t *led_encoder = NULL;

    led_encoder = rmt_alloc_encoder_mem(sizeof(rmt_led_strip_encoder_t));
    if (!led_encoder) {
        ESP_LOGE(TAG, "no mem for led strip encoder");
        return ESP_ERR_NO_MEM;
    }

    led_encoder->base.encode = rmt_encode_led_strip;
    led_encoder->base.del = rmt_del_led_strip_encoder;
    led_encoder->base.reset = rmt_led_strip_encoder_reset;

    // WS2812B timing configuration
    rmt_bytes_encoder_config_t bytes_encoder_config = {
        .bit0 = {
            .level0 = 1,
            .duration0 = 0.3 * LED_STRIP_RMT_RES_HZ / 1000000, // T0H=0.3us
            .level1 = 0,
            .duration1 = 0.9 * LED_STRIP_RMT_RES_HZ / 1000000, // T0L=0.9us
        },
        .bit1 = {
            .level0 = 1,
            .duration0 = 0.9 * LED_STRIP_RMT_RES_HZ / 1000000, // T1H=0.9us
            .level1 = 0,
            .duration1 = 0.3 * LED_STRIP_RMT_RES_HZ / 1000000, // T1L=0.3us
        },
        .flags.msb_first = 1 // WS2812 transfer bit order: G7...G0R7...R0B7...B0
    };
    ret = rmt_new_bytes_encoder(&bytes_encoder_config, &led_encoder->bytes_encoder);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "create bytes encoder failed");
        free(led_encoder);
        return ret;
    }

    rmt_copy_encoder_config_t copy_encoder_config = {};
    ret = rmt_new_copy_encoder(&copy_encoder_config, &led_encoder->copy_encoder);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "create copy encoder failed");
        rmt_del_encoder(led_encoder->bytes_encoder);
        free(led_encoder);
        return ret;
    }

    uint32_t reset_ticks = LED_STRIP_RMT_RES_HZ / 1000000 * 50 / 2; // reset code duration defaults to 50us
    led_encoder->reset_code = (rmt_symbol_word_t) {
        .level0 = 0,
        .duration0 = reset_ticks,
        .level1 = 0,
        .duration1 = reset_ticks,
    };
    *ret_encoder = &led_encoder->base;
    return ESP_OK;
}

/**
 * @brief Set RGB color (GRB format for WS2812B)
 */
static void set_led_color(uint8_t r, uint8_t g, uint8_t b)
{
    if (!g_led_data) return;

    // WS2812B uses GRB format
    g_led_data[0] = g;
    g_led_data[1] = r;
    g_led_data[2] = b;
}

/**
 * @brief LED animation task
 */
static void led_animation_task(void *arg) {
    rmt_transmit_config_t tx_config = {
        .loop_count = 0, // no loop
    };

    while (1) {
        switch (g_led_state) {
            case LED_STATE_IDLE:
                /* Slow blink: Green 500ms ON / 1500ms OFF */
                set_led_color(0, 255, 0);  // Green
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(500));

                set_led_color(0, 0, 0);  // Off
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(1500));
                break;

            case LED_STATE_BUSY:
                /* Fast blink: Blue 200ms ON / 200ms OFF */
                set_led_color(0, 0, 255);  // Blue
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(200));

                set_led_color(0, 0, 0);  // Off
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(200));
                break;

            case LED_STATE_ERROR:
                /* Error: Red solid 3s, then off */
                set_led_color(255, 0, 0);  // Red
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(3000));

                set_led_color(0, 0, 0);  // Off
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(1500));
                break;

            case LED_STATE_USB_PREPARE:
                /* USB prepare: Cyan blink 300ms ON / 300ms OFF */
                set_led_color(0, 255, 255);  // Cyan (GRB: G=255, R=0, B=255)
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(300));

                set_led_color(0, 0, 0);  // Off
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(300));
                break;

            case LED_STATE_USB_COPY:
                /* USB copy: Yellow blink 400ms ON / 400ms OFF */
                set_led_color(255, 255, 0);  // Yellow (GRB: G=255, R=255, B=0)
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(400));

                set_led_color(0, 0, 0);  // Off
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(400));
                break;

            case LED_STATE_USB_EJECT:
                /* USB eject: Magenta blink 250ms ON / 250ms OFF */
                set_led_color(255, 0, 255);  // Magenta (GRB: G=0, R=255, B=255)
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(250));

                set_led_color(0, 0, 0);  // Off
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(250));
                break;

            case LED_STATE_USB_SUCCESS:
                /* USB success: Green solid 2s */
                set_led_color(0, 255, 0);  // Green
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(2000));
                break;

            case LED_STATE_USB_MOUNT_ERROR:
                /* USB mount error: Red fast blink 150ms ON / 150ms OFF */
                set_led_color(255, 0, 0);  // Red
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(150));

                set_led_color(0, 0, 0);  // Off
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(150));
                break;

            case LED_STATE_USB_FORMAT_ERROR:
                /* USB format error: Red+Blue alternate 200ms each */
                set_led_color(255, 0, 0);  // Red
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(200));

                set_led_color(0, 0, 255);  // Blue
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(200));
                break;

            case LED_STATE_USB_COPY_ERROR:
                /* USB copy error: Red+Yellow alternate 200ms each */
                set_led_color(255, 0, 0);  // Red
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(200));

                set_led_color(255, 255, 0);  // Yellow
                rmt_transmit(g_led_chan, g_led_encoder, g_led_data, LED_STRIP_LED_COUNT * 3, &tx_config);
                rmt_tx_wait_all_done(g_led_chan, portMAX_DELAY);
                vTaskDelay(pdMS_TO_TICKS(200));
                break;

            default:
                vTaskDelay(pdMS_TO_TICKS(100));
                break;
        }
    }
}

void led_init_with_gpio(int gpio_pin) {
    /* Use auto-detected GPIO if not specified */
    if (gpio_pin < 0) {
        gpio_pin = led_autoprobe_get_gpio();
        if (gpio_pin < 0) {
            gpio_pin = PIN_LED_R;  /* Fallback to default */
        }
    }

    ESP_LOGI(TAG, "Initializing WS2812B LED on GPIO %d", gpio_pin);

    /* Configure RMT TX channel */
    rmt_tx_channel_config_t tx_chan_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .gpio_num = gpio_pin,
        .mem_block_symbols = 64,
        .resolution_hz = LED_STRIP_RMT_RES_HZ,
        .trans_queue_depth = 4,
    };
    if (rmt_new_tx_channel(&tx_chan_config, &g_led_chan) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to create RMT TX channel");
        return;
    }

    /* Install LED strip encoder */
    if (rmt_new_led_strip_encoder(&g_led_encoder) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to create LED strip encoder");
        return;
    }

    /* Enable RMT TX channel */
    if (rmt_enable(g_led_chan) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to enable RMT TX channel");
        return;
    }

    /* Allocate buffer for LED data (GRB format) */
    g_led_data = malloc(LED_STRIP_LED_COUNT * 3);
    if (!g_led_data) {
        ESP_LOGE(TAG, "Failed to allocate LED data buffer");
        return;
    }

    /* Create LED animation task */
    xTaskCreate(led_animation_task, "led_anim", 2048, NULL, 5, &g_led_task_handle);
    ESP_LOGI(TAG, "LED initialized");
}

void led_init(void) {
    led_init_with_gpio(-1);  /* Use auto-detected GPIO */
}

void led_set_state(led_state_t state) {
    g_led_state = state;
    ESP_LOGI(TAG, "LED state changed to %d", state);
}

led_state_t led_get_state(void) {
    return g_led_state;
}
