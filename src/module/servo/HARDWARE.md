# Servo hardware

| Revision | MCU | PlatformIO environment |
|---|---|---|
| 2.0 | AVR | None |
| 2.1 | ATmega328P | servo_v21 |

Both revisions define four servo outputs (D2, D3, D4, D5), pulse input A6, four voltage inputs A1–A4, CAN CS D10 and CAN status LED D5.

> **WARNING — verification required:** D5 is assigned to both servo 4 and CAN status LED. A6 on the standard Nano is analog-only; digital pulse capture cannot be assumed. Verify the pulse measurement implementation and schematic. No physical differences between revisions are established. Servo supply voltage, output signal levels and current capacity are unknown.

## Documentation status

Source: [config.h](config.h) and [platformio.ini](../../../platformio.ini). Pin names are firmware identifiers, not verified connector positions. A dash means not defined; it does not prove absence on the PCB. Supply voltage, electrical ratings, connector details and physical revision differences not explicitly documented above remain unverified. No schematic or physical board validation was performed. An environment listed as None is not configured in the current PlatformIO file; buildability is untested.

[Hardware overview](../../../doc/HARDWARE.md)
