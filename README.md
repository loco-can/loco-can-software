# Loco-CAN Software

@author: Thomas H Winkler
@copyright: 2020-2026
@lizence: GG0

Loco-CAN is a bus system for passenger garden railways. It is based on the CAN bus, which was developed in the 1980s for cars to reduce wiring costs. Communication on the two-wire line is very robust and insensitive to interference. The Loco-CAN system is very modular, simplifies the electrical setup in garden railway vehicles, and offers numerous functions.

## File Struktur

The software for all possible modules is contained in a single project. The selection of which specific variant is to be compiled is made via a configuration file, in which the hardware version used can also be specified. The basic functions are supported by all hardware versions from 1.0 onwards; only a USB port or a WiFi connection are reserved for the ESP32 family.

The project has the following file structure:

	- loco-can-software
		- doc
		- host
		- license
		- src
			- core
			- module
			can_protocol.h
			LocoCANcore.cpp
			LocoCANcore.h
			config.h
			main.cpp
		platformio.ini
		README.md

### doc

The doc directory contains all necessary documentation and examples as prototype to create new functions and modules.

### license

The full GNU GENERAL PUBLIC LICENSE Version 3 license text from 29 June 2007.

### src

The src directory contains all of the project's code. It is divided into two subdirectories:

	- core
	- module

`src/main.cpp` defines `setup()` and `loop()` and creates the LocoCANcore instance. The core class creates the software runtime environment, integrates all necessary functions, and starts them.

#### core

The core directory contains all global methods that can be used for the modules. CAN communication is central. The other methods serve to standardize the control of hardware elements and to monitor program execution. The following methods are available:

	analogSwitch
	button
	can
	hash
	led
	measure
	pwm
	servo
	timeout
	uniqueID
	value
	watchdog


### modules

A module contains the specific code for the required functions. It is called from the core and can use the core functions. The module config file contains the hardware definitions for different versions.

The module is included in the core class. It must have two methods that are called from the core.

 /* it is called in the boot sequence and initializes the module */
 void begin(void);

 /* it is called in the core loop and gets a received can message */
 bool update(CAN_MESSAGE message);

There is a definition block for each hardware version, which may differ in terms of the scope of functions.

	#pragma once

	/* ******************************************
	 * The environment in platformio.ini selects the board
	 */

	#if LOCO_VERSION_IS(SWITCH_HARDWARE_VERSION, 2, 1)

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

		/* define corresponding parameters */ 

		#include ".../function/{function_name}/main.h"
		...

	#endif

The BASIC SETTINGS block must be present. It is used to configure the basic settings for the core methods. The INCLUDED FUNCTIONS block contains all functions that are used in the module. The necessary parameters must follow for each function.

A module is defined in the config.h header file.

**config.h**

	#define {module_name} "{path to module header file}"

## PlatformIO

Build the firmware with [PlatformIO](https://platformio.org). IDs in `src/can_protocol.h` stay compatible with the [loco-can/LocoCAN](https://github.com/loco-can/LocoCAN) library so the programmer Platform UI and other host tools share one protocol.

```bash
npm run firmware                  # pack Next.js UI into LittleFS data/ (needs ../programmer)
pio run -e programmer_v2          # ESP32-WROOM-32 programmer + WiFi UI
pio run -e programmer_v2 -t upload
pio run -e programmer_v2 -t uploadfs   # LittleFS UI from src/module/programmer/data
pio run -e wifi_v2                # ESP32-WROOM-32 wireless CAN bridge (ESP-NOW)
pio run -e controller_v21         # ATmega328 controller V2.1
pio run -e protocol_host          # PC check of LocoCAN IDs (no hardware)
```

| Environment | Board | Module |
| --- | --- | --- |
| `programmer_v2` | ESP32-WROOM-32 | Programmer V2.0 (default) |
| `wifi_v2` | ESP32-WROOM-32 | WIFI V2.0 (CAN + ESP-NOW bridge) |
| `controller_v3` | ESP32-S3 | Controller V3.0 |
| `controller_v21` / `controller_v20` | ATmega328P Nano | Controller V2.x |
| `vehicle_v21` / `vehicle_v22` | ATmega328P Nano | Vehicle module V2.x |
| `switch_v21` | ATmega328P Nano | Switch V2.1 |
| `sensor_v21` | ATmega328P Nano | Sensor V2.1 |
| `servo_v21` | ATmega328P Nano | Servo V2.1 |
| `protocol_host` | host gcc | `can_protocol.h` only |

### Hardware and software versions

Each firmware environment in [platformio.ini](platformio.ini) selects a module and two independent versions. For example, to build firmware 3.4.2 for switch board 2.1, set these options in `[env:switch_v21]`.

```ini
custom_hardware_version = 2.1
custom_software_version = 3.4.2
```

The [build script](scripts/pio_firmware_name.py) generates `SWITCH_HARDWARE_VERSION` and `SWITCH_SOFTWARE_VERSION`. The module exposes them as `LOCO_HARDWARE_VERSION` and `LOCO_SOFTWARE_VERSION`. Board selection and EEPROM compatibility depend on hardware. A firmware change alone preserves settings. Change the EEPROM schema when the stored layout becomes incompatible.

Hardware uses `major.minor` with a single-digit minor and a board code `major * 10 + minor` that fits one byte. Software uses three independent decimal bytes. The example produces `.pio/build/switch_v21/switch_hw2_1_v3_4_2.hex`. ESP32 builds use `.bin`.

Send `?` over serial at 115200 baud to read the identity. The `ver=` field reports firmware and `hw=` reports hardware. See [CAN version fields](doc/SETTINGS.md) and [LocoFlash](tools/loco-flash/README.md).


## Update a module

[`tools/loco-flash`](tools/loco-flash/README.md) downloads a `.hex` from GitHub Releases and writes it through an FTDI adapter. The Optiboot programmer is built in, so the workshop PC does not need avrdude or PlatformIO. `./tools/loco-flash/package.sh` builds a standalone program for Windows, Linux, and macOS. With no arguments it opens a small window in the browser.

```bash
go -C tools/loco-flash run .
go -C tools/loco-flash run . ports
go -C tools/loco-flash run . ls
go -C tools/loco-flash run . write -module controller -hardware 2.1 -port /dev/ttyUSB0
```
