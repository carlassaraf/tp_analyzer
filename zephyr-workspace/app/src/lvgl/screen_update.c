#include "screens.h"
#include "screen_update.h"
#include "screen_manager.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/rtc.h>

#include "measurements/measurements.h"
#include <stdbool.h>

LOG_MODULE_REGISTER(screen_update, LOG_LEVEL_INF);

/**
 * @struct screen_update_msg
 * @brief Wrapper struct to hold screen update information
 */
typedef struct screen_update_msg {
  screen_update_cmd_t cmd;  /**< Type of update to run */
  void *data;               /**< Necessary data (if any) */
} screen_update_msg_t;

// Internal queue for receiving and dispatching commands
K_MSGQ_DEFINE(screen_update_msgq, sizeof(screen_update_msg_t), 10, sizeof(void *));

// One bit per refresh command already waiting in the queue
static ATOMIC_DEFINE(s_pending, SCREEN_UPDATE_CMD_COUNT);

/**
 * @brief Refresh commands carry no data, the handler reads the latest values
 * from measurements, so one waiting in the queue is as good as several
 */
static inline bool is_refresh_cmd(screen_update_cmd_t cmd)
{
  return cmd == SCREEN_UPDATE_OSC_DATA || cmd == SCREEN_UPDATE_FFT_DATA;
}

// Private command handlers
static void screen_update_plot_data(void *data);
static void screen_update_fft_data(void *data);
static void screen_update_datetime(void *data);

// Command handler pointer to dispatch pending updates
static void (*screen_update_handlers[])(void*) = {
  [SCREEN_UPDATE_OSC_DATA]  = screen_update_plot_data,
  [SCREEN_UPDATE_FFT_DATA]  = screen_update_fft_data,
  [SCREEN_UPDATE_DATETIME]  = screen_update_datetime,
};

// Public functions

void screen_update_init(void) {
  // No-op: screen_update_msgq is statically initialized by K_MSGQ_DEFINE above
}

void screen_update_cmd_push(screen_update_cmd_t cmd, void *data) {
  screen_update_msg_t msg = { .cmd = cmd, .data = data };
  // Skipping is safe: the waiting one will read the newest values anyway,
  // and queueing more would only fill the queue when the UI is slower than
  // the 100 ms frame rate
  if (is_refresh_cmd(cmd) && atomic_test_and_set_bit(s_pending, cmd)) { return; }
  if (k_msgq_put(&screen_update_msgq, &msg, K_NO_WAIT) != 0) {
    if (is_refresh_cmd(cmd)) { atomic_clear_bit(s_pending, cmd); }
    LOG_WRN("Screen update message queue full. Dropping message");
  }
}

void screen_update(void) {
  screen_update_msg_t latest[SCREEN_UPDATE_CMD_COUNT];
  bool has_msg[SCREEN_UPDATE_CMD_COUNT] = {false};
  screen_update_msg_t msg;

  // Drain the entire queue, keeping only the latest message per command
  while (k_msgq_get(&screen_update_msgq, &msg, K_NO_WAIT) == 0) {
    // Cleared before handling, so a frame arriving meanwhile queues again
    if (is_refresh_cmd(msg.cmd)) { atomic_clear_bit(s_pending, msg.cmd); }
    latest[msg.cmd] = msg;
    has_msg[msg.cmd] = true;
  }

  // Each handler gets its own lock window
  for (int i = 0; i < SCREEN_UPDATE_CMD_COUNT; i++) {
    if (!has_msg[i]) continue;
    lv_lock();
    screen_update_handlers[i](latest[i].data);
    lv_unlock();
  }
}

// Private functions and helpers

static void screen_update_plot_data(void *data)
{
  ARG_UNUSED(data);
  // Cant send data if screen is not active
  if(screen_manager_get_active_screen() != SCREEN_OSC) { return; }

  // Only the channel the user has selected on this screen (voltage or current)
  const measurements_ch_t ch = scr_oscilloscope_get_active_channel();

  static uint16_t waveform[MEASUREMENTS_WAVEFORM_LEN];
  const size_t n = measurements_get_waveform(ch, waveform, ARRAY_SIZE(waveform));
  if (n == 0) { return; }
  scr_oscilloscope_update_chart(waveform, n);

  measurements_snapshot_t snap;
  if (!measurements_get(&snap)) { return; }
  scr_oscilloscope_update_peak(snap.ch[ch].peak);
  scr_oscilloscope_update_rms(snap.ch[ch].rms);
  scr_oscilloscope_update_frequency(snap.ch[ch].freq_hz);
}

static void screen_update_fft_data(void *data)
{
  ARG_UNUSED(data);
  // Cant send data if screen is not active
  if(screen_manager_get_active_screen() != SCREEN_FFT) { return; }

  // Only the channel the user has selected on this screen (voltage or current)
  const measurements_ch_t ch = scr_fft_get_active_channel();

  static float spectrum[MEASUREMENTS_SPECTRUM_LEN];
  const size_t n = measurements_get_spectrum(ch, spectrum, ARRAY_SIZE(spectrum));
  if (n == 0) { return; }
  scr_fft_update_chart(spectrum, n, MEASUREMENTS_SPECTRUM_RESOLUTION_HZ);

  measurements_snapshot_t snap;
  if (!measurements_get(&snap)) { return; }
  scr_fft_update_frequency(snap.ch[ch].freq_hz);
  scr_fft_update_peak(snap.ch[ch].peak);
  scr_fft_update_rms(snap.ch[ch].rms);
}

static void screen_update_datetime(void *data)
{
  struct rtc_time *dt = (struct rtc_time*)data;
  // Update topbar datetime
  screen_manager_update_datetime(dt);
  // Only update if it's not active to load them on next prepare call
  if(screen_manager_get_active_screen() != SCREEN_DATETIME) {
    scr_datetime_update_datetime(dt);
  }
}
