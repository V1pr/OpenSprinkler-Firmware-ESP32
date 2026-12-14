#include "hardware_detection.h"

namespace osboard {
namespace {

#define OS4_C5_DRIVER_ALLOWED_PCF8574 1
#define OS4_C5_DRIVER_ALLOWED_PCA9555 1
#define OS4_C5_DRIVER_ALLOWED_IMPL(driver) OS4_C5_DRIVER_ALLOWED_##driver
#define OS4_C5_DRIVER_ALLOWED(driver) OS4_C5_DRIVER_ALLOWED_IMPL(driver)

#if !OS4_C5_DRIVER_ALLOWED(OS4_C5_MAIN_IO_DRIVER)
#error OS4_C5_MAIN_IO_DRIVER must be PCF8574 or PCA9555
#endif

#define OS4_C5_DRIVER_KIND_PCF8574 DRIVER_PCF8574
#define OS4_C5_DRIVER_KIND_PCA9555 DRIVER_PCA9555
#define OS4_C5_DRIVER_KIND_IMPL(driver) OS4_C5_DRIVER_KIND_##driver
#define OS4_C5_DRIVER_KIND(driver) OS4_C5_DRIVER_KIND_IMPL(driver)

constexpr DriverKind c5_main_io_driver_kind =
	OS4_C5_DRIVER_KIND(OS4_C5_MAIN_IO_DRIVER);

#undef OS4_C5_DRIVER_KIND
#undef OS4_C5_DRIVER_KIND_IMPL
#undef OS4_C5_DRIVER_KIND_PCA9555
#undef OS4_C5_DRIVER_KIND_PCF8574
#undef OS4_C5_DRIVER_ALLOWED
#undef OS4_C5_DRIVER_ALLOWED_IMPL
#undef OS4_C5_DRIVER_ALLOWED_PCA9555
#undef OS4_C5_DRIVER_ALLOWED_PCF8574

void detect_driver(HardwareDetection& result, I2cProbe probe_i2c) {
	if (probe_i2c(AC_DRIVER_ADDRESS)) {
		result.power_type = POWER_AC;
		result.driver_address = AC_DRIVER_ADDRESS;
	} else if (probe_i2c(DC_DRIVER_ADDRESS)) {
		result.power_type = POWER_DC;
		result.driver_address = DC_DRIVER_ADDRESS;
	} else if (probe_i2c(LATCH_DRIVER_ADDRESS)) {
		result.power_type = POWER_LATCH;
		result.driver_address = LATCH_DRIVER_ADDRESS;
	}
}

} // namespace

HardwareDetection detect_hardware(I2cProbe probe_i2c, Revision1Probe probe_revision1) {
	HardwareDetection result = {
		0,
		POWER_UNKNOWN,
		PROFILE_UNKNOWN,
		DRIVER_PCA9555,
		AC_DRIVER_ADDRESS,
		false,
		false,
	};

	if (probe_i2c(MAIN_IO_EXPANDER_ADDRESS)) {
		result.profile = PROFILE_OS_30;
		result.driver_kind = DRIVER_PCF8574;
		result.separate_main_io = true;
		detect_driver(result, probe_i2c);
		return result;
	}

	if (probe_revision1()) {
		result.revision = 1;
		result.profile = PROFILE_OS_31;
		detect_driver(result, probe_i2c);
		return result;
	}

	const bool has_revision4_eeprom = probe_i2c(EEPROM_ADDRESS + 2);
	const bool has_ch224_primary = probe_i2c(CH224_ADDRESS);
	const bool has_ch224_secondary = probe_i2c(CH224_ADDRESS + 1);
	if (has_revision4_eeprom || (has_ch224_primary && has_ch224_secondary)) {
		result.revision = 4;
		result.profile = PROFILE_OS_34;
		result.power_type = (has_ch224_primary && has_ch224_secondary) ? POWER_DC : POWER_AC;
		result.initialize_usb_pd = result.power_type == POWER_DC;
		return result;
	}

	result.revision = probe_i2c(EEPROM_ADDRESS) ? 3 : 2;
	result.profile = PROFILE_OS_32_33;
	detect_driver(result, probe_i2c);
	return result;
}

HardwareDetection detect_os4_hardware(I2cProbe probe_i2c) {
	const bool has_ch224_primary = probe_i2c(CH224_ADDRESS);
	const bool has_ch224_secondary = probe_i2c(CH224_ADDRESS + 1);
	const bool is_dc = has_ch224_primary && has_ch224_secondary;
#if defined(OS4_ESP32C5) && \
	defined(OS4_C5_MAIN_IO_DRIVER)
	const DriverKind driver_kind = c5_main_io_driver_kind;
#else
	const DriverKind driver_kind = DRIVER_PCA9555;
#endif
	return {
		0,
		is_dc ? POWER_DC : POWER_AC,
		PROFILE_OS_40,
		driver_kind,
		MAIN_IO_EXPANDER_ADDRESS,
		false,
		is_dc,
	};
}

} // namespace osboard
