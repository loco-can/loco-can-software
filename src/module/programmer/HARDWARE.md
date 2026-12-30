# Programmer hardware

## Revision 2.0

ESP32-WROOM-32; PlatformIO environment `programmer_v2`. Features: SSD1351 128×128 RGB OLED via SPI, KY-040 rotary encoder with pushbutton, WiFi web interface, LittleFS storage, CAN interface and six additional GPIO definitions.

| Signal | GPIO |
|---|---|
| CAN RX / TX / status LED | 4 / 17 / 16 |
| OLED SCK / MOSI / CS / DC / RESET | 18 / 23 / 2 / 21 / 22 |
| Encoder A / B / button | 25 / 26 / 27 |
| IO1 / IO2 / IO3 / IO4 / IO14 / IO15 | 5 / 19 / 33 / 15 / 14 / 13 |

> **WARNING — verification required:** GPIO2, GPIO5 and GPIO15 are ESP32 strapping pins; attached circuits must preserve boot requirements. Additional GPIO definitions do not establish connector availability or active firmware functions. Verify CAN transceiver, supply and connector details against the schematic.

## Documentation status

Source: [config.h](config.h) and [platformio.ini](../../../platformio.ini). Pin names are firmware identifiers, not verified connector positions. A dash means not defined; it does not prove absence on the PCB. Supply voltage, electrical ratings, connector details and physical revision differences not explicitly documented above remain unverified. No schematic or physical board validation was performed. An environment listed as None is not configured in the current PlatformIO file; buildability is untested.

[Hardware overview](../../../doc/HARDWARE.md)
