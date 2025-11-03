#include "led.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "LED";

typedef struct {
    uint32_t on_ms;
    uint32_t off_ms;
} led_timing_t;

static const led_timing_t led_timings[] = {
    [LED_PATTERN_OFF] = {0, 0},
    [LED_PATTERN_DEVICE_HEARTBEAT] = {500, 500},
    [LED_PATTERN_HOST_IDLE] = {200, 200},
    [LED_PATTERN_HOST_COPY] = {100, 50},
    [LED_PATTERN_OK] = {0, 0},  /* Solid on */
    [LED_PATTERN_ERROR] = {100, 100}
};

static struct {
    uint32_t gpio_num;
    led_pattern_t current_pattern;
    TaskHandle_t task_handle;
    volatile int stop_task;
} led_state = {0};

static void led_task(void *arg) {
    while (!led_state.stop_task) {
        led_pattern_t pattern = led_state.current_pattern;
        const led_timing_t *timing = &led_timings[pattern];

        if (pattern == LED_PATTERN_OFF) {
            gpio_set_level(led_state.gpio_num, 0);
            vTaskDelay(pdMS_TO_TICKS(100));
        } else if (pattern == LED_PATTERN_OK) {
            gpio_set_level(led_state.gpio_num, 1);
            vTaskDelay(pdMS_TO_TICKS(100));
        } else {
            /* Blinking pattern */
            gpio_set_level(led_state.gpio_num, 1);
            vTaskDelay(pdMS_TO_TICKS(timing->on_ms));
            gpio_set_level(led_state.gpio_num, 0);
            vTaskDelay(pdMS_TO_TICKS(timing->off_ms));
        }
    }

    gpio_set_level(led_state.gpio_num, 0);
    vTaskDelete(NULL);
}

esp_err_t led_init(uint32_t gpio_num) {
    led_state.gpio_num = gpio_num;
    led_state.current_pattern = LED_PATTERN_OFF;
    led_state.stop_task = 0;

    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << gpio_num,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    esp_err_t ret = gpio_config(&io_conf);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "GPIO config failed: %s", esp_err_to_name(ret));
        return ret;
    }

    gpio_set_level(gpio_num, 0);

    ret = xTaskCreate(led_task, "led_task", 2048, NULL, 5, &led_state.task_handle);
    if (ret != pdPASS) {
        ESP_LOGE(TAG, "Failed to create LED task");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "LED initialized on GPIO %lu", gpio_num);
    return ESP_OK;
}

void led_set_pattern(led_pattern_t pattern) {
    if (pattern < LED_PATTERN_ERROR + 1) {
        led_state.current_pattern = pattern;
        ESP_LOGI(TAG, "LED pattern set to %d", pattern);
    }
}

led_pattern_t led_get_pattern(void) {
    return led_state.current_pattern;
}

void led_deinit(void) {
    led_state.stop_task = 1;
    if (led_state.task_handle) {
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    gpio_set_level(led_state.gpio_num, 0);
    ESP_LOGI(TAG, "LED deinitialized");
}

