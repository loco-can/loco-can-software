# WiFi hardware

| Revision | MCU | PlatformIO environment | CAN RX / TX | CAN LED |
|---|---|---|---|---|
| 2.0 | ESP32-WROOM-32 | wifi_v2 | GPIO16 / GPIO17 | GPIO2 |
| 3.0 | ESP32 architecture; exact MCU unverified | None | GPIO17 / GPIO18 | GPIO46 |

Both configurations define an ESP-NOW wireless CAN bridge, channel 1, 16-entry CAN buffer and 16-entry wireless queue. V3.0 changes the pin map.

> **WARNING — verification required:** V3.0 has no configured build environment. Its exact MCU is not established by this module's config; if ESP32-S3 is intended, GPIO46 is input-only and cannot directly drive a status LED. Transceiver type, termination and electrical isolation are unverified.

## Documentation status

Source: [config.h](config.h) and [platformio.ini](../../../platformio.ini). Pin names are firmware identifiers, not verified connector positions. A dash means not defined; it does not prove absence on the PCB. Supply voltage, electrical ratings, connector details and physical revision differences not explicitly documented above remain unverified. No schematic or physical board validation was performed. An environment listed as None is not configured in the current PlatformIO file; buildability is untested.

[Hardware overview](../../../doc/HARDWARE.md)
