# Vehicle hardware

| Revision | MCU | PlatformIO environment | Hardware features |
|---|---|---|---|
| 2.0 | AVR | None | PWM, brake, direction, motor voltage inputs, optional motor power relay |
| 2.1 | ATmega328P | vehicle_v21 | Same configured pin map as 2.0 |
| 2.2 | ATmega328P | vehicle_v22 | Motor enable, speed sensor, light and horn outputs, dedicated battery ADC; no separate motor power relay |

| Signal | 2.0 / 2.1 | 2.2 |
|---|---|---|
| PWM / brake | D15 / D3 | D9 / D10 |
| Forward / reverse | D21 / D2 | D5 / D6 |
| Motor power relay | D6 | — |
| Enable / speed sensor | — | D17 / D2 |
| Light / horn | — | D3 / D4 |
| Motor voltage + / − | A0 / A1 | A0 / A1 |
| Battery slots 0 / 1 / 2 | A0 / A2 / A6 | A2 / A2 / A2 |
| CAN CS / LED | D10 / D5 | D12 / D7 |

> **WARNING — verification required:** D21 is not a normal Nano digital output; D15 is not a hardware PWM pin on the standard Nano mapping. Battery slot 0 shares A0 with motor voltage on V2.0/V2.1. V2.2 repeats one ADC for all battery slots; these are not independent measurements. D12 is normally SPI MISO on Nano, so CAN CS assignment needs verification against the actual SPI implementation and schematic.

## Documentation status

Source: [config.h](config.h) and [platformio.ini](../../../platformio.ini). Pin names are firmware identifiers, not verified connector positions. A dash means not defined; it does not prove absence on the PCB. Supply voltage, electrical ratings, connector details and physical revision differences not explicitly documented above remain unverified. No schematic or physical board validation was performed. An environment listed as None is not configured in the current PlatformIO file; buildability is untested.

[Hardware overview](../../../doc/HARDWARE.md)
