# Repository Guidelines

## Project Structure & Module Organization

This repository contains firmware and engineering notes for a version-1, 2S-only LiPo tester built around an ESP32-2432S028R CYD. The authoritative engineering direction is `2s-lipo-tester-notes.md`; ownership and sourcing status belong in `PARTS.md`. The safe ADS1115 and TFT diagnostic sketch lives in `firmware/ads1115_bringup/`. Its `build_opt.h` is required: it configures TFT_eSPI for this panel's `ILI9341_2_DRIVER`, inversion, HSPI bus, and CYD pin map. Keep future tests beside their firmware or under `tests/`.

## Build, Test, and Development Commands

Use Arduino CLI 1.5.1 with ESP32 core 3.3.11, Rob Tillaart ADS1X15 0.6.2, and TFT_eSPI 2.5.43. This is not a PlatformIO project.

```sh
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/ads1115_bringup
arduino-cli upload --port /dev/cu.usbserial-130 --fqbn esp32:esp32:esp32 --board-options UploadSpeed=115200 firmware/ads1115_bringup
arduino-cli monitor --port /dev/cu.usbserial-130 --config baudrate=115200
```

Compile before uploading. This CYD requires a 115200-baud upload because its connection dropped at 921600. Monitor serial output to verify `TFT size: 320 x 240`, I2C discovery at `0x48`, and ADS readings. Port names can change after reconnecting USB. Do not replace the `ILI9341_2` configuration with the generic ILI9341 driver; it caused mirrored and stale display regions on this hardware.

## Coding Style & Naming Conventions

Write concise Markdown with sentence-case headings and fenced blocks for formulas or commands. Use two-space indentation in Arduino C++, descriptive `camelCase` functions and variables, and `kConstantName` constants. Use SI units consistently (`3.3 V`, `1 A`) and identify signals precisely (`SDA GPIO27`, address `0x48`). Keep hardware operations explicit and avoid unexplained pin literals.

## Testing Guidelines

Compile every firmware change and inspect serial output when behavior changes. Display tests should remain simple direct TFT draws unless broader UI work is requested. ADS1115 bring-up must report discovered addresses, tolerate a missing ADC, and label measurements as ADC-pin—not battery—voltages. Hardware testing must remain supervised on a nonflammable surface. Use breadboards only for low-energy measurement tests with a current-limited bench supply; never pass battery discharge current through one.

## Commit & Pull Request Guidelines

Use short, imperative commit subjects such as `Add ADS1115 bring-up`. Change reviews should summarize the work, list compile and hardware validation performed, and call out altered wiring or safety assumptions. Include photos when physical connections change. Never weaken fuse, thermal protection, per-cell cutoff, default-load-off, or supervised-testing requirements without explicit engineering justification.
