/**
 * @file serial_config.c
 * @brief Serial Port Configuration Interface Implementation
 *
 * Implements AT-style command parser for runtime LED configuration.
 * Supports commands like: LED:ON, LED:OFF, LED:PATTERN=HEARTBEAT, LED:STATUS
 *
 * @author A.R. Ansari
 * @date 2025-11-04
 * @version 1.0.0
 */

#include "serial_config.h"
#include "led.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_vfs_usb_serial_jtag.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>

static const char *TAG = "serial_config";
static TaskHandle_t g_serial_task = NULL;

/**
 * @brief Convert pattern name string to enum
 */
static led_pattern_t pattern_from_string(const char *name) {
    if (strcasecmp(name, "OFF") == 0) return LED_PATTERN_OFF;
    if (strcasecmp(name, "HEARTBEAT") == 0) return LED_PATTERN_DEVICE_HEARTBEAT;
    if (strcasecmp(name, "IDLE") == 0) return LED_PATTERN_HOST_IDLE;
    if (strcasecmp(name, "COPY") == 0) return LED_PATTERN_HOST_COPY;
    if (strcasecmp(name, "OK") == 0) return LED_PATTERN_OK;
    if (strcasecmp(name, "ERROR") == 0) return LED_PATTERN_ERROR;
    return LED_PATTERN_OFF;
}

/**
 * @brief Convert pattern enum to string
 */
static const char *pattern_to_string(led_pattern_t pattern) {
    switch (pattern) {
        case LED_PATTERN_OFF: return "OFF";
        case LED_PATTERN_DEVICE_HEARTBEAT: return "HEARTBEAT";
        case LED_PATTERN_HOST_IDLE: return "IDLE";
        case LED_PATTERN_HOST_COPY: return "COPY";
        case LED_PATTERN_OK: return "OK";
        case LED_PATTERN_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

/**
 * @brief Process LED command
 */
esp_err_t serial_config_process_command(const char *cmd) {
    if (!cmd || strlen(cmd) == 0) {
        return ESP_FAIL;
    }

    // Trim whitespace
    while (*cmd && isspace(*cmd)) cmd++;
    
    // LED:ON - Turn LED on
    if (strcasecmp(cmd, "LED:ON") == 0) {
        led_set_pattern(LED_PATTERN_OK);
        printf("OK: LED turned ON\r\n");
        return ESP_OK;
    }
    
    // LED:OFF - Turn LED off
    if (strcasecmp(cmd, "LED:OFF") == 0) {
        led_set_pattern(LED_PATTERN_OFF);
        printf("OK: LED turned OFF\r\n");
        return ESP_OK;
    }
    
    // LED:PATTERN=<name> - Set pattern
    if (strncasecmp(cmd, "LED:PATTERN=", 12) == 0) {
        const char *pattern_name = cmd + 12;
        led_pattern_t pattern = pattern_from_string(pattern_name);
        led_set_pattern(pattern);
        printf("OK: LED pattern set to %s\r\n", pattern_to_string(pattern));
        return ESP_OK;
    }
    
    // LED:STATUS - Query current state
    if (strcasecmp(cmd, "LED:STATUS") == 0) {
        led_pattern_t current = led_get_pattern();
        printf("LED_PATTERN=%s\r\n", pattern_to_string(current));
        return ESP_OK;
    }
    
    // LED:HELP - Show available commands
    if (strcasecmp(cmd, "LED:HELP") == 0 || strcasecmp(cmd, "HELP") == 0) {
        printf("Available LED Commands:\r\n");
        printf("  LED:ON                    - Turn LED on (solid)\r\n");
        printf("  LED:OFF                   - Turn LED off\r\n");
        printf("  LED:PATTERN=<name>        - Set pattern (HEARTBEAT, IDLE, COPY, OK, ERROR)\r\n");
        printf("  LED:STATUS                - Query current LED state\r\n");
        printf("  LED:HELP                  - Show this help message\r\n");
        return ESP_OK;
    }
    
    printf("ERROR: Unknown command '%s'\r\n", cmd);
    return ESP_FAIL;
}

/**
 * @brief Get current LED status as string
 */
int serial_config_get_status(char *buffer, size_t bufsize) {
    if (!buffer || bufsize < 50) return -1;
    
    led_pattern_t pattern = led_get_pattern();
    return snprintf(buffer, bufsize, "LED_PATTERN=%s\r\n", pattern_to_string(pattern));
}

/**
 * @brief Serial command processing task
 */
static void serial_config_task(void *arg) {
    char cmd_buffer[128];
    int cmd_index = 0;
    int c;
    
    ESP_LOGI(TAG, "Serial config task started - type 'LED:HELP' for commands");
    printf("ESP32-S3 LED Configuration Interface\r\n");
    printf("Type 'LED:HELP' for available commands\r\n");
    printf("> ");
    fflush(stdout);
    
    while (1) {
        // Read character from stdin (USB CDC)
        c = getchar();
        
        if (c == EOF) {
            vTaskDelay(pdMS_TO_TICKS(10));
            continue;
        }
        
        // Handle backspace
        if (c == '\b' || c == 0x7F) {
            if (cmd_index > 0) {
                cmd_index--;
                printf("\b \b");
                fflush(stdout);
            }
            continue;
        }
        
        // Handle enter/newline
        if (c == '\r' || c == '\n') {
            printf("\r\n");
            
            if (cmd_index > 0) {
                cmd_buffer[cmd_index] = '\0';
                serial_config_process_command(cmd_buffer);
                cmd_index = 0;
            }
            
            printf("> ");
            fflush(stdout);
            continue;
        }
        
        // Handle printable characters
        if (isprint(c) && cmd_index < sizeof(cmd_buffer) - 1) {
            cmd_buffer[cmd_index++] = c;
            putchar(c);
            fflush(stdout);
        }
    }
}

/**
 * @brief Initialize serial configuration interface
 */
esp_err_t serial_config_init(void) {
    ESP_LOGI(TAG, "Initializing serial configuration interface");
    
    // Create serial command processing task
    BaseType_t ret = xTaskCreate(
        serial_config_task,
        "serial_config",
        2048,  // Stack size
        NULL,
        1,     // Priority (low)
        &g_serial_task
    );
    
    if (ret != pdPASS) {
        ESP_LOGE(TAG, "Failed to create serial config task");
        return ESP_FAIL;
    }
    
    ESP_LOGI(TAG, "Serial configuration interface initialized");
    return ESP_OK;
}

/**
 * @brief Deinitialize serial configuration interface
 */
esp_err_t serial_config_deinit(void) {
    if (g_serial_task) {
        vTaskDelete(g_serial_task);
        g_serial_task = NULL;
    }
    return ESP_OK;
}

