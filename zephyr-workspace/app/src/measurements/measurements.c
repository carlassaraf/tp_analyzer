#include "measurements.h"
#include "signal_stats.h"
#include "dsp.h"

#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/util.h>

/** Default scale: ADC half range maps to 1.0, same as the screens use today */
#define DEFAULT_SCALE         (1.0f / 2048.0f)
/** Below this AC RMS (in ADC counts) the channel is noise, no frequency */
#define FREQ_MIN_RMS_COUNTS   20.0f
/** Zero crossing hysteresis as a fraction of the AC peak */
#define FREQ_HYSTERESIS_RATIO 0.1f
/** Mid-scale of the 12-bit ADC, where the front end biases 0 V/0 A */
#define ADC_MID_COUNTS        2048.0f
/** Coherent gain of a Hanning window, divided out to keep amplitudes */
#define HANNING_GAIN          0.5f

/** @brief Per-channel arrays, too big to copy on every publish */
typedef struct measurements_buffers {
  uint16_t waveform[MEASUREMENTS_CH_COUNT][MEASUREMENTS_WAVEFORM_LEN];
  float spectrum[MEASUREMENTS_CH_COUNT][MEASUREMENTS_SPECTRUM_LEN];
} measurements_buffers_t;

static K_MUTEX_DEFINE(s_mux);

// Shared with readers, only touched while holding s_mux
static measurements_snapshot_t s_published;
static uint8_t s_published_buf;   // Which of s_buffers readers copy from
static float s_scale[MEASUREMENTS_CH_COUNT] = {
  [0 ... MEASUREMENTS_CH_COUNT - 1] = DEFAULT_SCALE,
};

/*
 * Double buffer for the arrays: the producer fills the one readers aren't
 * using, then publish() swaps the index under the lock. Readers only copy
 * from s_buffers[s_published_buf] while holding the lock, so the producer
 * never writes into memory that is being read.
 */
static measurements_buffers_t s_buffers[2];

// Private to the producer thread: next snapshot, built outside the lock
static measurements_snapshot_t s_pending;

// FFT state, private to the producer thread
static arm_rfft_fast_instance_f32 s_fft;
static float s_window[MEASUREMENTS_WAVEFORM_LEN];  // Hanning, gain corrected
static float s_fft_in[MEASUREMENTS_WAVEFORM_LEN];
static bool s_fft_ready;

static measurements_update_cb_t s_update_cb = NULL;

static void fft_init(void)
{
  dsp_fft_init(&s_fft);
  arm_hanning_f32(s_window, MEASUREMENTS_WAVEFORM_LEN);
  arm_scale_f32(s_window, 1.0f / HANNING_GAIN, s_window, MEASUREMENTS_WAVEFORM_LEN);
  s_fft_ready = true;
}

static float get_scale(uint8_t index)
{
  k_mutex_lock(&s_mux, K_FOREVER);
  float scale = s_scale[index];
  k_mutex_unlock(&s_mux);
  return scale;
}

static measurements_channel_t process_channel(const struct adc_stream_block *block,
                                              float scale, float *spectrum)
{
  signal_stats_t stats;
  signal_stats_compute(block->samples, block->count, &stats);

  float freq_hz = 0.0f;
  if (stats.rms >= FREQ_MIN_RMS_COUNTS) {
    freq_hz = signal_stats_frequency(block->samples, block->count,
                                     (float)CONFIG_ADC_SAMPLING_FREQUENCY_HZ,
                                     stats.dc, FREQ_HYSTERESIS_RATIO * stats.peak);
  }

  // Spectrum in the same units as the values, DC offset kept in bin 0
  for (size_t i = 0; i < block->count; i++) {
    s_fft_in[i] = ((float)block->samples[i] - ADC_MID_COUNTS) * scale;
  }
  arm_mult_f32(s_fft_in, s_window, s_fft_in, MEASUREMENTS_WAVEFORM_LEN);
  dsp_fft_run(&s_fft, s_fft_in, spectrum);

  return (measurements_channel_t){
    .dc      = (stats.dc - ADC_MID_COUNTS) * scale,
    .rms     = stats.rms * scale,
    .peak    = stats.peak * scale,
    .freq_hz = freq_hz,
  };
}

static void publish(uint8_t filled_buf)
{
  s_pending.seq++;

  k_mutex_lock(&s_mux, K_FOREVER);
  s_published = s_pending;
  s_published_buf = filled_buf;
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
  if (frame == NULL || frame->samples == NULL) { return false; }
  // Positions only map to measurements_ch_t if the frame has every channel,
  // and the FFT size is fixed at build time
  if (frame->num_channels != MEASUREMENTS_CH_COUNT ||
      frame->count != MEASUREMENTS_WAVEFORM_LEN) {
    return false;
  }
  if (!s_fft_ready) { fft_init(); }

  // Only this thread changes s_published_buf, so it can read it unlocked
  const uint8_t fill = !s_published_buf;
  measurements_buffers_t *buf = &s_buffers[fill];

  for (uint8_t i = 0; i < MEASUREMENTS_CH_COUNT; i++) {
    struct adc_stream_block block = adc_stream_frame_get_block(frame, i);
    memcpy(buf->waveform[i], block.samples, sizeof(buf->waveform[i]));
    s_pending.ch[i] = process_channel(&block, get_scale(i), buf->spectrum[i]);
  }
  publish(fill);
  return true;
}

bool measurements_get(measurements_snapshot_t *out)
{
  k_mutex_lock(&s_mux, K_FOREVER);
  *out = s_published;
  k_mutex_unlock(&s_mux);
  return out->seq != 0;
}

size_t measurements_get_waveform(measurements_ch_t ch, uint16_t *dst, size_t max_len)
{
  if ((unsigned int)ch >= MEASUREMENTS_CH_COUNT || dst == NULL) { return 0; }
  const size_t len = MIN(max_len, (size_t)MEASUREMENTS_WAVEFORM_LEN);

  k_mutex_lock(&s_mux, K_FOREVER);
  const bool valid = s_published.seq != 0;
  if (valid) { memcpy(dst, s_buffers[s_published_buf].waveform[ch], len * sizeof(*dst)); }
  k_mutex_unlock(&s_mux);
  return valid ? len : 0;
}

size_t measurements_get_spectrum(measurements_ch_t ch, float *dst, size_t max_len)
{
  if ((unsigned int)ch >= MEASUREMENTS_CH_COUNT || dst == NULL) { return 0; }
  const size_t len = MIN(max_len, (size_t)MEASUREMENTS_SPECTRUM_LEN);

  k_mutex_lock(&s_mux, K_FOREVER);
  const bool valid = s_published.seq != 0;
  if (valid) { memcpy(dst, s_buffers[s_published_buf].spectrum[ch], len * sizeof(*dst)); }
  k_mutex_unlock(&s_mux);
  return valid ? len : 0;
}
