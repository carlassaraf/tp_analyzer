#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/rtc.h>
#include <zephyr/logging/log.h>
#include <lvgl_input_device.h>

#include "lvgl.h"
#include "lvgl/screen_manager.h"
#include "lvgl/screen_update.h"
#include "ui.h"

#include "dev_state/dev_state.h"
#include "measurements/measurements.h"

LOG_MODULE_REGISTER(ui_thread, LOG_LEVEL_INF);

// LVGL Display device
static const struct device *display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
static const struct device *rtc = DEVICE_DT_GET(DT_NODELABEL(powman_rtc));
static const struct device *lvgl_encoder = DEVICE_DT_GET(DT_NODELABEL(lvgl_encoder));

// Private prototypes and callbacks
static void ui_init_minimal(void);
static void rtc_timer_cb(struct k_timer *timer_id);
static void on_dev_state_timeout(dev_state_timeout_evt_t evt);
static void on_measurements_update(void);

// Zephyr Timer to handle the RTC callback
K_TIMER_DEFINE(rtc_timer, rtc_timer_cb, NULL);

void ui_thread(void *param1, void *param2, void *param3)
{
  ARG_UNUSED(param1);
  ARG_UNUSED(param2);
  ARG_UNUSED(param3);

  if (!device_is_ready(display_dev)) {
    LOG_ERR("Display device not ready");
    return;
  }

  // UI related initialization
  ui_init_minimal();
  // Create input group for the encoder
  lv_group_t *group = lv_group_create();
  lv_group_set_default(group);
  lv_indev_set_group(lvgl_input_get_indev(lvgl_encoder), group);

  screen_manager_init();
  screen_update_init();
  measurements_set_update_cb(on_measurements_update);

  // Register timeout callback
  dev_state_set_timeout_cb(on_dev_state_timeout);

  // RTC and SoftTimer initialization to set UI
  /** @todo Proper RTC initialization */
  struct rtc_time default_dt = { .tm_mday = 16, .tm_mon = 6, .tm_year = 2026, .tm_hour = 20, .tm_min = 52 };
  if (rtc_set_time(rtc, &default_dt)) {
    LOG_ERR("Failed to initialize RTC");
  }
  LOG_INF("Successfully initialized RTC to %02d/%02d/%02d %02d:%02d:00", 
    default_dt.tm_mday, default_dt.tm_mon + 1, default_dt.tm_year, default_dt.tm_hour, default_dt.tm_min);
  k_timer_start(&rtc_timer, K_SECONDS(60), K_SECONDS(60));
  screen_update_cmd_push(SCREEN_UPDATE_DATETIME, (void*)&default_dt);

  // Render the first frame before turning blanking off, so we don't flash
  // whatever garbage was left in the panel's RAM at boot.
  lv_timer_handler();
  if (display_blanking_off(display_dev) < 0) {
    LOG_ERR("Failed to turn display blanking off");
  }

  LOG_INF("Successfully initialized display");

  while (true) {
    screen_update();
    screen_manager_step();
    lv_timer_handler();
    k_msleep(5);
  }
}

// Private functions

/** @brief Trimmed out version of ui_init from SquareLine Studio */
static void ui_init_minimal(void) {
  LV_EVENT_GET_COMP_CHILD = lv_event_register_id();
  ui_scrBoot_screen_init();
  lv_screen_load(ui_scrBoot);
}

/**
 * @brief Called every 1 min to update datetime in UI
 */
static void rtc_timer_cb(struct k_timer *timer_id)
{
  // Local datetime struct
  static struct rtc_time dt = {0};
  if(rtc_get_time(rtc, &dt)) {
    LOG_ERR("Unable to get RTC datetime");
    return;
  }
  // Update UI command
  screen_update_cmd_push(SCREEN_UPDATE_DATETIME, (void*)&dt);
  LOG_INF("RTC datetime %02d/%02d/%02d %02d:%02d:00",
    dt.tm_mday, dt.tm_mon + 1, dt.tm_year, dt.tm_hour, dt.tm_min);
}

/**
 * @brief Reacts to a dev_state timeout expiring. Runs in k_timer expiry
 * (interrupt-level) context — must stay non-blocking.
 */
static void on_dev_state_timeout(dev_state_timeout_evt_t evt)
{
  switch (evt) {
    case DEV_STATE_TIMEOUT_SCREEN:
      // screen_manager_step() resolves it on its next pass through the ui_thread loop.
      LOG_WRN("Screen timeout expired");
      screen_manager_go_to(SCREEN_MENU);
      break;
    case DEV_STATE_TIMEOUT_PWR_OFF:
      /** @todo Actually power off the device */
      LOG_WRN("Power-off timeout expired");
      break;
  }
}

/**
 * @brief Called from ad_thread each time a new frame is published. Runs in
 * that thread, so it only queues refreshes: the handlers read the data later
 * from the UI thread.
 */
static void on_measurements_update(void)
{
  screen_update_cmd_push(SCREEN_UPDATE_OSC_DATA, NULL);
  screen_update_cmd_push(SCREEN_UPDATE_FFT_DATA, NULL);
}
