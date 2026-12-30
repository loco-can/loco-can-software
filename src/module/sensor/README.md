# Sensor module

The sensor module is a firmware skeleton for AVR boards V2.0 and V2.1. The current module code stores the latest CAN message. It does not sample inputs, convert readings or publish sensor telemetry.

## Runtime behavior

[main.h](main.h) declares the module interface and the shared `can_message` variable. In [main.cpp](main.cpp), `begin()` prints a startup message when debugging is enabled. Each call to `update(message)` replaces the previous value of `can_message`. The module keeps no history and performs no message decoding.

## Hardware configuration

[config.h](config.h) selects the same definitions for both board versions. It sets CAN chip select to D10 and defines an eight-entry CAN buffer and up to eight filters.

Check the pin definitions against the schematic before wiring. In particular, `CAN_STATUS_LED` (46) and `SENSOR_LIGHT_PORT` (38) fall outside the pin range of the Nano build target. The drive and sensor symbols in the header do not establish which inputs the firmware actually reads.

## Build

Run the V2.1 build from the repository root with PlatformIO.

```sh
pio run -e sensor_v21
```

[platformio.ini](../../../platformio.ini) targets an ATmega328P Nano with the new bootloader. There is no separate V2.0 environment. A successful build verifies compilation only. There are no sensor readings to validate in this implementation.
