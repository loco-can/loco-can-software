# Servo module

The servo module maps CAN drive commands and telemetry to four servo outputs. Each channel selects a source independently and can invert its value.

## Hardware and defaults

AVR boards V2.0 and V2.1 share the pin definitions in [config.h](config.h). CAN chip select uses D10.

| Channel | Pin | Default source | Mapping byte |
| --- | --- | --- | --- |
| 1 | D2 | Throttle | 0x01 |
| 2 | D3 | Brake | 0x02 |
| 3 | D4 | Power | 0x03 |
| 4 | D5 | Disabled | 0x00 |

D5 is also defined as the CAN status LED. Check the board wiring and LED behavior before enabling channel 4. The firmware initializes all four channels and skips disabled channels during normal output updates.

## Configuration and EEPROM

CAN setup exposes the hardware version at index 0 and the four mapping bytes at indices 1–4. The module saves changes in EEPROM. Its name defaults to `SERVO` and can contain up to 15 bytes. See [params.cpp](params.cpp) and [main.cpp](main.cpp).

Bits 0–3 select the source. Keep bits 4–6 clear. Bit 7 inverts the scaled value using `1023 - value`. For example, writing `0x85` at index 2 makes channel 2 follow inverted speed.

| Source code (decimal) | Meaning, in order |
| --- | --- |
| 0 | Disabled |
| 1–4 | Throttle, brake, power, direction |
| 5–6 | Speed, tachometer |
| 7–9 | Module current, motor current, battery current |
| 10–12 | Voltage, motor voltage, battery voltage |

## CAN input and timeout

[Mapping logic](mapping.cpp) converts inputs to the range 0–1023. Analog frames carry a little-endian 16-bit reading in bytes 0–1 and an optional full-scale value in bytes 2–3. DRIVE supplies the control fields.

The channels share a 500 ms bus timeout. A source can retain its last value while other traffic keeps the bus active. On timeout or emergency, the module commands zero on mapped channels, including inverted channels. Check the physical position corresponding to zero before connecting a linkage.

## Build and tests

Run from the repository root. The [host checks](../../../host/servo_logic_check.cpp) exercise servo logic without hardware.

```sh
pio run -e servo_v21
pio run -e protocol_host
.pio/build/protocol_host/program
```
