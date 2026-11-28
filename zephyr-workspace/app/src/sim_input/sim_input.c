#include "sim_input.h"
#include "measurements/measurements.h"

#include <math.h>
#include <zephyr/kernel.h>

#define TWO_PI      6.28318530718f
/** DC level of every channel, slightly off mid-scale so DC removal shows */
#define SIM_OFFSET  2060
/** Peak-to-peak noise added to every sample, in ADC counts */
#define SIM_NOISE   7

/*
 * Expected measurements_get() readings with the default scale (1/2048),
 * computed on the host from this same generator, over 50 frames:
 *
 *               dc          rms             peak            freq_hz
 *   50.00 Hz
 *   VOLTAGE_A   0.0059      0.5178-0.5180   0.7334-0.7339   49.99-50.01
 *   CURRENT_A   0.0059      0.2071-0.2072   0.2940-0.2945   49.98-50.02
 *   53.70 Hz (frames don't hold whole cycles, so dc/rms/peak wander)
 *   VOLTAGE_A   -0.034-0.046 0.512-0.522    0.734-0.774     53.69-53.71
 *   CURRENT_A   -0.010-0.022 0.205-0.209    0.295-0.310     53.69-53.72
 */

/** @brief Synthetic signal of one channel */
typedef struct sim_channel {
  float amplitude;  /**< Peak, in ADC counts */
  float phase_deg;  /**< Relative to the voltage */
} sim_channel_t;

// Positions without an entry stay flat at SIM_OFFSET
static const sim_channel_t s_channels[MEASUREMENTS_CH_COUNT] = {
  [MEASUREMENTS_CH_VOLTAGE_A] = { .amplitude = 1500.0f, .phase_deg =   0.0f },
  [MEASUREMENTS_CH_CURRENT_A] = { .amplitude =  600.0f, .phase_deg = -30.0f },
};

static uint16_t s_samples[MEASUREMENTS_CH_COUNT * CONFIG_ADC_SAMPLES];
static float s_phase;        // Fundamental phase at the start of the next frame
static uint32_t s_rng = 1;   // Deterministic noise

static int32_t noise(void)
{
  s_rng = s_rng * 1103515245u + 12345u;
  return (int32_t)((s_rng >> 16) % SIM_NOISE) - SIM_NOISE / 2;
}

bool sim_input_fill(struct adc_stream_frame *frame)
{
  if (frame->num_channels != MEASUREMENTS_CH_COUNT || frame->count > CONFIG_ADC_SAMPLES) {
    return false;
  }

  const float freq_hz = CONFIG_AD_SIMULATED_FREQ_CHZ / 100.0f;
  const float step = TWO_PI * freq_hz / (float)CONFIG_ADC_SAMPLING_FREQUENCY_HZ;

  for (uint8_t ch = 0; ch < MEASUREMENTS_CH_COUNT; ch++) {
    uint16_t *dst = &s_samples[ch * frame->count];
    const float phase0 = s_phase + s_channels[ch].phase_deg * TWO_PI / 360.0f;

    for (size_t k = 0; k < frame->count; k++) {
      int32_t x = SIM_OFFSET + (int32_t)lroundf(s_channels[ch].amplitude * sinf(phase0 + step * k)) + noise();
      dst[k] = (uint16_t)CLAMP(x, 0, 4095);
    }
  }

  // Keep the phase small so float precision doesn't degrade over time
  s_phase = fmodf(s_phase + step * frame->count, TWO_PI);
  frame->samples = s_samples;
  return true;
}
