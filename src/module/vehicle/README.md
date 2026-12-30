# Vehicle module

The vehicle module translates CAN drive commands into outputs for a motor controller. It reports vehicle status and voltage readings over CAN. The selected controller plugin determines how the firmware uses the outputs.

## Hardware

[config.h](config.h) defines the following Arduino pin numbers. Select the build that matches the board revision.

| Function | V2.0 / V2.1 | V2.2 |
| --- | --- | --- |
| CAN chip select / status LED | 10 / 5 | 12 / 7 |
| Drive PWM / brake | 15 / 3 | 9 / 10 |
| Forward / reverse | 21 / 2 | 5 / 6 |
| Optional motor power relay | 6 | — |
| Enable / speed sensor | — | 17 / 2 |
| Light / horn | — | 3 / 4 |
| Motor voltage (+ / −) | A0 / A1 | A0 / A1 |
| Battery inputs | A0, A2, A6 | A2 for all three slots |

On V2.2, pin 6 controls reverse. The earlier boards use it for the optional power relay. Verify the configured pins against the board schematic, especially PWM and digital output capability on older boards.

## Controller settings

The [controller plugins](plugin.cpp) support a direct power stage, 4QD and Curtis controllers. The direct plugin can open the optional power relay before changing direction.

The module stores its name (default `VEHICLE`) and settings in EEPROM. The [CAN setup handler](settings.cpp) uses these byte indices.

| Index | Setting | Default |
| --- | --- | --- |
| 0 | Hardware version | Selected at build time |
| 1 | Controller (0 = direct, 1 = 4QD, 2 = Curtis) | 0 |
| 2 | Battery count | 1 |
| 3 | PWM mode (0 = drive, 1 = drive and brake) | 1 |
| 4 | Reverse direction | 0 (off) |
| 5–6 | Minimum voltage threshold, 16-bit value | 16 |

## CAN operation

[main.cpp](main.cpp) processes DRIVE commands (0x400), heartbeat, emergency and setup frames. The firmware schedules vehicle status every 100 ms and sensor reports every 200 ms. See [can_protocol.h](../../can_protocol.h) for message definitions.

- After three missed DRIVE intervals (300 ms), the module clears the drive command and returns to idle. Heartbeats alone do not keep a command active.
- EMERGENCY (0x000) suppresses drive commands. While DRIVE frames continue, a command with mains off clears the emergency state. A drive timeout also clears that state.
- Light and horn commands have separate 300 ms timeouts on boards with those outputs.

## Build and tests

Run the appropriate firmware build from the repository root. [platformio.ini](../../../platformio.ini) provides environments for V2.1 and V2.2.

```sh
pio run -e vehicle_v21
pio run -e vehicle_v22
```

Run the [plugin and settings checks](../../../host/vehicle_logic_check.cpp) on the host.

```sh
pio run -e protocol_host
.pio/build/protocol_host/program
```

Verify output polarity, direction changes, timeout behavior and voltage calibration on the actual board before operating a motor.
