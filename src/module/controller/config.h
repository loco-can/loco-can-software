/*
 * Loco-CAN
 * 
 * @author: Thomas H Winkler
 * @copyright: 2018-2025
 * @lizence: GG0
 *
 * Version 2.x
 */

 /* *************************************************
 * module definition and
 * controller board settings
 */
#pragma once

#ifndef MODULE_CONTROLLER_CONFIG_H
#define MODULE_CONTROLLER_CONFIG_H

/* 8-bit type: bit7 wireless, bits6-4 group, bits3-0 type (doc/SETTINGS.md). */
#define MODULE_TYPE TYPE_CONTROLLER

#define CONTROLLER_LEVER_SINGLE 0
#define CONTROLLER_LEVER_DUAL 1
#define CONTROLLER_LEVER_POWER 2


/* ******************************************
 * controller status definition
 OFF
  mains off, listening to bus for heartbeat
  no bus: red flashing
  bus active: green flashing
  other heartbeat received: red light

STANDBY
  no loco received: red blinking
  mains on, no direction: yellow blinking

ON
  mains on, no direction, motor on/started: yellow light

READY
  mains on, direction selected: green light blinking

MOVING
  on and train is moving: green light

SETUP
  set locomotive parameters

ERROR
  system error red fast blinking
*/


/* ******************************************
 * Status changes
OFF
  -> standby
     CONTROLLER: mains on
       AND
     BUS: no heartbeat received for 5x heartbeat timeout
  -> setup
     CONTROLLER: mains on
       AND
     CONTROLLER: horn low OR horn high
       AND
     BUS: not moving

STANDBY
  -> off
     CONTROLLER: mains off
       OR
     BUS: system error
       OR
     CONTROLLER: emergency break
  -> on
     CONTROLLER: motor on

ON
  -> standby
     CONTROLLER: motor off
  -> off
     BUS: system error
       OR
     CONTROLLER: emergency break
  -> ready
     CONTROLLER: select direction

READY
  -> moving
     BUS: moving
  -> on
     CONTROLLER: direction off
       AND
     BUS: not moving
  -> off
     BUS: system error
       OR
     CONTROLLER: emergency break

SETUP
  -> off
     CONTROLLER: mains off
*/


/* ******************************************
 * The module version is set in the platformio.ini file
 */

// #pragma message "module controller config.h"

#if defined(CONTROLLER_MODULE_VERSION) && LOCO_VERSION_IS(CONTROLLER_MODULE_VERSION, 1, 0)

	// ======================================
	// BASIC SETTINGS
	// ======================================
	#define MODULE_ARCH_AVR

	#define PLATFORM_ANALOG_RESOLUTION 1024
	#define ANALOGSWITCH_MAX_POS 8

	#define CAN_SS 10
	#define CAN_INT 2
	#define CAN_STATUS_LED 5
	#define CAN_MAX_FILTER 8
	#define CAN_BUFFER_SIZE 8

	// ======================================
	// INCLUDED FUNCTIONS
	// ======================================

	// FUNCTION PARAMETERS
	#define CONTROLLER_MAINS_PORT A1
	#define CONTROLLER_DIR_PORT A2
	// #define CONTROLLER_HORN_PORT 5
	// #define CONTROLLER_HORN2_PORT 9
	#define CONTROLLER_LIGHT_PORT A3
	// #define CONTROLLER_LIGHT2_PORT A2

	#define ANALOGSWITCH_MAX_POS 8

	// status display method
	#define CONTROLLER_STATUS_MODE LED

	#if CONTROLLER_STATUS_MODE == LED
		#define CONTROLLER_STATUS_RED_PORT 6
		#define CONTROLLER_STATUS_GREEN_PORT 7
	#elif CONTROLLER_STATUS_MODE == OLED
		// supported OLED displays
	#endif

	// FUNCTION SWITCH
	// #define CONTROLLER_INSTRUMENT_LIGHT_PORT 4

	// FUNCTION GAUGE
	// #define CONTROLLER_BATTERY_VOLTAGE_PORT 6
	// #define CONTROLLER_MOTOR_VOLTAGE_PORT 7
	// #define CONTROLLER_CURRENT_PORT 8

	#define CONTROLLER_DRIVE_MODE CONTROLLER_LEVER_SINGLE
	#define CONTROLLER_DRIVE_PORT A0
	// #define CONTROLLER_BREAK_PORT A1
	// #define CONTROLLER_POWER_PORT A2


/*
 * CONTROLLER ADAPTER with universal module V2.0
 * (has wrong ICP pinout)
 */
#elif defined(CONTROLLER_MODULE_VERSION) && LOCO_VERSION_IS(CONTROLLER_MODULE_VERSION, 2, 0)

	// ======================================
	// BASIC SETTINGS
	// ======================================
	#define MODULE_ARCH_AVR

	#define PLATFORM_ANALOG_RESOLUTION 1024
	#define ANALOGSWITCH_MAX_POS 8

	#define CAN_SS 10
	#define CAN_INT 2
	#define CAN_STATUS_LED 5
	#define CAN_MAX_FILTER 8
	#define CAN_BUFFER_SIZE 8

	// ======================================
	// INCLUDED FUNCTIONS
	// ======================================

	// FUNCTION PARAMETERS
	#define CONTROLLER_MAINS_PORT A4
	#define CONTROLLER_DIR_PORT A3
	#define CONTROLLER_HORN_PORT 5
	#define CONTROLLER_HORN2_PORT 9
	#define CONTROLLER_LIGHT_PORT A5
	#define CONTROLLER_LIGHT2_PORT A2

	#define ANALOGSWITCH_MAX_POS 8

	// status display method
	#define CONTROLLER_STATUS_MODE LED

	#if CONTROLLER_STATUS_MODE == LED
		#define CONTROLLER_STATUS_RED_PORT 2
		#define CONTROLLER_STATUS_GREEN_PORT 3
	#elif CONTROLLER_STATUS_MODE == OLED
		// supported OLED displays
	#endif

	// FUNCTION SWITCH
	#define CONTROLLER_INSTRUMENT_LIGHT_PORT 4

	// FUNCTION GAUGE
	#define CONTROLLER_BATTERY_VOLTAGE_PORT 6
	#define CONTROLLER_MOTOR_VOLTAGE_PORT 7
	#define CONTROLLER_CURRENT_PORT 8

	#define CONTROLLER_DRIVE_MODE CONTROLLER_LEVER_SINGLE
	#define CONTROLLER_DRIVE_PORT A0
	#define CONTROLLER_BREAK_PORT A1
	#define CONTROLLER_POWER_PORT A2


/*
 * CONTROLLER ADAPTER with universal module V2.1
 */
#elif defined(CONTROLLER_MODULE_VERSION) && LOCO_VERSION_IS(CONTROLLER_MODULE_VERSION, 2, 1)

	// ======================================
	// BASIC SETTINGS
	// ======================================
	#define MODULE_ARCH_AVR

	#define PLATFORM_ANALOG_RESOLUTION 1024
	#define ANALOGSWITCH_MAX_POS 8

	#define CAN_SS 10
	#define CAN_INT 2
	#define CAN_STATUS_LED 5
	#define CAN_MAX_FILTER 8
	#define CAN_BUFFER_SIZE 8


	// ======================================
	// INCLUDED FUNCTIONS
	// ======================================

	/* define corresponding parameters */ 
	// switches
	#define CONTROLLER_MAINS_PORT A4
	#define CONTROLLER_DIR_PORT A3
	#define CONTROLLER_HORN_PORT 5
	#define CONTROLLER_HORN2_PORT 9
	#define CONTROLLER_LIGHT_PORT A5
	#define CONTROLLER_LIGHT2_PORT A2

	#define ANALOGSWITCH_MAX_POS 8

	#define CONTROLLER_DRIVE_MODE CONTROLLER_LEVER_SINGLE
	#define CONTROLLER_DRIVE_PORT A0
	#define CONTROLLER_BREAK_PORT A1
	// #define CONTROLLER_POWER_PORT A2

	// status display method
	#define CONTROLLER_STATUS_MODE LED

	#if CONTROLLER_STATUS_MODE == LED
		#define CONTROLLER_STATUS_RED_PORT 2
		#define CONTROLLER_STATUS_GREEN_PORT 3
	#elif CONTROLLER_STATUS_MODE == OLED
		// supported OLED displays
	#endif

	// FUNCTION SWITCH
	#define CONTROLLER_INSTRUMENT_LIGHT_PORT 4

	// FUNCTION GAUGE
	#define CONTROLLER_BATTERY_VOLTAGE_PORT 6
	#define CONTROLLER_MOTOR_VOLTAGE_PORT 7
	#define CONTROLLER_CURRENT_PORT 8


/*
 * ESP32S3 based version
 * not yet implemented, only for debugging use
 */
#elif defined(CONTROLLER_MODULE_VERSION) && LOCO_VERSION_IS(CONTROLLER_MODULE_VERSION, 3, 0)

	#define MODULE_ARCH_ESP32

	#define PLATFORM_ANALOG_RESOLUTION 2048
	#define ANALOGSWITCH_MAX_POS 8

	// CAN ports
	#define CAN_RX 17
	#define CAN_TX 18
	#define CAN_STATUS_LED 46
	#define CAN_MAX_FILTER 16
	#define CAN_BUFFER_SIZE 16


	// ======================================
	// INCLUDED FUNCTIONS
	// ======================================

	// CAN LED

#elif defined(CONTROLLER_MODULE_VERSION)
	#error "Set CONTROLLER_MODULE_VERSION in platformio.ini (V_1_0_0, V_2_0_0, V_2_1_0, or V_3_0_0)"

#endif

#if defined(CONTROLLER_BREAK_PORT) && defined(CONTROLLER_DRIVE_MODE) && (CONTROLLER_DRIVE_MODE == CONTROLLER_LEVER_DUAL)
	#define CONTROLLER_HAS_DUAL_BRAKE 1
#else
	#define CONTROLLER_HAS_DUAL_BRAKE 0
#endif

#if defined(CONTROLLER_MODULE_VERSION)
/*
 * INCLUDE CLASS
 */
#include "main.h"
#endif

#endif
