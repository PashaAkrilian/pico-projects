#include <cstdint>
#include <cstdio>
#include <cstring>
#include "hardware/adc.h"
#include "hardware/flash.h"
#include "hardware/sync.h"
#include "pico/stdlib.h"

namespace {

constexpr uint32_t MAGIC = 0x50464C31;  // "PFL1"
constexpr uint32_t SECTOR_SIZE = FLASH_SECTOR_SIZE;
constexpr uint32_t NEUM_SECTOR = 4;
constexpr uint32_t NUM_SECTORS = 4;
constexpr uint32_t BASE_OFFSET = PICO_FLASH_SIZE_BYTES - (NUM_SECTORS * SECTOR_SIZE);

struct FlashRecord {
	uint32_t magic;
	uint32_t seq;
	uint32_t boot_count;
	uint32_t raw_adc;
	float temp_c;
};

static_assert(sizeof(FlashRecord) <= FLASH_PAGE_SIZE, "Record must fit in one flash page");

const FlashRecord* slot_ptr(uint32_t slot_index) {
	uint32_t offset = BASE_OFFSET + slot_index * FLASH_PAGE_SIZE;
	return reinterpret_cast<const FlashRecord*>(XIP_BASE + offset);
}

float read_temp_c(uint16_t& raw_out) {
	adc_select_input(4);
	raw_out = adc_read();
	const float conversion_factor = 3.3f / (1 << 12);
	float voltage = raw_out * conversion_factor;
	return 27.0f - (voltage - 0.706f) / 0.001721f;
}

void write_record_safe(uint32_t next_slot, const FlashRecord& rec) {
	uint32_t sector_index = (next_slot * FLASH_PAGE_SIZE) / SECTOR_SIZE;
	uint32_t sector_offset = BASE_OFFSET + sector_index * SECTOR_SIZE;
	uint32_t page_offset = BASE_OFFSET + next_slot * FLASH_PAGE_SIZE;

	uint8_t page_buf[FLASH_PAGE_SIZE];
	std::memset(page_buf, 0xFF, sizeof(page_buf));
	std::memcpy(page_buf, &rec, sizeof(rec));

	uint32_t ints = save_and_disable_interrupts();
	if ((next_slot * FLASH_PAGE_SIZE) % SECTOR_SIZE == 0) {
		flash_range_erase(sector_offset, SECTOR_SIZE);
	}
	flash_range_program(page_offset, page_buf, FLASH_PAGE_SIZE);
	restore_interrupts(ints);

	
	    }
}  // namespace 

int main() {
	stdio_init_all();

	const uint LED_PIN = PICO_DEFAULT_LED_PIN;
	gpio_init(LED_PIN);
	gpio_set_dir(LED_PIN, GPIO_OUT);
	gpio_put(LED_PIN, 0);

	adc_init();
	adc_set_temp_sensor_enabled(true);

	const uint32_t total_slots = (NUM_SECTORS * SECTOR_SIZE) / FLASH_PAGE_SIZE;
	bool found = false;
	uint32_t latest_slot = 0;
	FlashRecord latest{};

	for (uint32_t i = 0; i < total_slots; ++i) {
		const FlashRecord* rec = slot_ptr(i);
		if (rec->magic == MAGIC) {
			if (!found || rec->seq > latest.seq) {
				found = true;
				latest_slot = i;
				latest = *rec;
			}
		}
	}

	uint16_t raw = 0;
	float temp_c = read_temp_c(raw);

	FlashRecord next{};
	next.magic = MAGIC;
	next.seq = found ? (latest.seq + 1) : 1;
	next.boot_count = found ? (latest.boot_count + 1) : 1;
	next.raw_adc = raw;
	next.temp_c = temp_c;

	uint32_t next_slot = found ? ((latest_slot + 1) % total_slots) : 0;
	write_record_safe(next_slot, next);

	sleep_ms(1500);
	printf("\n=== 08 Flash Storage Logger Ready ===\n");
	printf("slot=%lu seq=%lu boot_count=%lu raw=%u temp=%.2f C\n",
		static_cast<unsigned long>(next_slot),
		static_cast<unsigned long>(next.seq),
		static_cast<unsigned long>(next.boot_count),
		next.raw_adc,
		next.temp_c);
	
	while (true) {
		gpio_put(LED_PIN, 1);
		sleep_ms(150);
		gpio_put(LED_PIN, 0);
		sleep_ms(850);
	}
}
