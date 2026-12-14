#pragma once

#include <stdint.h>

namespace osboard {

struct Os4Pinout {
	uint8_t current_sense;
	uint8_t external_flash_cs;
	uint8_t ethernet_irq;
	uint8_t ethernet_reset;
	uint8_t ethernet_cs;
	uint8_t spi_mosi;
	uint8_t spi_miso;
	uint8_t spi_clock;
	uint8_t i2c_scl;
	uint8_t i2c_sda;
};

constexpr uint8_t OS40_PIN_UNUSED = 255;

#if defined(OS4_ESP32C5)
constexpr Os4Pinout OS40_PINOUT = {
	OS40_PIN_UNUSED, OS40_PIN_UNUSED,
	OS40_PIN_UNUSED, OS40_PIN_UNUSED, OS40_PIN_UNUSED,
	8, 9, 10,
	3, 2
};
#else
constexpr Os4Pinout OS40_PINOUT = {
	0, 8,
	10, 11, 18,
	19, 20, 21,
	22, 23
};
#endif

} // namespace osboard
