/*
 * Loco-CAN
 * 
 * @author: 
 * @copyright: 
 * @lizence: GG0
 *
 * Version 3.x
 */

 /* *************************************************
 * module definition and board settings
 */

#pragma once


/* ******************************************
 * PlatformIO selects the hardware revision
 */

#if LOCO_VERSION_MAJOR(EXAMPLE_HARDWARE_VERSION) == 2

	// ======================================
	// BASIC SETTINGS
	// ======================================
	#define MODULE_PLATFORM_ATMEGA
	#define PLATFORM_ANALOG_RESOLUTION 1024

	#define CAN_SS 10
	#define CAN_INT 2
	#define CAN_STATUS_LED 5
	#define CAN_MAX_FILTER 8
	#define CAN_BUFFER_SIZE 8

	// ======================================
	// INCLUDED FUNCTIONS
	// ======================================

	// FUNCTION PARAMETERS




	#include "../function/controller/main.h"	// pot input



/*
 * ESP32S3 based version
 * not yet implemented, only for debugging use
 */
#elif LOCO_VERSION_MAJOR(EXAMPLE_HARDWARE_VERSION) == 3

	#define MODULE_PLATFORM_ESP32
	#define PLATFORM_ANALOG_RESOLUTION 2048


	// CAN ports
	#define CAN_RX 17
	#define CAN_TX 18
	#define CAN_STATUS_LED 46
	#define CAN_MAX_FILTER 16
	#define CAN_BUFFER_SIZE 16


	// ======================================
	// INCLUDED FUNCTIONS
	// ======================================

	// FUNCTION PARAMETERS




	#include "../function/controller/main.h"	// pot input

#endif
