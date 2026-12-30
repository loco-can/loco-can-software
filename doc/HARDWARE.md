# Loco-CAN hardware overview

This index covers all 17 revisions defined in module configuration headers, including seven without a dedicated PlatformIO environment. Configuration is not proof of manufactured hardware or working firmware.

| Module | Revisions | Configured environments | Documentation |
|---|---|---|---|
| Controller | 1.0, 2.0, 2.1, 3.0 | controller_v20, controller_v21, controller_v3 | [Hardware](../src/module/controller/HARDWARE.md) |
| Vehicle | 2.0, 2.1, 2.2 | vehicle_v21, vehicle_v22 | [Hardware](../src/module/vehicle/HARDWARE.md) |
| Switch | 1.0, 2.0, 2.1 | switch_v21 | [Hardware](../src/module/switch/HARDWARE.md) |
| Sensor | 2.0, 2.1 | sensor_v21 | [Hardware](../src/module/sensor/HARDWARE.md) |
| Servo | 2.0, 2.1 | servo_v21 | [Hardware](../src/module/servo/HARDWARE.md) |
| WiFi | 2.0, 3.0 | wifi_v2 | [Hardware](../src/module/wifi/HARDWARE.md) |
| Programmer | 2.0 | programmer_v2 | [Hardware](../src/module/programmer/HARDWARE.md) |

## Open verification register

- [ ] Controller 2.0: incorrect ICP pinout noted in source; A2 shared by light and power lever.
- [ ] Controller 2.0/2.1: D5 horn/CAN LED and D2 CAN interrupt/status conflicts.
- [ ] Controller 3.0: debug-only; GPIO46 input-only on ESP32-S3.
- [ ] Vehicle 2.0/2.1: D21, D15 PWM capability, shared A0 measurement.
- [ ] Vehicle 2.2: CAN CS D12 versus standard SPI MISO; battery slots share A2.
- [ ] Switch 1.0: extension bus versus configured outputs and LED.
- [ ] Switch 2.0/2.1: duplicate connector pin 8, missing pin 9.
- [ ] Sensor 2.0/2.1: invalid Nano pin numbers and possible SPI/ADC conflicts.
- [ ] Servo 2.0/2.1: D5 shared with status LED; A6 analog-only pulse input.
- [ ] WiFi 3.0: exact MCU, GPIO46 and missing build environment.
- [ ] Programmer 2.0: boot strapping constraints on GPIO2/5/15.
- [ ] All modules: confirm physical revision differences, connector pinouts, electrical ratings and supply voltages against schematics.

Warnings are unresolved observations, not confirmed PCB defects. Do not use these documents alone as wiring instructions. No firmware changes, build tests or physical validation were performed.

Source: [PlatformIO configuration](../platformio.ini) and individual module config.h files.
