#ifndef HELPERS_INPUT_ACTIVITY_H
#define HELPERS_INPUT_ACTIVITY_H

#include <stdbool.h>
#include <stdint.h>

#include "lvgl.h"

/**
 * @file
 * Encoder activity seen from the LVGL thread, for screens that react to
 * input from their step() callback (e.g. showing and hiding a side menu).
 * Built on LVGL's own inactivity counter, so there are no timers or input
 * callbacks to register, clean up, or call LVGL from the wrong thread.
 * Only call these from the LVGL thread with the LVGL lock held.
 */

/** @brief Per-screen tracking state */
typedef struct ui_input_activity {
  uint32_t last_idle_ms;  /**< Idle time seen on the previous check */
} ui_input_activity_t;

/** @return Milliseconds since the last input on any input device */
static inline uint32_t ui_input_idle_ms(void)
{
  return lv_display_get_inactive_time(NULL);
}

/**
 * @brief Forgets any input that happened before now, e.g. the click that
 *        opened the screen. Call from the screen's init().
 */
static inline void ui_input_activity_reset(ui_input_activity_t *activity)
{
  activity->last_idle_ms = ui_input_idle_ms();
}

/**
 * @brief Checks for input since the previous call (or the reset)
 * @return true if there was any input in between
 */
static inline bool ui_input_activity_new(ui_input_activity_t *activity)
{
  const uint32_t idle_ms = ui_input_idle_ms();
  // LVGL's idle counter restarts from 0 on every input event
  const bool new_input = idle_ms < activity->last_idle_ms;
  activity->last_idle_ms = idle_ms;
  return new_input;
}

#endif /* HELPERS_INPUT_ACTIVITY_H */
