#include "pico/stdlib.h"
#include "hardware/gpio.h"

namespace {
constexpr uint LED_PIN = PICO_DEFAULT_LED_PIN;
constexpr uint BUTTON_PIN = 14;
constexpr uint32_t DEBOUNCE_MS = 200;

volatile bool led_state = false;
volatile uint32_t last_press_ms = 0;

void gpio_callback(uint gpio, uint32_t events) {
    if (gpio == BUTTON_PIN && (events & GPIO_IRQ_EDGE_FALL)) {
        uint32_t now = to_ms_since_boot(get_absolute_time());
        if (now - last_press_ms >= DEBOUNCE_MS) {
            last_press_ms = now;
            led_state = !led_state;
            gpio_put(LED_PIN, led_state);
        }
    }
}
}

int main() {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    gpio_set_irq_enabled_with_callback(
        BUTTON_PIN, GPIO_IRQ_EDGE_FALL, true, &gpio_callback);

    while (true) {
        tight_loop_contents();
    }
}
