#include <cstdio>
#include "hardware/adc.h"
#include "hardware/watchdog.h"
#include "pico/stdlib.h"

namespace {
float read_temp_c(uint16_t& raw_out) {
	adc_select_input(4);
	raw_out = adc_read();
	const float conversion_factor = 3.3f / (1 << 12);
	float voltage = raw_out * conversion_factor;
	return 27.0f - (voltage - 0.706f) / 0.001721f;
}

} // namespace 

int main() {
	stdio_init_all();

	const uint LED_PIN = PICO_DEFAULT_LED_PIN;
	gpio_init(LED_PIN);
	gpio_set_dir(LED_PIN, GPIO_OUT);
	gpio_put(LED_PIN, 0);

	adc_init();
	adc_set_temp_sensor_enabled(true);

	bool wd_reboot = watchdog_caused_reboot();

	sleep_ms(1500);
	printf("\n=== 07 Watchdog Logger Ready ===\n");
    	printf("BOOT caused_by_watchdog=%s\n", wd_reboot ? "YES" : "NO");
    	printf("Type H to force watchdog reset, or wait for auto-test.\n");
	
	watchdog_enable(4000, true);

	uint32_t tick = 0;
	bool led_state = false;
	bool simulate_hang = false;

	while (true) {
		int ch = getchar_timeout_us(0);
		if (ch == 'H' || ch == 'h') {
			simulate_hang = true;
			printf("SIMULATE HANG triggered! Stopping watchdog_update()....\n");
		}

		if (!simulate_hang) {
			watchdog_update();
			led_state = !led_state;
			gpio_put(LED_PIN, led_state ? 1 : 0);

			uint16_t raw = 0;
			float temp_c = read_temp_c(raw);
			printf("tick=%lu raw=%u temp=%.2f C wd=OK\n", 
				static_cast<unsigned long>(tick), raw, temp_c);
			
			if (tick == 8) {
				printf("Auto hang test at tick 8...\n");
				simulate_hang = true;
			}
			++tick;
			sleep_ms(1000);
		} else {
			gpio_put(LED_PIN, 1);
			sleep_ms(200);
		}
	}
}
