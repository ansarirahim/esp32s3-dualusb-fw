/**
 * @file led_autoprobe.c
 * @brief WS2812 RGB LED GPIO Auto-Detection Implementation
 *
 * Implements automatic GPIO pin detection for WS2812 RGB LEDs with NVS persistence.
 * Supports multiple hardware variants without source code changes.
 *
 * @author A.R. Ansari
 * @date 2025-11-05
 * @version 1.0.0
 */

#include "led_autoprobe.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "led_strip.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static const char *TAG = "led_autoprobe";

/* NVS configuration */
#define NVS_NAMESPACE "led"
#define NVS_KEY_GPIO "rgb_gpio"

/* Global state */
static nvs_handle_t g_nvs_handle = 0;
static int g_detected_gpio = -1;
static bool g_initialized = false;

/**
 * @brief Parse comma-separated GPIO pin list
 *
 * Parses a string like "38,48" into an integer array.
 *
 * @param str Input string (comma-separated pins)
 * @param out Output array for pin numbers
 * @param max_pins Maximum number of pins to parse
 * @return Number of pins parsed
 */
static int parse_pin_list(const char *str, int *out, int max_pins) {
    if (!str || !out || max_pins <= 0) {
        return 0;
    }

    char buf[64];
    strncpy(buf, str, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    int count = 0;
    char *token = strtok(buf, ",");
    while (token != NULL && count < max_pins) {
        int pin = atoi(token);
        if (pin >= 0 && pin <= 48) {
            out[count++] = pin;
        }
        token = strtok(NULL, ",");
    }

    return count;
}

/**
 * @brief Test WS2812 LED on a specific GPIO pin
 *
 * Attempts to initialize WS2812 driver on the given pin and send a test pattern.
 * If successful, the LED will light up briefly.
 *
 * @param gpio_pin GPIO pin to test
 * @return ESP_OK if LED responds, ESP_FAIL otherwise
 */
static esp_err_t test_ws2812_on_pin(int gpio_pin) {
    ESP_LOGI(TAG, "Testing WS2812 on GPIO %d...", gpio_pin);

    /* Configure LED strip */
    led_strip_config_t strip_config = {
        .strip_gpio_num = gpio_pin,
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

    led_strip_handle_t strip = NULL;
    esp_err_t err = led_strip_new_rmt_device(&strip_config, &rmt_config, &strip);
    if (err != ESP_OK) {
        ESP_LOGD(TAG, "Failed to initialize WS2812 on GPIO %d: %s", gpio_pin, esp_err_to_name(err));
        return ESP_FAIL;
    }

    /* Send test pattern: dim white (10, 10, 10) */
    err = led_strip_set_pixel(strip, 0, 10, 10, 10);
    if (err != ESP_OK) {
        ESP_LOGD(TAG, "Failed to set pixel on GPIO %d: %s", gpio_pin, esp_err_to_name(err));
        led_strip_del(strip);
        return ESP_FAIL;
    }

    err = led_strip_refresh(strip);
    if (err != ESP_OK) {
        ESP_LOGD(TAG, "Failed to refresh LED on GPIO %d: %s", gpio_pin, esp_err_to_name(err));
        led_strip_del(strip);
        return ESP_FAIL;
    }

    /* Wait for test pattern to be visible */
    vTaskDelay(pdMS_TO_TICKS(CONFIG_RGB_WS2812_AUTOPROBE_TIMEOUT_MS));

    /* Turn off LED */
    led_strip_set_pixel(strip, 0, 0, 0, 0);
    led_strip_refresh(strip);

    /* Clean up */
    led_strip_del(strip);

    ESP_LOGI(TAG, "✓ WS2812 detected on GPIO %d", gpio_pin);
    return ESP_OK;
}

/**
 * @brief Initialize LED auto-probe system
 */
esp_err_t led_autoprobe_init(void) {
    if (g_initialized) {
        return ESP_OK;
    }

    ESP_LOGI(TAG, "Initializing LED auto-probe system");

    /* Initialize NVS if not already done */
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_LOGW(TAG, "NVS partition needs to be erased, erasing...");
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize NVS: %s", esp_err_to_name(err));
        return ESP_FAIL;
    }

    /* Open NVS namespace */
    err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &g_nvs_handle);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to open NVS namespace: %s", esp_err_to_name(err));
        return ESP_FAIL;
    }

    g_initialized = true;
    ESP_LOGI(TAG, "LED auto-probe system initialized");
    return ESP_OK;
}

/**
 * @brief Resolve WS2812 GPIO pin with auto-detection and NVS persistence
 */
int led_autoprobe_resolve_gpio(void) {
    if (!g_initialized) {
        ESP_LOGE(TAG, "Auto-probe not initialized. Call led_autoprobe_init() first.");
        return -1;
    }

    /* If already resolved, return cached value */
    if (g_detected_gpio >= 0) {
        ESP_LOGI(TAG, "Using cached GPIO: %d", g_detected_gpio);
        return g_detected_gpio;
    }

    /* Check if force re-probe is enabled */
    bool force_reprobe = false;
#ifdef CONFIG_RGB_WS2812_FORCE_REPROBE
    force_reprobe = CONFIG_RGB_WS2812_FORCE_REPROBE;
#endif

    /* Try to read saved GPIO from NVS (unless force re-probe is enabled) */
    if (!force_reprobe) {
        int32_t saved_gpio = -1;
        esp_err_t err = nvs_get_i32(g_nvs_handle, NVS_KEY_GPIO, &saved_gpio);
        if (err == ESP_OK && saved_gpio >= 0 && saved_gpio <= 48) {
            ESP_LOGI(TAG, "Using saved RGB GPIO from NVS: %d", saved_gpio);
            g_detected_gpio = (int)saved_gpio;
            return g_detected_gpio;
        }
    }

    /* Auto-probe if enabled */
#ifdef CONFIG_RGB_WS2812_AUTOPROBE
    if (CONFIG_RGB_WS2812_AUTOPROBE) {
        ESP_LOGI(TAG, "Starting auto-probe for WS2812 GPIO pin...");

        /* Parse candidate pins */
        int candidates[8];
        int num_candidates = parse_pin_list(CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES, candidates, 8);

        if (num_candidates == 0) {
            ESP_LOGW(TAG, "No candidate pins configured for auto-probe");
        } else {
            ESP_LOGI(TAG, "Testing %d candidate pins", num_candidates);

            /* Test each candidate pin */
            for (int i = 0; i < num_candidates; i++) {
                if (test_ws2812_on_pin(candidates[i]) == ESP_OK) {
                    /* Found working pin - save to NVS */
                    ESP_LOGI(TAG, "Saving detected GPIO %d to NVS", candidates[i]);
                    esp_err_t err = nvs_set_i32(g_nvs_handle, NVS_KEY_GPIO, candidates[i]);
                    if (err == ESP_OK) {
                        nvs_commit(g_nvs_handle);
                    } else {
                        ESP_LOGW(TAG, "Failed to save GPIO to NVS: %s", esp_err_to_name(err));
                    }
                    g_detected_gpio = candidates[i];
                    return g_detected_gpio;
                }
            }

            ESP_LOGW(TAG, "Auto-probe failed on all %d candidate pins", num_candidates);
        }
    }
#endif

    /* Fallback to default GPIO */
    int default_gpio = CONFIG_RGB_WS2812_GPIO_DEFAULT;
    ESP_LOGI(TAG, "Using default RGB GPIO: %d", default_gpio);
    g_detected_gpio = default_gpio;
    return g_detected_gpio;
}

/**
 * @brief Get the currently detected/saved GPIO pin
 */
int led_autoprobe_get_gpio(void) {
    return g_detected_gpio;
}

/**
 * @brief Force re-probe of all candidate pins
 */
esp_err_t led_autoprobe_force_reprobe(void) {
    if (!g_initialized) {
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Forcing re-probe on next resolution");
    g_detected_gpio = -1;

    /* Clear saved value from NVS */
    esp_err_t err = nvs_erase_key(g_nvs_handle, NVS_KEY_GPIO);
    if (err == ESP_OK) {
        nvs_commit(g_nvs_handle);
    }

    return err;
}

/**
 * @brief Clear saved GPIO value from NVS
 */
esp_err_t led_autoprobe_clear_saved_gpio(void) {
    if (!g_initialized) {
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Clearing saved GPIO from NVS");
    esp_err_t err = nvs_erase_key(g_nvs_handle, NVS_KEY_GPIO);
    if (err == ESP_OK) {
        nvs_commit(g_nvs_handle);
        g_detected_gpio = -1;
    }

    return err;
}

/**
 * @brief Get diagnostic information about auto-probe
 */
int led_autoprobe_get_diagnostics(char *buf, size_t buf_size) {
    if (!buf || buf_size == 0) {
        return 0;
    }

    int len = 0;
    len += snprintf(buf + len, buf_size - len, "LED Auto-Probe Diagnostics:\n");
    len += snprintf(buf + len, buf_size - len, "  Initialized: %s\n", g_initialized ? "yes" : "no");
    len += snprintf(buf + len, buf_size - len, "  Detected GPIO: %d\n", g_detected_gpio);
    len += snprintf(buf + len, buf_size - len, "  Default GPIO: %d\n", CONFIG_RGB_WS2812_GPIO_DEFAULT);
    len += snprintf(buf + len, buf_size - len, "  Auto-probe: %s\n",
#ifdef CONFIG_RGB_WS2812_AUTOPROBE
                    CONFIG_RGB_WS2812_AUTOPROBE ? "enabled" : "disabled"
#else
                    "disabled"
#endif
    );
    len += snprintf(buf + len, buf_size - len, "  Candidates: %s\n",
#ifdef CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES
                    CONFIG_RGB_WS2812_AUTOPROBE_CANDIDATES
#else
                    "none"
#endif
    );

    return len;
}

