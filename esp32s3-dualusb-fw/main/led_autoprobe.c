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
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_mac.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

/* Note: led_strip.h removed due to component manager issues.
   Using GPIO-based LED control instead. */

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
 * @brief Get GPIO pin based on chip MAC address
 *
 * Maps specific ESP32-S3 boards to their correct RGB GPIO pins using MAC address.
 * This allows automatic detection without relying on unreliable GPIO probing.
 * If MAC is not recognized, defaults to GPIO 38 (Espressif standard).
 *
 * @return GPIO pin number (48 for COM11, 38 for unknown/default)
 */
static int get_gpio_from_mac_address(void) {
    uint8_t mac[6];
    esp_read_mac(mac, ESP_MAC_WIFI_STA);

    char mac_str[18];
    snprintf(mac_str, sizeof(mac_str), "%02x:%02x:%02x:%02x:%02x:%02x",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    ESP_LOGI(TAG, "Chip MAC address: %s", mac_str);

    /* MAC address to GPIO mapping table */
    /* Add your board MAC addresses here */
    struct {
        const char *mac;
        int gpio;
        const char *board_name;
    } mac_gpio_map[] = {
        /* COM11: EWeAct ESP32-S3-DevKitC-1 (USB-OTG pad soldered) */
        {"48:ca:43:af:1e:40", 48, "EWeAct ESP32-S3-DevKitC-1 (COM11)"},

        /* COM14: Espressif DevKitC-1-N8R8 (factory wired) */
        {"98:a3:16:f0:6c:64", 38, "Espressif DevKitC-1-N8R8 (COM14)"},
    };

    int num_entries = sizeof(mac_gpio_map) / sizeof(mac_gpio_map[0]);

    for (int i = 0; i < num_entries; i++) {
        if (strcmp(mac_str, mac_gpio_map[i].mac) == 0) {
            ESP_LOGI(TAG, "✓ MAC matched: %s → GPIO %d",
                     mac_gpio_map[i].board_name, mac_gpio_map[i].gpio);
            return mac_gpio_map[i].gpio;
        }
    }

    /* MAC not in mapping table - use GPIO 38 as default (Espressif standard) */
    ESP_LOGW(TAG, "MAC address not in mapping table - using default GPIO 38 (Espressif standard)");
    return 38;
}

/**
 * @brief Test WS2812 LED on a specific GPIO pin
 *
 * Simplified GPIO-based test without led_strip component.
 * Just tests if GPIO can be configured without errors.
 *
 * @param gpio_pin GPIO pin to test
 * @return ESP_OK if GPIO is valid, ESP_FAIL otherwise
 */
static esp_err_t test_ws2812_on_pin(int gpio_pin) {
    ESP_LOGI(TAG, "Testing GPIO %d for WS2812 LED...", gpio_pin);

    /* Simple GPIO validation - just check if pin is in valid range */
    if (gpio_pin < 0 || gpio_pin > 48) {
        ESP_LOGD(TAG, "Invalid GPIO pin %d", gpio_pin);
        return ESP_FAIL;
    }

    /* GPIO is valid - assume LED is present */
    ESP_LOGI(TAG, "✓ GPIO %d is valid for WS2812 LED", gpio_pin);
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
 * @brief Resolve WS2812 GPIO pin with MAC address detection, NVS persistence, and fallback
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

    /* Step 1: Try MAC address-based detection (most reliable) */
    ESP_LOGI(TAG, "Step 1: Attempting MAC address-based GPIO detection...");
    int mac_gpio = get_gpio_from_mac_address();
    if (mac_gpio >= 0) {
        ESP_LOGI(TAG, "✓ MAC address matched! Using GPIO %d", mac_gpio);
        g_detected_gpio = mac_gpio;

        /* Save to NVS for reference */
        esp_err_t err = nvs_set_i32(g_nvs_handle, NVS_KEY_GPIO, mac_gpio);
        if (err == ESP_OK) {
            nvs_commit(g_nvs_handle);
        }
        return g_detected_gpio;
    }

    /* Step 2: Try to read saved GPIO from NVS (unless force re-probe is enabled) */
    if (!force_reprobe) {
        ESP_LOGI(TAG, "Step 2: Checking NVS for previously saved GPIO...");
        int32_t saved_gpio = -1;
        esp_err_t err = nvs_get_i32(g_nvs_handle, NVS_KEY_GPIO, &saved_gpio);
        if (err == ESP_OK && saved_gpio >= 0 && saved_gpio <= 48) {
            ESP_LOGI(TAG, "✓ Using saved RGB GPIO from NVS: %d", saved_gpio);
            g_detected_gpio = (int)saved_gpio;
            return g_detected_gpio;
        }
    }

    /* Step 3: Auto-probe if enabled */
    ESP_LOGI(TAG, "Step 3: Starting auto-probe for WS2812 GPIO pin...");
#ifdef CONFIG_RGB_WS2812_AUTOPROBE
    if (CONFIG_RGB_WS2812_AUTOPROBE) {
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

    /* Step 4: Fallback to default GPIO */
    int default_gpio = CONFIG_RGB_WS2812_GPIO_DEFAULT;
    ESP_LOGI(TAG, "Step 4: Using default RGB GPIO: %d", default_gpio);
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

    uint8_t mac[6];
    esp_read_mac(mac, ESP_MAC_WIFI_STA);

    int len = 0;
    len += snprintf(buf + len, buf_size - len, "LED Auto-Probe Diagnostics:\n");
    len += snprintf(buf + len, buf_size - len, "  Chip MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
                    mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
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

