# Switch hardware

| Revision | MCU | PlatformIO environment | Hardware features |
|---|---|---|---|
| 1.0 | AVR | None | Documented 10-pin extension bus |
| 2.0 | AVR | None | Documented 16-pin extension bus; 18-pin variant adds +12 V and GND |
| 2.1 | ATmega328P | switch_v21 | Same configured I/O and extension bus comments as 2.0 |

All revisions define six active-high digital outputs D2–D7, current ADC A0 (nominal firmware full scale 30 A), CAN CS D10 and status LED D9. Firmware uses digital switching, not PWM dimming.

## Extension bus

V1.0 comment: pins 1–10 are VCC, D9, D8, D7, D6, A0, A1, A2, A3, GND respectively.

V2.0/V2.1 comment: 1 VCC, 2 D2, 3 A5, 4 D3, 5 A4, 6 D4, 7 A3, 8 D5, **8 A2 (duplicate)**, 10 D6, 11 A1, 12 D7, 13 A0, 14 D8, 15 D9, 16 GND. Extended connector: 17 +12 V, 18 GND.

> **WARNING — verification required:** The V2.x connector comment duplicates pin 8 and omits pin 9; do not use it as a wiring guide. V1.0 extension bus does not expose all six configured outputs, and D9 is both listed as PWM-capable extension pin and assigned as CAN LED. Physical routing and differences between V2.0 and V2.1 are unverified. The 30 A ADC scale is not a load rating.

## Documentation status

Source: [config.h](config.h) and [platformio.ini](../../../platformio.ini). Pin names are firmware identifiers, not verified connector positions. A dash means not defined; it does not prove absence on the PCB. Supply voltage, electrical ratings, connector details and physical revision differences not explicitly documented above remain unverified. No schematic or physical board validation was performed. An environment listed as None is not configured in the current PlatformIO file; buildability is untested.

[Hardware overview](../../../doc/HARDWARE.md)
