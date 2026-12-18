#include <algorithm>
#include <cctype>
#include <cstdio>
#include <string>
#include "hardware/adc.h"
#include "pico/stdlib.h"

namespace {

std::string to_upper_trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    std::string out = s.substr(start, end - start);
    for (char& c : out) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return out;
}

float read_temp_c(uint16_t& raw_out) {
    adc_select_input(4);
    raw_out = adc_read();
    const float conversion_factor = 3.3f / (1 << 12);
    float voltage = raw_out * conversion_factor;
    return 27.0f - (voltage - 0.706f) / 0.001721f;
}

}  // namespace

int main() {
    stdio_init_all();

    const uint LED_PIN = PICO_DEFAULT_LED_PIN;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    bool led_state = false;
    gpio_put(LED_PIN, 0);

    adc_init();
    adc_set_temp_sensor_enabled(true);

    sleep_ms(1500);
    printf("\n=== Pico USB CLI Ready ===\n");
    printf("Commands: LED ON | LED OFF | TEMP | INFO | HELP\n");

    std::string line;
    while (true) {
        int ch = getchar_timeout_us(50000);
        if (ch == PICO_ERROR_TIMEOUT) {
            continue;
        }

        if (ch == '\r' || ch == '\n') {
            if (!line.empty()) {
                std::string cmd = to_upper_trim(line);
                line.clear();

                if (cmd == "LED ON") {
                    led_state = true;
                    gpio_put(LED_PIN, 1);
                    printf("OK LED=ON\n");
                } else if (cmd == "LED OFF") {
                    led_state = false;
                    gpio_put(LED_PIN, 0);
                    printf("OK LED=OFF\n");
                } else if (cmd == "TEMP") {
                    uint16_t raw = 0;
                    float temp_c = read_temp_c(raw);
                    printf("TEMP raw=%u, temp=%.2f C\n", raw, temp_c);
                } else if (cmd == "INFO") {
                    uint16_t raw = 0;
                    float temp_c = read_temp_c(raw);
                    printf("INFO board=pico, led=%s, raw=%u, temp=%.2f C\n",
                           led_state ? "ON" : "OFF", raw, temp_c);
                } else if (cmd == "HELP") {
                    printf("Commands: LED ON | LED OFF | TEMP | INFO | HELP\n");
                } else {
                    printf("ERR unknown command: %s\n", cmd.c_str());
                }
            }
        } else if (ch == 8 || ch == 127) {
            if (!line.empty()) {
                line.pop_back();
            }
        } else if (line.size() < 128) {
            line.push_back(static_cast<char>(ch));
        }
    }
}
