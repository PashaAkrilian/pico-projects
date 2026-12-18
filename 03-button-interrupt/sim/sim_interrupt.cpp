// Simulasi native g++ untuk logika interrupt & debounce 200 ms
// Proyek: 03-button-interrupt (GP14 pull-up internal, GPIO_IRQ_EDGE_FALL, toggle LED GP25)
// shortcut: mock single-thread tanpa preempsi ISR/wrap-around timer, upgrade jika uji concurrency ISR

#include <cassert>
#include <cstdint>
#include <cstdio>

namespace {

// --- Mock minimal Pico SDK (sesuai hardware/gpio.h RP2040) ---
using uint = unsigned int;
using absolute_time_t = uint32_t;
using gpio_irq_callback_t = void (*)(uint gpio, uint32_t events);

constexpr uint PICO_DEFAULT_LED_PIN = 25;
constexpr bool GPIO_IN = false;
constexpr bool GPIO_OUT = true;
constexpr uint32_t GPIO_IRQ_EDGE_FALL = 0x4u;
constexpr uint32_t GPIO_IRQ_EDGE_RISE = 0x8u;

struct MockPin {
    bool dir = GPIO_IN;
    bool level = false;
    bool pull_up = false;
    bool irq_enabled = false;
    uint32_t irq_mask = 0;
};

MockPin pins[30]{};
uint32_t sim_now_ms = 0;
gpio_irq_callback_t irq_cb = nullptr;

absolute_time_t get_absolute_time() { return sim_now_ms; }
uint32_t to_ms_since_boot(absolute_time_t t) { return t; }

void gpio_init(uint gpio) { pins[gpio] = MockPin{}; }
void gpio_set_dir(uint gpio, bool out) { pins[gpio].dir = out; }
void gpio_put(uint gpio, bool value) { pins[gpio].level = value; }
void gpio_pull_up(uint gpio) {
    pins[gpio].pull_up = true;
    pins[gpio].level = true;  // idle HIGH saat GP14 tidak menyentuh GND
}
void gpio_set_irq_enabled_with_callback(
    uint gpio, uint32_t events, bool enabled, gpio_irq_callback_t cb) {
    pins[gpio].irq_mask = events;
    pins[gpio].irq_enabled = enabled;
    irq_cb = cb;
}

// --- Logika firmware (identik dengan src/main.cpp) ---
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

void firmware_init() {
    sim_now_ms = 0;
    irq_cb = nullptr;
    led_state = false;
    last_press_ms = 0;

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    gpio_set_irq_enabled_with_callback(
        BUTTON_PIN, GPIO_IRQ_EDGE_FALL, true, &gpio_callback);

    assert(pins[BUTTON_PIN].pull_up && pins[BUTTON_PIN].level == true);
    assert(pins[LED_PIN].dir == GPIO_OUT && pins[LED_PIN].level == false);
}

// --- Driver simulasi & pencetak log ---
void print_header(const char* title) {
    std::printf("\n=== %s ===\n", title);
    std::printf("%-10s | %-15s | %-9s | %-21s | %-10s | %s\n",
                "waktu_ms", "event", "delta_ms", "keputusan", "status_led", "keterangan");
    std::printf("-----------+-----------------+-----------+-----------------------+------------+------------------------\n");
}

void drive_pin(uint32_t t_ms, bool new_level, const char* note, bool log_row = true) {
    sim_now_ms = t_ms;
    bool old_level = pins[BUTTON_PIN].level;
    pins[BUTTON_PIN].level = new_level;

    uint32_t edge = 0;
    const char* event_name = "NO_EDGE";
    if (old_level && !new_level) {
        edge = GPIO_IRQ_EDGE_FALL;
        event_name = "1->0 EDGE_FALL";
    } else if (!old_level && new_level) {
        edge = GPIO_IRQ_EDGE_RISE;
        event_name = "0->1 EDGE_RISE";
    }

    bool prev_led = led_state;
    uint32_t prev_last = last_press_ms;
    uint32_t delta_ms = t_ms - prev_last;

    bool irq_fired = (edge != 0) && pins[BUTTON_PIN].irq_enabled &&
                     (pins[BUTTON_PIN].irq_mask & edge) && (irq_cb != nullptr);
    if (irq_fired) {
        irq_cb(BUTTON_PIN, edge);
    }

    assert(pins[LED_PIN].level == led_state);

    if (!log_row) {
        return;
    }

    const char* verdict = "DIABAIKAN (mask IRQ)";
    if (irq_fired) {
        verdict = (led_state != prev_led) ? "DITERIMA" : "DIABAIKAN (debounce)";
    }

    std::printf("%7u ms | %-15s | %6u ms | %-21s | %-10s | %s\n",
                static_cast<unsigned>(t_ms),
                event_name,
                static_cast<unsigned>(delta_ms),
                verdict,
                led_state ? "1 (ON)" : "0 (OFF)",
                note);
}

}  // namespace

int main() {
    // Skenario 1: Operasi normal setelah boot (t_boot = 1000 ms), pola +5, +20, +150, +250, +600 ms
    firmware_init();
    print_header("Skenario 1: Setelah Boot (t_boot=1000 ms, pola +5/+20/+150/+250/+600 ms)");
    drive_pin(1005, false, "tekan 1 (+5 ms)");
    assert(led_state == true && last_press_ms == 1005);
    drive_pin(1010, true,  "pantulan naik");
    drive_pin(1020, false, "bounce jatuh (+20 ms)");
    assert(led_state == true && last_press_ms == 1005);
    drive_pin(1080, true,  "pantulan naik");
    drive_pin(1150, false, "bounce jatuh (+150 ms)");
    assert(led_state == true && last_press_ms == 1005);
    drive_pin(1200, true,  "kabel dilepas");
    drive_pin(1250, false, "tekan 2 (+250 ms)");
    assert(led_state == false && last_press_ms == 1250);
    drive_pin(1400, true,  "kabel dilepas");
    drive_pin(1600, false, "tekan 3 (+600 ms)");
    assert(led_state == true && last_press_ms == 1600);

    // Skenario 2: Timestamp mentah sejak boot t=0 ms (5, 20, 150, 250, 600 ms)
    firmware_init();
    print_header("Skenario 2: Sejak Boot t=0 ms (5, 20, 150, 250, 600 ms)");
    drive_pin(5,   false, "terblokir boot window (<200 ms)");
    assert(led_state == false && last_press_ms == 0);
    drive_pin(10,  true,  "", false);
    drive_pin(20,  false, "terblokir boot window (<200 ms)");
    assert(led_state == false && last_press_ms == 0);
    drive_pin(50,  true,  "", false);
    drive_pin(150, false, "terblokir boot window (<200 ms)");
    assert(led_state == false && last_press_ms == 0);
    drive_pin(200, true,  "", false);
    drive_pin(250, false, "tekan pertama yang diterima");
    assert(led_state == true && last_press_ms == 250);
    drive_pin(400, true,  "", false);
    drive_pin(600, false, "tekan kedua yang diterima");
    assert(led_state == false && last_press_ms == 600);

    std::printf("\nSemua assert simulasi LULUS.\n");
    return 0;
}
