#include <cstdint>
#include <cstdio>
#include "hardware/adc.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"

namespace {

constexpr uint32_t CMD_BLINK_FAST = 1;
constexpr uint32_t CMD_BLINK_SLOW = 2;

void core1_entry() {
	const uint led_pin = PICO_DEFAULT_LED_PIN;
	gpio_init(led_pin);
	gpio_set_dir(led_pin, GPIO_OUT);

	uint32_t delay_ms = 500;

	while (true) {
		if (multicore_fifo_rvalid()) {
			uint32_t cmd = multicore_fifo_pop_blocking();
			if (cmd == CMD_BLINK_FAST) {
				delay_ms = 120;
			} else if (cmd == CMD_BLINK_SLOW) {
				delay_ms = 600;
			}
		}

		gpio_put(led_pin, 1);
		sleep_ms(delay_ms);
		gpio_put(led_pin, 0);
		sleep_ms(delay_ms);
	}
}

} // namespace 

int main() {
	stdio_init_all();
	for (int i = 0; i < 30 && !stdio_usb_connected(); ++i) {
		sleep_ms(100);
	}

	adc_init();
	adc_set_temp_sensor_enabled(true);
	adc_select_input(4);

	multicore_launch_core1(core1_entry);

	const float conversion_factor = 3.3f / (1 << 12);
	uint32_t seq = 0;

	while (true) {
		uint16_t raw = adc_read();
		float voltage = raw * conversion_factor;
		float temp_c = 27.0f - (voltage - 0.706f) / 0.001721f;

		uint32_t cmd = (temp_c > 35.0f) ? CMD_BLINK_FAST : CMD_BLINK_SLOW;
		multicore_fifo_push_blocking(cmd);

		printf("core0 seq=%lu raw=%u temp=%.2f C mode=%s\n",
			static_cast<unsigned long>(seq++),
			raw,
			temp_c,
			(cmd == CMD_BLINK_FAST) ? "FAST" : "SLOW");
		sleep_ms(1000);
	}
}

