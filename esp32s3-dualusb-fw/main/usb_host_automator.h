/**
 * @file usb_host_automator.h
 * @brief USB Host Automator - Automated USB Workflow FSM
 *
 * Implements a finite state machine for automated USB stick preparation:
 * 1. WAIT - Wait for USB stick insertion
 * 2. PREPARE - Format USB and set volume label from SPIFFS
 * 3. COPY - Copy files from SPIFFS to USB
 * 4. SYNC - Ensure all writes complete
 * 5. SUCCESS - Flash white LED and safe eject
 * 6. ERROR - Handle errors gracefully
 *
 * @author A.R. Ansari
 * @date 2025-11-04
 * @version 1.0.0
 */

#ifndef USB_HOST_AUTOMATOR_H
#define USB_HOST_AUTOMATOR_H

#include "esp_err.h"

/**
 * @brief FSM State enumeration
 */
typedef enum {
    AUTOMATOR_STATE_WAIT,      /**< Waiting for USB insertion */
    AUTOMATOR_STATE_PREPARE,   /**< Formatting and labeling USB */
    AUTOMATOR_STATE_COPY,      /**< Copying files from SPIFFS */
    AUTOMATOR_STATE_SYNC,      /**< Syncing filesystem */
    AUTOMATOR_STATE_SUCCESS,   /**< Success - safe eject */
    AUTOMATOR_STATE_ERROR      /**< Error state */
} automator_state_t;

/**
 * @brief Initialize USB Host Automator
 *
 * Creates FreeRTOS task for automated USB workflow.
 * Task runs FSM loop: WAIT -> PREPARE -> COPY -> SYNC -> SUCCESS -> WAIT
 *
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t usb_host_automator_init(void);

/**
 * @brief Deinitialize USB Host Automator
 *
 * Stops automator task and cleans up resources.
 *
 * @return ESP_OK on success
 */
esp_err_t usb_host_automator_deinit(void);

/**
 * @brief Get current automator state
 *
 * @return Current FSM state
 */
automator_state_t usb_host_automator_get_state(void);

/**
 * @brief Get state name as string
 *
 * @param[in] state FSM state
 * @return State name string
 */
const char *usb_host_automator_state_name(automator_state_t state);

#endif // USB_HOST_AUTOMATOR_H

