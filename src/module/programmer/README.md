# Loco-CAN Programmer

The programmer is a module that is used to analyse the CAN communication and edit settings of the different modules. It is based on a ESP32 with a color OLED Display and a rotary encoder with a pushbutton for controlling the functions. The connection to the bus is compatible with all Loco-CAN modules.

In addition a webserver hosted on the ESP32, using a WIFI accesspoint, gives an more powerfull access to all internal functions. The webservice is responsive and can be used on smartphones, tablets and computers. All functions can be used locally and via the webservice.

Join **LOCO-CAN-PRG** (password `lococanprg`) and open [http://192.168.4.1](http://192.168.4.1). The packed Next.js UI lives in LittleFS; CAN frames are relayed through `/api/status`, `/api/frames` and `/api/tx`.

The programmer has two modes, to analyse the CAN bus and to setup modules.

## Version reporting

Open [Module versions](http://192.168.4.1/versions) on the Programmer access point. The firmware serves this page independently of the LittleFS UI. It lists the Programmer and modules detected since startup.

In setup mode the OLED header shows the selected module’s hardware (H) and firmware (F). The Programmer accepts both [extended and legacy frames](../../../doc/SETTINGS.md#can-version-fields). The status endpoint returns the Programmer’s own `hardware` and `software` strings and a `modules` array with UUID, type and both versions for each detected module.

## CAN analysis mode

The programmer starts in the analysis mode. It scans the bus and shows the messages that are received. Messages with the same ID and UUID are summoned and only shown once. The type of the received message (its message ID) is translated to plain text. The transported values are formatted with a plain text label-value pair depending on the message type. Integer values, like speed or throttle, are shown as integer numbers, boolen values in a flag byte as switches.

## Module setup

In the setup mode all parameters of the connected modules can be set. The modules are pinged to collect informations about the type and UUID of the modules. Formatting and plain text labels are used for simple identification like in analysis mode.

A list shows the connected modules. When selecting a module, the available parameters are shown in the way of the analysis mode, can be modified and written back.

## PlatformIO

Build with `pio run -e programmer_v2`.

Board: ESP32-WROOM-32 (`esp32dev`), Arduino core. Pins are in `config.h` (CAN 4/17, SSD1351 VSPI, KY-040 encoder). V3.0 keeps the ESP32-S3 pin map.

V2.0 SSD1351 wiring: SCK 18, MOSI 23, CS 2, DC 21, RST 22. The OLED has no backlight pin.

## PlatformIO

From the repository root the programmer is the default environment. It uses the same LocoCAN IDs as [loco-can/LocoCAN](https://github.com/loco-can/LocoCAN) so the Platform UI can encode and decode frames without a second protocol copy.

```bash
pio run -e programmer_v2
pio run -e programmer_v2 -t upload
pio run -e programmer_v2 -t uploadfs
```

`platformio.ini` already sets `board_build.filesystem = littlefs` and `data_dir = src/module/programmer/data`.

## Pack and upload the webservice

The Next.js UI is not in this firmware tree. Clone it next to this repository as `../programmer` (or set `LOCO_CAN_PROGRAMMER_UI`), then from **this** repository root:

```bash
npm run firmware
```

That builds the UI, gzip-packs it, and copies the LittleFS image to `src/module/programmer/data/`. Upload the filesystem with `pio run -e programmer_v2 -t uploadfs`

Reboot the programmer, join **LOCO-CAN-PRG** / `lococanprg`, and open http://192.168.4.1. If LittleFS is empty the access point still starts and shows a short setup page.

WPA2 needs eight or more characters; the password is `lococanprg`.

