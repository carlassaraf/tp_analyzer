/*
 * Copyright (c) 2026 Fabrizio Carlassara
 * SPDX-License-Identifier: Apache-2.0
 */
#ifndef APP_DRIVERS_ADC_STREAM_H_
#define APP_DRIVERS_ADC_STREAM_H_

#include <zephyr/device.h>
#include <zephyr/kernel.h>

/**
 * @file
 * Public API for the app-local continuous ADC + DMA streaming driver.
 *
 * See ZEPHYR_MIGRATION.md, Phase 1b, for why this exists instead of the
 * stock ADC subsystem API (zephyr/drivers/adc.h): that API is built around
 * one-shot/repeated *sequences*, not a free-running producer, and the stock
 * raspberrypi,pico-adc driver has no DMA path to begin with.
 *
 * This is intentionally NOT a zephyr/drivers/adc.h-conformant driver, and
 * doesn't use the newer CONFIG_ADC_STREAM/RTIO API either — there is
 * exactly one consumer (tasks/ad_task.c) so the generic sequence/channel
 * mask contract and RTIO mempool machinery a general-purpose upstream
 * driver would need just adds risk for this phase. Revisit only if this
 * ever needs to be reusable/upstreamable.
 */

/**
 * Number of ADC channels this stream produces, read from the number of
 * enabled channel child nodes on the adc_stream devicetree node (voltage_a,
 * current_a, ...) — shared here so consumers (ad_thread.c, screen_update.c)
 * size their own per-channel bookkeeping off the same source of truth
 * instead of duplicating the DT lookup or hardcoding a channel count.
 */
#define ADC_STREAM_MAX_CHANNELS DT_CHILD_NUM_STATUS_OKAY(DT_NODELABEL(adc_stream))

/**
 * One completed ping-pong half-buffer: the same time window for every
 * channel, handed off via k_msgq. Channels are converted one after another
 * (round robin), so sample k of position i is taken i / (num_channels * fs)
 * seconds after sample k of position 0.
 */
struct adc_stream_frame {
	/** De-interleaved samples, position i starts at samples + i * count.
	 *  Points into the driver's internal buffer, not copied — valid until
	 *  the *next* frame is posted.
	 */
	const uint16_t *samples;
	/** ADC channel number of each position, in conversion order */
	const uint8_t *channels;
	uint8_t num_channels;
	/** Samples per channel */
	size_t count;
	/** Increments on every completed buffer, a gap means frames were lost */
	uint32_t seq;
};

/** The samples of a single channel within a frame */
struct adc_stream_block {
	/** Same lifetime as the frame it comes from */
	const uint16_t *samples;
	size_t count;
	/** Position in the frame (0..num_channels-1), use this to index arrays */
	uint8_t index;
	/** ADC input number, only meaningful to the hardware */
	uint8_t channel;
};

/**
 * @brief Gets one channel of a frame
 * @param frame Frame received from the stream
 * @param position Index below frame->num_channels (not the ADC channel number)
 */
static inline struct adc_stream_block adc_stream_frame_get_block(
	const struct adc_stream_frame *frame, uint8_t position)
{
	return (struct adc_stream_block){
		.samples = &frame->samples[position * frame->count],
		.count = frame->count,
		.index = position,
		.channel = frame->channels[position],
	};
}

/**
 * @brief Start free-running acquisition.
 *
 * One @ref adc_stream_frame is pushed to @p msgq per completed DMA buffer
 * (CONFIG_ADC_STREAM_PER_CHANNEL_BUFFER_SIZE samples per channel). The
 * msgq's message size must be sizeof(struct adc_stream_frame) — sample data
 * itself is not copied, so the consumer must be done with a frame before the
 * next one lands.
 *
 * @param dev  adc_stream device, e.g. DEVICE_DT_GET(DT_NODELABEL(adc_stream))
 * @param msgq Queue the driver pushes completed frames onto.
 * @return 0 on success, -EINVAL if msgq's message size doesn't match,
 *         negative errno from the underlying dma_config()/dma_start() otherwise.
 */
int adc_stream_start(const struct device *dev, struct k_msgq *msgq);

/** @brief Stop acquisition. Safe to call whether or not it was started. */
int adc_stream_stop(const struct device *dev);

#endif /* APP_DRIVERS_ADC_STREAM_H_ */
