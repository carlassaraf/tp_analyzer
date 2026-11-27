#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/display.h>
#include <zephyr/logging/log.h>

#include "app.h"
#include "adc_stream.h"

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
	if (!app_run()) {
		LOG_ERR("App failed to run");
		while(1) { k_msleep(1000); }
	}

	while (1) {
		k_msleep(1000);
	}

	return 0;
}
