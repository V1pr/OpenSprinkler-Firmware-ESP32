/*
*
* Ugly, old style header file for extra board definitions.
*
*/


#pragma once

#ifndef BOARD_EXTRA_DEFS_H
#define BOARD_EXTRA_DEFS_H

#define MDNS_NAME "opensprinkler" // mDNS name for OS controler

// Rotary Encoder instead of buttons - not used for now, testing/development
//#define USE_ROTARY_ENCODER
#define ROTARY_ENCODER_A_PIN 9 // must be interrupt capable PIN!
#define ROTARY_ENCODER_B_PIN 10
#define ROTARY_ENCODER_BUTTON_PIN 26 // this should be same, BUTTON_2, default 33

//#define BOOT_MENU_V2

#define ESP32_FS_BLOCK_SIZE	4096
// for testing only - factory reset should do it anyway
#define ESP32_FORMAT_FS_IF_FAILED true
#define ESP32_FS_PARTITION_LABEL "spiffs"

// RGB system LED brightness in percent; can be overridden by a build flag.
#ifndef RGB_SYSTEM_LED_BRIGHTNESS
#define RGB_SYSTEM_LED_BRIGHTNESS 20
#endif

#if RGB_SYSTEM_LED_BRIGHTNESS < 0 || RGB_SYSTEM_LED_BRIGHTNESS > 100
#error RGB_SYSTEM_LED_BRIGHTNESS must be between 0 and 100
#endif

// C5 main I/O expander: select PCF8574 or PCA9555.
#ifndef OS4_C5_MAIN_IO_DRIVER
#define OS4_C5_MAIN_IO_DRIVER PCA9555
#endif

#endif
