# Switch module

The Loco-CAN switch module controls six independently configurable digital outputs for locomotive lighting, horns and auxiliary functions. Outputs follow CAN message bits and optionally depend on the direction of travel. The module measures load current and disables outputs on overcurrent or loss of control communication.

## Hardware

AVR board versions 1.0, 2.0 and 2.1 share the following logical pin assignment (see [config.h](config.h)).

| Output | Arduino pin | Default function | Direction | Mapping (decimal) |
| --- | --- | --- | --- | ---: |
| SWITCH1 | D2 | Front low beam | Forward | 41 |
| SWITCH2 | D3 | Rear low beam | Reverse | 73 |
| SWITCH3 | D4 | Front tail light | Reverse | 75 |
| SWITCH4 | D5 | Rear tail light | Forward | 43 |
| SWITCH5 | D6 | Low horn | Any | 17 |
| SWITCH6 | D7 | High horn | Any | 16 |

Additional pins: A0 (current measurement), D10 (CAN chip select), D9 (CAN status LED). Outputs are active HIGH and initialized LOW. The firmware uses digital switching, not PWM dimming. Consult the hardware schematic for connector assignments, supply voltage and output ratings.

## CAN communication

Logical message IDs are defined in [can_protocol.h](../../can_protocol.h).

| ID (hex) | Message | Function |
| --- | --- | --- |
| 0x410 | LIGHT | Lighting bits in byte 0 |
| 0x220 | SIGNAL | Horn and signal bits in byte 0 |
| 0x400 | DRIVE | Drive flags in byte 0 |
| 0x000 | EMERGENCY | Clear cached control state and disable outputs |
| 0x100 | MODULE_CURRENT | Transmitted current telemetry |
| 0x7FF | REQUEST | Discovery and parameter reads |
| 0x780–0x7FF | REPLY | Information and indexed parameter replies |
| 0x700–0x77F | SETUP | Parameter and name writes |

Control messages are accepted from nonzero sender UUIDs other than the module's own UUID. DRIVE bit 2 selects direction (0 = forward, 1 = reverse). Direction defaults to forward. Low beam follows the leading end; tail light follows the trailing end.

### Control bits

| Bit | LIGHT | SIGNAL | DRIVE |
| --- | --- | --- | --- |
| 0 | Position light | High horn | Mains |
| 1 | Low beam | Low horn | Drive |
| 2 | High beam | Bell (protocol flag) | Direction |
| 3 | Tail light | — | Up |
| 4 | Instrument light | — | Down |
| 5 | Cab light | — | Auxiliary |
| 6 | Train light | — | Auxiliary 1 |
| 7 | Main light | — | Error |

### Output mapping

Each output is configured with one byte:

| Bits | Field | Values |
| --- | --- | --- |
| 0–2 | Bit index | 0–7 |
| 3–4 | Message | 0 = disabled, 1 = LIGHT, 2 = SIGNAL, 3 = DRIVE |
| 5–7 | Direction | 0 = any, 1 = forward, 2 = reverse |

```
mapping = (direction << 5) | (message << 3) | bit
```

Examples: disabled = 0, forward high beam = 42, reverse high beam = 74, cab light in either direction = 13, mains flag = 24. Direction values 3–7 are rejected. Multiple outputs may follow the same function. See [function.h](function.h).

## Configuration and EEPROM

Parameters can be edited using the Loco-CAN programmer.

| Index | Parameter | Format / default |
| --- | --- | --- |
| 0 | Hardware version | major × 10 + minor; 21 for version 2.1 |
| 1–6 | Output mappings | One byte per output |
| 7–8 | Maximum current | uint16, little-endian, mA; default 20000 |

The module name defaults to `SWITCH` and supports up to 15 bytes. It is stored separately from the nine-byte parameter image.

### Native CAN setup

- Discovery: REQUEST with empty payload or first byte 0xFF.
- Targeted information: REQUEST with two-byte target UUID (high byte first).
- Parameter read: REQUEST with target UUID, starting index and optional count (default and maximum eight bytes).
- Parameter write: SETUP ID 0x700 OR parameter index, followed by target UUID and up to six parameter bytes. Index 0 is reserved for name writes.
- Chunked name write: ID 0x700, target UUID, chunk index and up to five name bytes.
- Parameter reply: 0x780 OR starting index, with requested bytes.

Writes must match the target UUID. Invalid mappings are rejected. Successful writes are persisted automatically; read back the parameters to verify them because there is no explicit write acknowledgement.

Example for target UUID 0x1234: configure output 1 as forward high beam with ID 0x701 and payload `12 34 2A` (hex). Set the current limit to 5 A using ID 0x707 and payload `12 34 88 13`.

EEPROM stores magic 0x53, schema 2 and hardware version, followed by the parameter bytes and module name. Incompatible headers or invalid stored mappings restore defaults. Only changed EEPROM bytes are written. See [params.cpp](params.cpp) and [main.cpp](main.cpp).

## Current monitoring and protection

The 10-bit ADC reading at A0 is converted linearly:

```
current_mA = raw_ADC * 30000 / 1023
```

- Nominal ADC full scale: 30 A (not a board load rating).
- Default shutdown threshold: 20 A, configurable in mA.
- Telemetry interval: 100 ms.
- Overcurrent trips when measured current strictly exceeds the configured threshold.
- On entry into overcurrent, EMERGENCY and an immediate current report are transmitted and all outputs are disabled.
- The 1000 ms hold timer is retriggered while current exceeds the threshold. Outputs may resume after recovery if communication is valid.

MODULE_CURRENT contains four bytes: measured current (bytes 0–1) and ADC full scale (bytes 2–3), both unsigned little-endian milliamps.

### Communication timeout and recovery

Outputs remain disabled at startup until a valid control frame arrives. If no accepted LIGHT, SIGNAL or DRIVE frame with at least one data byte arrives within 500 ms, all outputs are disabled. An accepted EMERGENCY frame clears cached control bytes and marks the bus inactive.

**Important:** The timeout is shared across the three control message types; individual cached bytes do not expire independently. Timeout and local overcurrent do not clear cached control state. A subsequent control frame or overcurrent recovery can reactivate previously commanded outputs. Emergency is not a manually reset latch.

Software current limiting is supplementary protection, not a substitute for correctly rated fuses, output drivers or independent safety circuits. Verify sensor calibration and select a threshold appropriate to the actual hardware.

## Build and upload

From the repository root, using PlatformIO:

```sh
pio run -e switch_v21
pio run -e switch_v21 -t upload
pio device monitor -e switch_v21
```

The existing environment targets an ATmega328P with the Nano-compatible new bootloader, Arduino framework and 115200 baud upload/monitor speed. For other supported versions, select the appropriate module and `SWITCH_MODULE_VERSION` in `hardware.h` for Arduino IDE builds or define a matching PlatformIO environment.

See [platformio.ini](../../../platformio.ini) and the [project README](../../../README.md).

## Source structure and tests

| File | Responsibility |
| --- | --- |
| config.h | Hardware versions and pin assignments |
| main.h / main.cpp | Lifecycle, CAN integration, GPIO, timers and EEPROM |
| function.h / function.cpp | Mapping, cached bus state and output evaluation |
| params.h / params.cpp | Parameter image, defaults and CAN setup |
| current.h / current.cpp | ADC scaling, threshold comparison and telemetry |

Hardware-independent checks are implemented in [host/switch_logic_check.cpp](../../../host/switch_logic_check.cpp).

```sh
pio run -e protocol_host
.pio/build/protocol_host/program
```

Checks cover default mappings, direction changes, emergency clearing, current conversion, parameter access, UUID filtering, invalid mappings and name storage. Before connecting real loads, verify pin assignments, polarity, direction-dependent lighting, timeout, current calibration and recovery on the actual board.
