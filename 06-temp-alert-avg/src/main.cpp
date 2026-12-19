#include <array>
#include <cstdio>
#include "hardware/adc.h"
#include "pico/stdlib.h"

namespace {

constexpr size_t WINDOW_SIZE = 32;
constexpr float ALERT_TEMP_C = 32.0f;
constexpr float TEMP_OFFSET_C = 0.0f;

float raw_to_temp_c(float raw_avg) {
	const float conversion_factor = 3.3f / (1 << 12);
	float voltage = raw_avg * conversion_factor;
	return (27.0f - (voltage - 0.706f) / 0.001721f) + TEMP_OFFSET_C;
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
	adc_select_input(4);

	std::array<uint16_t, WINDOW_SIZE> samples{};
	size_t idx = 0;
	size_t count = 0;
	uint32_t sum = 0;

	sleep_ms(1500);
	printf("\n=== 06 Temp Alert + Moving Average Ready ===\n");

	absolute_time_t last_log = get_absolute_time();
	bool led_state = false;

	while (true) {
		uint16_t raw = adc_read();

		if (count == WINDOW_SIZE) {
			sum -= samples[idx];
		} else {
			++count;
		}
		samples[idx] = raw;
		sum += raw;
		idx = (idx + 1) % WINDOW_SIZE;

		float raw_avg = static_cast<float>(sum) / static_cast<float>(count);
		float temp_c = raw_to_temp_c(raw_avg);
		bool alert = temp_c >= ALERT_TEMP_C;

		if (alert) {
			led_state = !led_state;
			gpio_put(LED_PIN, led_state ? 1 : 0);
			sleep_ms(150);
		} else {
			gpio_put(LED_PIN, 0);
			led_state = false;
			sleep_ms(250);
		} 

		if (absolute_time_diff_us(last_log, get_absolute_time()) >= 1000000) { 
			last_log = get_absolute_time();
			printf("raw=%u avg=%.2f temp=%.2f C alert=%s\n",
				raw, raw_avg, temp_c, alert ? "YES" : "NO");
		}
	}
}
