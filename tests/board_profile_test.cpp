#include "boards/board_profile.h"

#include <assert.h>

using namespace osboard;

static void check_sensor_pins(ProfileId id, uint8_t count, uint8_t sn1,
	uint8_t sn2, uint8_t sn3, uint8_t sn4) {
	select(id);
	assert(active().sensor_count == count);
	assert(active().pins.sensors[0] == sn1);
	assert(active().pins.sensors[1] == sn2);
	assert(active().pins.sensors[2] == sn3);
	assert(active().pins.sensors[3] == sn4);
}

int main() {
	select(PROFILE_UNKNOWN);
	assert(active().sensor_count == 0);
	assert(active().pins.rf_tx == UNUSED_PIN);
	assert(active().direct_zone_pins[0] == UNUSED_PIN);
	assert(active().direct_zone_pins[1] == UNUSED_PIN);
	assert(!has(CAP_ETHERNET));

	check_sensor_pins(PROFILE_OS_30, 2, 12, 13, UNUSED_PIN, UNUSED_PIN);
	assert(active().pins.buttons[0] == IO_EXPANDER_PIN_BASE + 1);
	assert(active().pins.buttons[1] == 0);
	assert(active().pins.rf_rx == 14);
	assert(active().pins.rf_tx == 16);
	assert(active().pins.boost == IO_EXPANDER_PIN_BASE + 6);
	assert(!has(CAP_ETHERNET));

	check_sensor_pins(PROFILE_OS_31, 2, IO_EXPANDER_PIN_BASE + 8,
		IO_EXPANDER_PIN_BASE + 9, UNUSED_PIN, UNUSED_PIN);
	assert(active().pins.buttons[0] == IO_EXPANDER_PIN_BASE + 10);
	assert(active().pins.io_expander_interrupt == 12);
	assert(active().pins.latch_common == IO_EXPANDER_PIN_BASE + 15);
	assert(!has(CAP_ETHERNET));

	check_sensor_pins(PROFILE_OS_32_33, 2, 3, 10, UNUSED_PIN, UNUSED_PIN);
	assert(active().pins.buttons[0] == 2);
	assert(active().pins.rf_tx == 15);
	assert(active().pins.latch_common_anode == IO_EXPANDER_PIN_BASE + 8);
	assert(active().pins.latch_common_cathode == IO_EXPANDER_PIN_BASE + 15);
	assert(has(CAP_ETHERNET));

	check_sensor_pins(PROFILE_OS_34, 4, 3, 10,
		IO_EXPANDER_PIN_BASE + 10, IO_EXPANDER_PIN_BASE + 11);
	assert(has(CAP_ETHERNET));

	check_sensor_pins(PROFILE_OS_40, 4,
#if defined(OS4_ESP32C5)
		0, 1, 6, 7);
	assert(active().pins.sensor_pullups[0] == UNUSED_PIN);
	assert(active().pins.sensor_pullups[1] == UNUSED_PIN);
	assert(active().pins.sensor_pullups[2] == UNUSED_PIN);
	assert(active().pins.sensor_pullups[3] == UNUSED_PIN);
#else
		1, 2, 3, 6);
	assert(active().pins.sensor_pullups[0] == 4);
	assert(active().pins.sensor_pullups[1] == 16);
	assert(active().pins.sensor_pullups[2] == 17);
	assert(active().pins.sensor_pullups[3] == 5);
#endif
#if defined(OS4_ESP32C5)
	assert(active().pins.buttons[0] == 8);
	assert(active().pins.buttons[1] == 26);
	assert(active().pins.buttons[2] == 25);
	assert(active().pins.system_led == 27);
	assert(active().station_logic.invert_onboard_outputs);
	assert(active().station_logic.invert_main_outputs);
	assert(active().station_logic.invert_expansion_outputs);
	assert(active().pins.rf_tx == UNUSED_PIN);
	assert(active().direct_zone_pins[0] == 23);
	assert(active().direct_zone_pins[1] == 24);
	assert(!has(CAP_ETHERNET));
	assert(has(CAP_WIFI_ROAMING));
	assert(has(CAP_RGB_SYSTEM_LED));
	assert(OS40_PINOUT.current_sense == UNUSED_PIN);
	assert(OS40_PINOUT.external_flash_cs == UNUSED_PIN);
	assert(OS40_PINOUT.ethernet_irq == UNUSED_PIN);
	assert(OS40_PINOUT.ethernet_reset == UNUSED_PIN);
	assert(OS40_PINOUT.ethernet_cs == UNUSED_PIN);
	assert(OS40_PINOUT.spi_mosi == 8);
	assert(OS40_PINOUT.spi_miso == 9);
	assert(OS40_PINOUT.spi_clock == 10);
	assert(OS40_PINOUT.i2c_sda == 2);
	assert(OS40_PINOUT.i2c_scl == 3);
#else
	assert(active().pins.buttons[0] == IO_EXPANDER_PIN_BASE + 8);
	assert(active().pins.buttons[1] == 9);
	assert(active().pins.buttons[2] == IO_EXPANDER_PIN_BASE + 9);
	assert(active().pins.system_led == UNUSED_PIN);
	assert(!active().station_logic.invert_onboard_outputs);
	assert(!active().station_logic.invert_main_outputs);
	assert(!active().station_logic.invert_expansion_outputs);
	assert(active().pins.rf_tx == 7);
	assert(active().direct_zone_pins[0] == UNUSED_PIN);
	assert(active().direct_zone_pins[1] == UNUSED_PIN);
	assert(active().pins.boost == IO_EXPANDER_PIN_BASE + 13);
	assert(active().pins.boost_enable == IO_EXPANDER_PIN_BASE + 14);
	assert(has(CAP_ETHERNET));
	assert(has(CAP_WIFI_ROAMING));
	assert(!has(CAP_RGB_SYSTEM_LED));
	assert(OS40_PINOUT.current_sense == 0);
	assert(OS40_PINOUT.external_flash_cs == 8);
	assert(OS40_PINOUT.ethernet_cs == 18);
	assert(OS40_PINOUT.i2c_scl == 22);
	assert(OS40_PINOUT.i2c_sda == 23);
#endif

	check_sensor_pins(PROFILE_OSPI_BOARD, 2, 14, 23, UNUSED_PIN, UNUSED_PIN);
	assert(active().pins.sensor_pullups[0] == UNUSED_PIN);
	assert(active().pins.buttons[0] == 24);
	assert(active().pins.rf_tx == 15);
	assert(OSPI_SHIFT_LATCH_PIN == 22);
	assert(OSPI_SHIFT_DATA_PIN == 27);
	assert(OSPI_SHIFT_DATA_ALT_PIN == 21);
	assert(OSPI_SHIFT_CLOCK_PIN == 4);
	assert(OSPI_SHIFT_OUTPUT_ENABLE_PIN == 17);

	check_sensor_pins(PROFILE_DEMO_BOARD, 2, 0, 0, 0, 0);
	assert(active().pins.rf_tx == 0);

	return 0;
}
