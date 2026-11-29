#ifndef MEASUREMENTS_H
#define MEASUREMENTS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "adc_stream.h"

/**
 * @file
 * Owns the processed values of every acquired channel. One producer (the
 * acquisition thread) feeds frames in, any thread can copy out the latest
 * values, waveform or spectrum.
 */

/** Number of channels tracked */
#define MEASUREMENTS_CH_COUNT ADC_STREAM_MAX_CHANNELS

/** Samples per channel kept for display, one frame's worth */
#define MEASUREMENTS_WAVEFORM_LEN CONFIG_ADC_SAMPLES

/** Spectrum bins per channel, from DC to just below fs / 2 */
#define MEASUREMENTS_SPECTRUM_LEN (CONFIG_ADC_SAMPLES / 2)

/** Width of each spectrum bin, in Hz */
#define MEASUREMENTS_SPECTRUM_RESOLUTION_HZ \
  ((float)CONFIG_ADC_SAMPLING_FREQUENCY_HZ / CONFIG_ADC_SAMPLES)

/** Position of a devicetree channel node within each frame */
#define MEASUREMENTS_CH_IDX(label) DT_NODE_CHILD_IDX(DT_NODELABEL(label))

/**
 * @enum measurements_ch
 * @brief What each channel measures, used to index every per-channel array.
 * Values are positions in the frame (devicetree order), not ADC input numbers.
 */
typedef enum measurements_ch {
  MEASUREMENTS_CH_VOLTAGE_A = MEASUREMENTS_CH_IDX(voltage_a),
  MEASUREMENTS_CH_CURRENT_A = MEASUREMENTS_CH_IDX(current_a),
} measurements_ch_t;

// DT_NODE_CHILD_IDX counts disabled children too, while the driver only
// streams enabled ones: a disabled channel would shift every position after it
BUILD_ASSERT(DT_CHILD_NUM(DT_NODELABEL(adc_stream)) == MEASUREMENTS_CH_COUNT,
             "Every adc_stream channel node must be enabled");

/** @brief Processed values of a single channel, in physical units */
typedef struct measurements_channel {
  float dc;       /**< DC component */
  float rms;      /**< AC RMS value */
  float peak;     /**< AC peak value */
  float freq_hz;  /**< Fundamental frequency, 0 if it could not be measured */
} measurements_channel_t;

/** @brief Consistent set of values, all taken from the same acquisition frame */
typedef struct measurements_snapshot {
  uint32_t seq;  /**< Increments on every publish, 0 means no data yet */
  measurements_channel_t ch[MEASUREMENTS_CH_COUNT];  /**< Indexed by measurements_ch_t */
} measurements_snapshot_t;

/**
 * @brief Callback invoked after a new snapshot is published
 * @note Runs in the context of the thread calling measurements_process(),
 * so it must not block or call into LVGL. Hop through a queue.
 */
typedef void (*measurements_update_cb_t)(void);

// Public functions

/**
 * @brief Registers the function called when new data is published
 * @param cb Callback to invoke, or NULL to clear it
 */
void measurements_set_update_cb(measurements_update_cb_t cb);

/**
 * @brief Sets the conversion factor of a channel
 * @param ch Channel to configure
 * @param units_per_count Volts or amps represented by one ADC count
 * @return false if the channel does not exist
 */
bool measurements_set_scale(measurements_ch_t ch, float units_per_count);

/**
 * @brief Processes every channel of a frame and publishes a new snapshot
 * @note Must always be called from the same thread. The samples are only
 * read during the call.
 * @param frame Frame received from the ADC stream
 * @return false if the frame does not hold exactly MEASUREMENTS_CH_COUNT
 * channels of MEASUREMENTS_WAVEFORM_LEN samples, nothing is published then
 */
bool measurements_process(const struct adc_stream_frame *frame);

/**
 * @brief Copies out the latest published snapshot
 * @param out Destination
 * @return false if nothing has been published yet
 */
bool measurements_get(measurements_snapshot_t *out);

/**
 * @brief Copies out the raw samples of a channel from the latest frame
 * @param ch Channel to copy
 * @param dst Destination, in ADC counts
 * @param max_len Room in dst, at most MEASUREMENTS_WAVEFORM_LEN are copied
 * @return Number of samples copied, 0 if nothing has been published yet
 */
size_t measurements_get_waveform(measurements_ch_t ch, uint16_t *dst, size_t max_len);

/**
 * @brief Copies out the magnitude spectrum of a channel from the latest frame
 * @note Hanning windowed and gain corrected, in the same units as the
 * channel values (see measurements_set_scale())
 * @param ch Channel to copy
 * @param dst Destination, bin i is at i * MEASUREMENTS_SPECTRUM_RESOLUTION_HZ
 * @param max_len Room in dst, at most MEASUREMENTS_SPECTRUM_LEN are copied
 * @return Number of bins copied, 0 if nothing has been published yet
 */
size_t measurements_get_spectrum(measurements_ch_t ch, float *dst, size_t max_len);

#endif /* MEASUREMENTS_H */
