/*
 * @file led_control.h
 * @brief LED control interface for ESP32-S3 Dual USB Firmware
 *
 * Author: A.R. Ansari <ansarirahim1@gmail.com>
 * Date: 2025-10-20
 */

#pragma once

typedef enum {
    LED_STATE_IDLE,              /* Device idle: Green slow blink (500ms ON / 1500ms OFF) */
    LED_STATE_BUSY,              /* Device active I/O: Blue fast blink (200ms ON / 200ms OFF) */
    LED_STATE_ERROR,             /* Error: Red solid 3s, then off */
    LED_STATE_USB_PREPARE,       /* USB prepare: Cyan blink (300ms ON / 300ms OFF) */
    LED_STATE_USB_COPY,          /* USB copy: Yellow blink (400ms ON / 400ms OFF) */
    LED_STATE_USB_EJECT,         /* USB eject: Magenta blink (250ms ON / 250ms OFF) */
    LED_STATE_USB_SUCCESS,       /* USB success: Green solid 2s */
    LED_STATE_USB_MOUNT_ERROR,   /* USB mount error: Red fast blink (150ms ON / 150ms OFF) */
    LED_STATE_USB_FORMAT_ERROR,  /* USB format error: Red+Blue alternate (200ms each) */
    LED_STATE_USB_COPY_ERROR,    /* USB copy error: Red+Yellow alternate (200ms each) */
} led_state_t;

/**
 * @brief Initialize LED control
 *
 * Sets up GPIO and timer/task for LED blinking patterns.
 * Uses the GPIO pin detected by led_autoprobe_resolve_gpio().
 */
void led_init(void);

/**
 * @brief Initialize LED control with specific GPIO pin
 *
 * Sets up GPIO and timer/task for LED blinking patterns.
 * Allows specifying a custom GPIO pin instead of using auto-detected value.
 *
 * @param gpio_pin GPIO pin number for WS2812 RGB LED (or -1 to use auto-detected)
 */
void led_init_with_gpio(int gpio_pin);

/**
 * @brief Set LED state
 *
 * @param state LED state (idle, busy, error)
 */
void led_set_state(led_state_t state);

/**
 * @brief Get current LED state
 *
 * @return Current LED state
 */
led_state_t led_get_state(void);
