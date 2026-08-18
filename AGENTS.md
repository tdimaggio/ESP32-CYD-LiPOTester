# Repository Guidelines

## Project Structure & Scope

This repository implements a version-1, 2S-only LiPo tester around an ESP32-2432S028R Cheap Yellow Display. Read `README.md` for setup, `2s-lipo-tester-notes.md` for engineering direction, and `PARTS.md` for inventory and purchasing status. Firmware lives in `firmware/ads1115_bringup/`.

The current milestone is deliberately limited to a working CYD diagnostic screen and ADS1115 reads. The ADS1115 uses 3.3 V, SDA GPIO27, SCL GPIO22, and address `0x48`. No battery, divider, MOSFET, or discharge load is connected or implemented.

## Fresh Windows/Zed Handoff

Open Zed's terminal at the repository root. Start every new session with:

```powershell
git status --short
arduino-cli version
arduino-cli core list
arduino-cli lib list
arduino-cli board list
```

Expected tooling is Arduino CLI 1.5.1, ESP32 core 3.3.11, ADS1X15 0.6.2, and TFT_eSPI 2.5.43. Install missing dependencies with:

```powershell
arduino-cli core update-index
arduino-cli core install esp32:esp32@3.3.11
arduino-cli lib install "ADS1X15"
arduino-cli lib install "TFT_eSPI"
```

Use the `COM` port reported by `arduino-cli board list`; never copy the Mac `/dev/cu.*` port. If no port appears, check the USB cable and Windows CH340 driver. This is an Arduino CLI project—do not create PlatformIO metadata or a `src/` conversion.

## Build, Upload, and Monitor

The adjacent `build_opt.h` must remain beside the sketch. It configures TFT_eSPI for this panel's `ILI9341_2_DRIVER`, inversion, HSPI, and CYD pins. The generic ILI9341 driver caused mirrored and stale regions.

```powershell
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/ads1115_bringup
arduino-cli upload --port COM5 --fqbn esp32:esp32:esp32 --board-options UploadSpeed=115200 firmware/ads1115_bringup
arduino-cli monitor --port COM5 --config baudrate=115200
```

Replace `COM5` with the detected port. Compile before uploading, and upload only when explicitly requested. At runtime verify `TFT size: 320 x 240`, ADS1115 discovery at `0x48`, and A0–A3 serial readings.

## Code, Tests, and Safety

Use two-space Arduino C++ indentation, `camelCase` names, and `kConstantName` constants. Keep display diagnostics to simple direct TFT operations unless broader UI work is requested. Compile every firmware change and inspect serial output after hardware-facing changes.

Never connect a LiPo directly to the ADS1115 or ESP32. Preserve the planned fuse, thermal protection, per-cell cutoff, default-load-off behavior, and supervised testing on a nonflammable surface. Breadboards are only for low-energy, current-limited measurement tests; battery discharge current must never pass through one.

Use short imperative commits. Before committing, review `git diff`, run the compile command, and record hardware validation or changed safety assumptions in the commit or pull-request description.
