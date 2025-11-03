/**
 * @file app_mode.h
 * @brief Application mode selection (DEVICE vs HOST)
 *
 * Allows selecting between DEVICE mode (default) and HOST mode
 * by checking BOOT1 (GPIO0) during startup.
 */

#ifndef APP_MODE_H
#define APP_MODE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Application mode enumeration
 */
typedef enum {
    APP_MODE_DEVICE = 0,  /**< USB Device mode (MSC) */
    APP_MODE_HOST = 1     /**< USB Host mode */
} app_mode_t;

/**
 * @brief Select application mode based on BOOT1 (GPIO0)
 *
 * - If BOOT1 is held LOW during reset → HOST mode
 * - If BOOT1 is released (HIGH) → DEVICE mode (default)
 *
 * @return app_mode_t - Selected mode (DEVICE or HOST)
 *
 * @note Call this early in app_main() before USB initialization
 */
app_mode_t app_mode_select(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_MODE_H */

