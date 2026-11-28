#ifndef SIM_INPUT_H
#define SIM_INPUT_H

#include "adc_stream.h"

/**
 * @file
 * Test-only replacement for the ADC samples: fills frames with known sines
 * so the processing can be checked without a real signal. Enabled with
 * CONFIG_AD_SIMULATED_INPUT, see sim.conf.
 */

/**
 * @brief Replaces the samples of a frame with synthetic ones. The rest of
 * the frame (channels, count, seq) is kept, so timing stays real.
 * @note Phase continues across calls, as if the signal never stopped.
 * The samples stay valid until the next call.
 * @param frame Frame received from the ADC stream, modified in place
 * @return false if the frame does not fit the simulation buffer
 */
bool sim_input_fill(struct adc_stream_frame *frame);

#endif /* SIM_INPUT_H */
