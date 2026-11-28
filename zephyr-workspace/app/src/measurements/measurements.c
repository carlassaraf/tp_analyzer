#include "measurements.h"
#include "signal_stats.h"

#include <zephyr/kernel.h>

/** Default scale: ADC half range maps to 1.0, same as the screens use today */
#define DEFAULT_SCALE         (1.0f / 2048.0f)
/** Below this AC RMS (in ADC counts) the channel is noise, no frequency */
#define FREQ_MIN_RMS_COUNTS   20.0f
/** Zero crossing hysteresis as a fraction of the AC peak */
#define FREQ_HYSTERESIS_RATIO 0.1f

static K_MUTEX_DEFINE(s_mux);

// Shared with readers, only touched while holding s_mux
static measurements_snapshot_t s_published;
static float s_scale[MEASUREMENTS_CH_COUNT] = {
  [0 ... MEASUREMENTS_CH_COUNT - 1] = DEFAULT_SCALE,
};

// Private to the producer thread: next snapshot, built outside the lock
static measurements_snapshot_t s_pending;

static measurements_update_cb_t s_update_cb = NULL;

static measurements_channel_t process_channel(const struct adc_stream_block *block)
{
  signal_stats_t stats;
  signal_stats_compute(block->samples, block->count, &stats);

  float freq_hz = 0.0f;
  if (stats.rms >= FREQ_MIN_RMS_COUNTS) {
    freq_hz = signal_stats_frequency(block->samples, block->count,
                                     (float)CONFIG_ADC_SAMPLING_FREQUENCY_HZ,
                                     stats.dc, FREQ_HYSTERESIS_RATIO * stats.peak);
  }

  k_mutex_lock(&s_mux, K_FOREVER);
  float scale = s_scale[block->index];
  k_mutex_unlock(&s_mux);

  return (measurements_channel_t){
    // Counts are unsigned, the input is biased at half range
    .dc      = (stats.dc - 2048.0f) * scale,
    .rms     = stats.rms * scale,
    .peak    = stats.peak * scale,
    .freq_hz = freq_hz,
  };
}

static void publish(void)
{
  s_pending.seq++;

  k_mutex_lock(&s_mux, K_FOREVER);
  s_published = s_pending;
  k_mutex_unlock(&s_mux);

  if (s_update_cb) { s_update_cb(); }
}

void measurements_set_update_cb(measurements_update_cb_t cb)
{
  s_update_cb = cb;
}

bool measurements_set_scale(measurements_ch_t ch, float units_per_count)
{
  if ((unsigned int)ch >= MEASUREMENTS_CH_COUNT) { return false; }

  k_mutex_lock(&s_mux, K_FOREVER);
  s_scale[ch] = units_per_count;
  k_mutex_unlock(&s_mux);
  return true;
}

bool measurements_process(const struct adc_stream_frame *frame)
{
  if (frame == NULL || frame->samples == NULL || frame->count == 0) { return false; }
  // Positions only map to measurements_ch_t if the frame has every channel
  if (frame->num_channels != MEASUREMENTS_CH_COUNT) { return false; }

  for (uint8_t i = 0; i < MEASUREMENTS_CH_COUNT; i++) {
    struct adc_stream_block block = adc_stream_frame_get_block(frame, i);
    s_pending.ch[i] = process_channel(&block);
  }
  publish();
  return true;
}

bool measurements_get(measurements_snapshot_t *out)
{
  k_mutex_lock(&s_mux, K_FOREVER);
  *out = s_published;
  k_mutex_unlock(&s_mux);
  return out->seq != 0;
}
