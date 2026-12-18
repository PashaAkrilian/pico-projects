#include <cstdio>
#include "pico/stdlib.h"
#include "hardware/adc.h"

int main() {
	stdio_init_all();
	sleep_ms(2000);

	adc_init();
	adc_set_temp_sensor_enabled(true);
	adc_select_input(4);

	const float conversion_factor = 3.3f / (1 << 12);

	while (true) {
		uint16_t raw = adc_read();
		float voltage = raw * conversion_factor;
		float temp_c = 27.0f - (voltage - 0.706f) / 0.001721f;

		printf("raw=%u, temp=%.2f C\n", raw, temp_c);
        sleep_ms(2000);
    }
}
