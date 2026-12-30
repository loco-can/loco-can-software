/*
 * Loco-CAN WIFI module
 *
 * @author: Thomas H Winkler
 * @copyright: 2026
 * @lizence: GG0
 *
 * ESP32 wireless CAN bridge. Two boards pair with ESP-NOW and copy
 * CAN frames between isolated bus segments when no physical cable
 * joins them.
 */

#pragma once

#ifndef MODULE_WIFI_CONFIG_H
#define MODULE_WIFI_CONFIG_H

/* 8-bit type: bit7 wireless, bits6-4 group, bits3-0 type (doc/SETTINGS.md). */
#define MODULE_TYPE TYPE_WIFI


#if defined(WIFI_HARDWARE_VERSION) && LOCO_VERSION_IS(WIFI_HARDWARE_VERSION, 2, 0)

	// ======================================
	// ESP32-WROOM-32
	// ======================================
	#define MODULE_ARCH_ESP32

	#define PLATFORM_ANALOG_RESOLUTION 4096
	#define ANALOGSWITCH_MAX_POS 8

	#define CAN_RX 16
	#define CAN_TX 17
	#define CAN_STATUS_LED 2
	#define CAN_MAX_FILTER 16
	#define CAN_BUFFER_SIZE 16

	#define WIFI_NOW_CHANNEL 1
	#define WIFI_NOW_HELLO_MS 500
	#define WIFI_NOW_PEER_TIMEOUT_MS 2000
	#define WIFI_NOW_CABLE_TIMEOUT_MS 750
	#define WIFI_NOW_QUEUE 16
	#define WIFI_RECENT_MAX 24

#elif defined(WIFI_HARDWARE_VERSION) && LOCO_VERSION_IS(WIFI_HARDWARE_VERSION, 3, 0)

	// ======================================
	// BASIC SETTINGS
	// ======================================
	#define MODULE_ARCH_ESP32

	#define PLATFORM_ANALOG_RESOLUTION 4096
	#define ANALOGSWITCH_MAX_POS 8

	#define CAN_RX 17
	#define CAN_TX 18
	#define CAN_STATUS_LED 46
	#define CAN_MAX_FILTER 16
	#define CAN_BUFFER_SIZE 16

	// ======================================
	// INCLUDED FUNCTIONS
	// ======================================

	#define WIFI_NOW_CHANNEL 1
	#define WIFI_NOW_HELLO_MS 500
	#define WIFI_NOW_PEER_TIMEOUT_MS 2000
	#define WIFI_NOW_CABLE_TIMEOUT_MS 750
	#define WIFI_NOW_QUEUE 16
	#define WIFI_RECENT_MAX 24

#elif defined(WIFI_HARDWARE_VERSION)
	#error "Set custom_hardware_version to a supported board revision in platformio.ini"
#endif

#if defined(WIFI_HARDWARE_VERSION)
#include "main.h"
#endif

#endif
