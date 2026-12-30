# Modules

The modules directory is the place for all modules. Each module can use
Loco-CAN core functions, that are stored in the src/core directory.

The module hardware platform must be defined as MODULE_ARCH_AVR or MODULE_ARCH_ESP32.

The WIFI module (ESP32) adds an ESP-NOW link so two boards can copy CAN
frames between isolated bus segments when no physical cable is connected.

Use `LOCO_HARDWARE_VERSION` for board-specific behavior and `LOCO_SOFTWARE_VERSION` for firmware identification. See the [build configuration](../../README.md#hardware-and-software-versions).

## Parameters

  parameter.h

The parameters are values, that are permanently stored in the EEPROM od the module and hold the settings for the correct function. The parameters can be changed using the configurator or native methods of the module itself.