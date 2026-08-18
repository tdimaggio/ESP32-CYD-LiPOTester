# ESP32 CYD 2S LiPo Tester

Firmware and engineering notes for a genuine 2S LiPo capacity, voltage-sag, balance, and health tester built around the ESP32-2432S028R Cheap Yellow Display (CYD).

The project is currently at a **safe bring-up milestone**: the CYD display works in landscape mode, an ADS1115 is discovered over I2C, and its four raw ADC channels are shown on screen and over Serial. No battery or discharge load is part of the current test setup.

## Current hardware

- ESP32-2432S028R CYD
- Lonely Binary ADS1115 module at address `0x48`
- ADS1115 powered from 3.3 V
- SDA on GPIO27
- SCL on GPIO22

Connect the ADS1115 to the CYD's I2C/CN1 header—not the UART RX/TX header:

| CYD | ADS1115 |
| --- | --- |
| 3.3 V | VCC |
| GND | GND |
| GPIO27 | SDA |
| GPIO22 | SCL |

A0–A3 may remain disconnected for bring-up. Unconnected ADC inputs float, so their displayed values are not meaningful measurements.

## Firmware

The Arduino sketch is at [`firmware/ads1115_bringup/ads1115_bringup.ino`](firmware/ads1115_bringup/ads1115_bringup.ino).

The adjacent [`build_opt.h`](firmware/ads1115_bringup/build_opt.h) is required. It configures TFT_eSPI for this CYD variant using:

- `ILI9341_2_DRIVER`
- HSPI
- Display inversion
- TFT pins 12, 13, 14, 15, and 2
- Backlight GPIO21

Do not replace this with the generic ILI9341 configuration. That driver produced mirrored content and stale display regions on this unit.

## Prerequisites

- Arduino CLI 1.5.1
- `esp32:esp32` core 3.3.11
- Rob Tillaart `ADS1X15` 0.6.2
- `TFT_eSPI` 2.5.43

Install the libraries if needed:

```sh
arduino-cli lib install "ADS1X15"
arduino-cli lib install "TFT_eSPI"
```

## Build and run

Compile:

```sh
arduino-cli compile \
  --fqbn esp32:esp32:esp32 \
  firmware/ads1115_bringup
```

Upload to the currently detected CYD. This unit requires the lower 115200-baud upload speed:

```sh
arduino-cli upload \
  --port /dev/cu.usbserial-130 \
  --fqbn esp32:esp32:esp32 \
  --board-options UploadSpeed=115200 \
  firmware/ads1115_bringup
```

Monitor Serial output:

```sh
arduino-cli monitor \
  --port /dev/cu.usbserial-130 \
  --config baudrate=115200
```

The display should report `ADS1115 0x48 FOUND`. Serial output should include `TFT size: 320 x 240` and raw readings for A0–A3.

## Safety and scope

Version 1 is deliberately limited to 2S packs. The present firmware is only an ADC/display diagnostic—it does not implement voltage-divider conversion, battery measurement, current sensing, thermal protection, cutoff logic, or load control.

Do not connect a LiPo directly to the ADS1115 or ESP32. Both the midpoint and full-pack balance taps require correctly designed voltage dividers. Battery discharge current must never pass through a solderless breadboard. Any future discharge system must retain a physical fuse, thermal protection, per-cell cutoff, default-load-off behavior, and supervised testing on a nonflammable surface.

See [`PARTS.md`](PARTS.md) for the working bill of materials, [`2s-lipo-tester-notes.md`](2s-lipo-tester-notes.md) for the current engineering direction, and [`AGENTS.md`](AGENTS.md) for contribution guidance.
