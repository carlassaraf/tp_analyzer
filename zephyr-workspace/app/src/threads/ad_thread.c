#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "measurements/measurements.h"
#include "ad_thread.h"
#include "adc_stream.h"
#ifdef CONFIG_AD_SIMULATED_INPUT
#include "sim_input/sim_input.h"
#endif

/* Custom ADC device from devicetree */
static const struct device *adc = DEVICE_DT_GET(DT_NODELABEL(adc_stream));
/* Message queue used to get data from DMA */
K_MSGQ_DEFINE(adc_msgq, sizeof(struct adc_stream_frame), 2, sizeof(void *));

LOG_MODULE_REGISTER(ad_thread, LOG_LEVEL_INF);

/** Frames between snapshot logs, 10 frames of 100 ms is 1 s */
#define LOG_SNAPSHOT_EVERY_FRAMES 10

/**
 * @brief Logs the latest snapshot. Called from the thread, not a k_timer:
 * measurements_get() takes a mutex, which can't be done in interrupt context.
 */
static void log_measurements(void)
{
	measurements_snapshot_t snap;
	if (!measurements_get(&snap)) { return; }

	LOG_INF("seq = %u", snap.seq);
	for (int i = 0; i < MEASUREMENTS_CH_COUNT; i++) {
		// Floats are promoted to double in variadic calls, make it explicit
		LOG_INF("ch%d: dc = %.4f rms = %.4f peak = %.4f freq_hz = %.2f", i,
			(double)snap.ch[i].dc, (double)snap.ch[i].rms,
			(double)snap.ch[i].peak, (double)snap.ch[i].freq_hz);
	}
}

/** @brief AD consumer thread */
void ad_thread(void *param1, void *param2, void *param3)
{
  ARG_UNUSED(param1);
  ARG_UNUSED(param2);
  ARG_UNUSED(param3);

	if (!device_is_ready(adc)) {
		LOG_ERR("ADC stream device not ready");
		return;
	}

	int err = adc_stream_start(adc, &adc_msgq);
	if (err) {
		LOG_ERR("adc_stream_start failed: %d", err);
		return;
	}
	LOG_INF("ADC stream started, waiting for frames...");
#ifdef CONFIG_AD_SIMULATED_INPUT
	LOG_WRN("Simulated ADC input: %d.%02d Hz sines replace the real samples",
		CONFIG_AD_SIMULATED_FREQ_CHZ / 100, CONFIG_AD_SIMULATED_FREQ_CHZ % 100);
#endif

	uint32_t expected_seq = 0;
	bool first = true;

  while (1) {
		struct adc_stream_frame frame;
		err = k_msgq_get(&adc_msgq, &frame, K_SECONDS(2));
		if (err) {
			LOG_WRN("No ADC frame in 2s - check DMA wiring/pinctrl");
			continue;
		}
		if (!first && frame.seq != expected_seq) {
			LOG_WRN("Lost %u ADC frames", frame.seq - expected_seq);
		}
		first = false;
		expected_seq = frame.seq + 1;

#ifdef CONFIG_AD_SIMULATED_INPUT
		if (!sim_input_fill(&frame)) {
			LOG_WRN("Could not simulate ADC frame %u", frame.seq);
		}
#endif

		// Process while the samples are guaranteed to be fresh. Screens are
		// notified through the measurements update callback, not from here
		if (!measurements_process(&frame)) {
			LOG_WRN("Could not process ADC frame %u", frame.seq);
		}
		if (frame.seq % LOG_SNAPSHOT_EVERY_FRAMES == 0) {
			log_measurements();
		}
  }
}
