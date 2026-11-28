#ifndef SIGNAL_STATS_H
#define SIGNAL_STATS_H

#include <stddef.h>
#include <stdint.h>

/**
 * @file
 * Pure time-domain math over a block of raw ADC samples. No RTOS, LVGL or
 * CMSIS dependencies, so it can be compiled and tested on the host.
 */

/** @brief Results of signal_stats_compute(), all in raw ADC counts */
typedef struct signal_stats {
  float dc;    /**< Mean value of the block */
  float rms;   /**< RMS value with the DC component removed */
  float peak;  /**< Largest absolute deviation from the DC value */
} signal_stats_t;

/**
 * @brief Computes DC, AC RMS and AC peak of a block
 * @note RMS is only exact when the block holds a whole number of cycles
 * @param samples Raw ADC samples
 * @param count Number of samples
 * @param out Destination, zeroed if count is 0
 */
void signal_stats_compute(const uint16_t *samples, size_t count, signal_stats_t *out);

/**
 * @brief Estimates the fundamental frequency from interpolated rising
 * crossings of the DC level
 * @note Needs at least two rising crossings in the block, so the lowest
 * measurable frequency is between 1 and 2 cycles per block
 * @param samples Raw ADC samples
 * @param count Number of samples
 * @param fs_hz Sampling frequency in Hz
 * @param dc Level to detect crossings of, in ADC counts
 * @param hysteresis How far below dc the signal has to go before the next
 * crossing counts, in ADC counts
 * @return Frequency in Hz, 0 if it could not be measured
 */
float signal_stats_frequency(const uint16_t *samples, size_t count, float fs_hz,
                             float dc, float hysteresis);

#endif /* SIGNAL_STATS_H */
