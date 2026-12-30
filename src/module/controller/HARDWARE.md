# Controller hardware

| Revision | MCU | PlatformIO environment | Hardware features |
|---|---|---|---|
| 1.0 | AVR | None | Single lever, mains, direction, light, red/green status |
| 2.0 | ATmega328P | controller_v20 | Universal board adapter, two horn and light inputs, instrument lighting and three gauge outputs |
| 2.1 | ATmega328P | controller_v21 | Revised universal board adapter; brake input defined, separate power input no longer defined |
| 3.0 | ESP32-S3 | controller_v3 | CAN interface; debug-only configuration |

| Signal | 1.0 | 2.0 | 2.1 | 3.0 |
|---|---|---|---|---|
| Drive | A0 | A0 | A0 | — |
| Brake | — | A1 | A1 | — |
| Power lever | — | A2 | — | — |
| Mains / direction | A1 / A2 | A4 / A3 | A4 / A3 | — |
| Horn 1 / 2 | — | D5 / D9 | D5 / D9 | — |
| Light 1 / 2 | A3 / — | A5 / A2 | A5 / A2 | — |
| Status red / green | D6 / D7 | D2 / D3 | D2 / D3 | — |
| Instrument light | — | D4 | D4 | — |
| Battery / motor / current gauges | — | D6 / D7 / D8 | D6 / D7 / D8 | — |
| CAN CS / INT | D10 / D2 | D10 / D2 | D10 / D2 | — |
| CAN RX / TX | — | — | — | GPIO17 / GPIO18 |
| CAN status LED | D5 | D5 | D5 | GPIO46 |

> **WARNING — verification required:** V2.0 is explicitly described as having an incorrect ICP pinout. V2.0/V2.1 assign D5 to both CAN LED and horn input, and D2 to CAN interrupt and red status. V2.0 also assigns A2 to light 2 and power lever. These are potential conflicts; actual use must be checked. All AVR revisions select single-lever mode, so a defined brake input does not establish active dual-lever support. V3.0 is explicitly debug-only and lacks control I/O definitions. GPIO46 on ESP32-S3 is input-only; the LED assignment requires correction or schematic verification.

## Documentation status

Source: [config.h](config.h) and [platformio.ini](../../../platformio.ini). Pin names are firmware identifiers, not verified connector positions. A dash means not defined; it does not prove absence on the PCB. Supply voltage, electrical ratings, connector details and physical revision differences not explicitly documented above remain unverified. No schematic or physical board validation was performed. An environment listed as None is not configured in the current PlatformIO file; buildability is untested.

[Hardware overview](../../../doc/HARDWARE.md)
