#include "signal_stats.h"

#include <math.h>
#include <stdbool.h>

void signal_stats_compute(const uint16_t *samples, size_t count, signal_stats_t *out)
{
  *out = (signal_stats_t){0};
  if (count == 0) { return; }

  // Integer sum is exact for any block size we can hold in RAM
  uint32_t sum = 0;
  for (size_t i = 0; i < count; i++) { sum += samples[i]; }
  out->dc = (float)sum / (float)count;

  float sum_sq = 0.0f;
  for (size_t i = 0; i < count; i++) {
    float x = (float)samples[i] - out->dc;
    sum_sq += x * x;
    if (fabsf(x) > out->peak) { out->peak = fabsf(x); }
  }
  out->rms = sqrtf(sum_sq / (float)count);
}

float signal_stats_frequency(const uint16_t *samples, size_t count, float fs_hz,
                             float dc, float hysteresis)
{
  float first = 0.0f;     // Position of the first crossing, in samples
  float last = 0.0f;      // Position of the latest crossing, in samples
  uint32_t crossings = 0;
  bool armed = false;     // Set once the signal went low enough

  for (size_t i = 0; i < count; i++) {
    float x = (float)samples[i] - dc;

    if (x < -hysteresis) {
      armed = true;
    } else if (armed && x >= 0.0f) {
      // The previous sample is negative, otherwise we'd have triggered on it
      float prev = (float)samples[i - 1] - dc;
      last = (float)(i - 1) - prev / (x - prev);
      if (crossings == 0) { first = last; }
      crossings++;
      armed = false;
    }
  }

  if (crossings < 2) { return 0.0f; }
  return (float)(crossings - 1) * fs_hz / (last - first);
}
