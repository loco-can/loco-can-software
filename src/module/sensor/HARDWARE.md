# Sensor hardware

| Revision | MCU | PlatformIO environment |
|---|---|---|
| 2.0 | AVR | None |
| 2.1 | ATmega328P | sensor_v21 |

Both revisions share the same configuration. Defined signals (not proof of fitted hardware or implemented functionality):

| Signal | Configured pin |
|---|---|
| Motor voltage + / − | 4 / 5 |
| Current | 6 |
| Temperature SDA / SCK | 7 / 8 |
| Drive PWM / forward / reverse / brake | 15 / 21 / 2 / 3 |
| Mains / direction / horn / light | 12 / 13 / 14 / 38 |
| Drive lever | A0 |
| CAN CS / status LED | 10 / 46 |

> **WARNING — verification required:** Pins 21, 38 and 46 are not standard Nano digital I/O; D15 is not standard hardware PWM. Numeric sensor pins 4–6 must be checked for intended analog versus digital numbering. D14 aliases A0 on Nano, potentially conflicting with the drive lever. D12/D13 are normally SPI pins. The configuration includes drive/controller-like definitions; actual sensor hardware and firmware use require verification. No revision-specific physical differences are established.

## Documentation status

Source: [config.h](config.h) and [platformio.ini](../../../platformio.ini). Pin names are firmware identifiers, not verified connector positions. A dash means not defined; it does not prove absence on the PCB. Supply voltage, electrical ratings, connector details and physical revision differences not explicitly documented above remain unverified. No schematic or physical board validation was performed. An environment listed as None is not configured in the current PlatformIO file; buildability is untested.

[Hardware overview](../../../doc/HARDWARE.md)
