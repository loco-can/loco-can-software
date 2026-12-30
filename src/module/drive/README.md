# Drive module

This directory contains an inactive prototype for a version 3.0 four-quadrant motor controller. The design calls for local and CAN control, battery and motor voltage sensing, and motor current measurement. For the firmware that currently translates CAN drive commands into motor controller outputs, see the [vehicle module](../vehicle/README.md).

## Implementation status

[main.cpp_](main.cpp_) defines the following operations for `MODULE_DRIVE`.

- `begin()` configures the direction and brake pins and calls `stop()`.
- `stop()` writes LOW to both direction pins, the brake pin and the PWM pin.
- `forw()` and `rev()` each raise one direction pin. Neither clears the opposite pin.
- `drive()` and `brk()` clear and set the brake pin respectively.

The update loop is empty. PWM initialization and duty cycle updates are commented out. The prototype does not process CAN commands, read sensors or enforce direction interlocking. Do not use it to operate a power stage.

## Build status

The source and headers retain trailing underscores ([main.cpp_](main.cpp_), [main.h_](main.h_), [config.h_](config.h_)). The source includes header names without those suffixes. There is no drive environment in [platformio.ini](../../../platformio.ini).
