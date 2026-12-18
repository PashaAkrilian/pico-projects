#include "pico/stdlib.h"
#include "hardware/pwm.h"

int main() {
	const uint LED_PIN = PICO_DEFAULT_LED_PIN;
	gpio_set_function(LED_PIN, GPIO_FUNC_PWM);
	
	uint slice_num = pwm_gpio_to_slice_num(LED_PIN);
	uint channel = pwm_gpio_to_channel(LED_PIN);

	pwm_set_wrap(slice_num, 255);
	pwm_set_clkdiv(slice_num, 16.0f);
	pwm_set_enabled(slice_num, true);

	while (true) {
		for (uint16_t level = 0; level <= 255; ++level) {
			pwm_set_chan_level(slice_num, channel, static_cast<uint16_t>(level));
			sleep_ms(6);
		}
	}
}
