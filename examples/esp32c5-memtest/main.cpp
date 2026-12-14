#include <Arduino.h>
#include <Wire.h>
#include <esp_heap_caps.h>

namespace {

constexpr int I2C_SDA_PIN = SDA;
constexpr int I2C_SCL_PIN = SCL;

void print_memory(const char *label) {
	Serial.printf(
		"%s: PSRAM found=%s, free heap=%u, free PSRAM=%u, free internal=%u\n",
		label,
		psramFound() ? "yes" : "no",
		static_cast<unsigned>(ESP.getFreeHeap()),
		static_cast<unsigned>(ESP.getFreePsram()),
		static_cast<unsigned>(heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)));
}

} // namespace

void setup() {
	Serial.begin(115200);
	delay(500);

	Serial.println("ESP32-C5 memory test starting");
	print_memory("Startup");
	Serial.flush();

	Serial.printf("Calling Wire.begin with SDA=%d, SCL=%d\n", I2C_SDA_PIN, I2C_SCL_PIN);
	Serial.flush();
	const bool wire_started = Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
	Serial.printf("Wire.begin: %s\n", wire_started ? "success" : "failed");
	print_memory("After Wire.begin");
	Serial.flush();
}

void loop() {
	delay(5000);
	print_memory("Runtime");
}
