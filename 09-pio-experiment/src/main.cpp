#include <cstdio>
#include "hardware/pio.h"
#include "pico/stdlib.h"
#include "blink.pio.h"

int main() {
	stdio_init_all();
	for (int i = 0; i < 30 && !stdio_usb_connected(); ++i) {
		sleep_ms(100);
	}

	PIO pio = pio0;
	uint sm = pio_claim_unused_sm(pio, true);
	uint offset = pio_add_program(pio, &led_blink_program);

	const uint led_pin = PICO_DEFAULT_LED_PIN;
	pio_gpio_init(pio, led_pin);
	pio_sm_set_consecutive_pindirs(pio, sm, led_pin, 1, true);

	pio_sm_config c = led_blink_program_get_default_config(offset);
	sm_config_set_set_pins(&c, led_pin, 1);
	sm_config_set_clkdiv(&c, 125000.0f);

	pio_sm_init(pio, sm, offset, &c);
	pio_sm_set_enabled(pio, sm, true);

	// Kirim periode delay ke TX FIFO state machine 
	pio_sm_put_blocking(pio, sm, 500);
	printf("09-pio-experiment running on pio0 sm=%u pin=%u\n", sm, led_pin);

	while (true) {
		tight_loop_contents();
	}
}
