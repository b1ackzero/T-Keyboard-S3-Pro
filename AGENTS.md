# T-Keyboard-S3-Pro

**Generated:** 2026-12-12 · **Updated:** 2026-12-12

## Purpose
Firmware for the LILYGO T-Keyboard-S3-Pro: an ESP32-S3 host board with 5 keys, 5 x 128x128 LCDs (one per key; GC9107, newer units ST7735), RGB LEDs, and a rotary encoder. Keys/LCD chip-selects/LEDs are behind an STM32 co-processor reached over I2C (main device address `0x01`; chained slave boards `0x02`-`0x06`, fixed in each STM32's firmware). Arduino framework, built with PlatformIO (or Arduino IDE).

## Key Files
| File | Description |
|------|-------------|
| `platformio.ini` | Single env template; `default_envs` + `src_dir` pick which sketch builds. Currently `src/MacroPad`. |
| `README.md` / `README_CN.md` | Upstream build, flash, and pinout docs |
| `platformio_merge_firmware.py` | Upstream script that merges build output into a single flashable `.bin` |
| `LICENSE` | GPL 3.0 |

## Subdirectories
| Directory | Purpose |
|-----------|---------|
| `src/` | Active application(s) (see `src/AGENTS.md`) |
| `examples/` | Upstream example sketches (see `examples/AGENTS.md`) |
| `debug/` | Hardware bring-up sketches (see `debug/AGENTS.md`) |
| `libraries/` | Local library dir (`lib_dir`), mostly vendored (see `libraries/AGENTS.md`) |
| `boards/` | Custom PlatformIO board `lilygo_t_keyboard_pro_esp32s3.json` |
| `firmware/` | Prebuilt factory `.bin` images; `deprecated/` holds old ones |
| `tools/` | Windows flashing/image tools (zips/7z); Image2Lcd converts images to C arrays; `icon.swift` renders a Mac app icon or a flag as a 128x128 RGB565 array; `gen_icons.sh` regenerates `src/MacroPad/app_icons.h` |
| `image/` | README screenshots |
| `include/`, `lib/`, `test/` | Empty PlatformIO defaults; unused |

## For AI Agents

### Working In This Directory
- Switch the build target by editing `[platformio]` in `platformio.ini`: set `src_dir` (`src/`, `examples/` or `debug/examples/`) and uncomment one `default_envs`. Each sketch needs a matching empty `[env:Name]` section.
- `.pio/` and `.vscode/` are gitignored build/IDE state.
- Branch `arduino-esp32-libs_V2.0.14`: platform `espressif32 @6.5.0` (arduino-esp32 2.0.14). Library versions are pinned by vendoring; do not upgrade casually.

### Testing Requirements
- No unit tests. Verify by compiling: `~/.platformio/penv/bin/pio run` (pio is not on PATH).
- Flash/monitor: `pio run -t upload`, `pio device monitor` (115200). Runtime behavior needs the physical board.
- Sketches using USB HID (e.g. MacroPad) expose no serial port while running. To flash: unplug USB, hold BOOT, plug in; a `/dev/cu.usbmodem*` port appears. Replug without BOOT to run.
- Never run two `pio run` in this project at once: both write `src/<app>/<app>.ino.cpp`, causing missing-file or duplicate-symbol failures.

### Common Patterns
- Pins and LCD driver selection come from `libraries/common/pin_config.h`; STM32 register IDs from `libraries/T-Keyboard-S3-Pro_Drive/T-Keyboard-S3-Pro_Drive.h`.
- I2C via `Arduino_DriveBus` (`Arduino_HWIIC`), LCD via `Arduino_GFX` (`T_KEYBOARD_S3_PRO_LCD_CLASS` on `Arduino_HWSPI`), HID via local `USB` lib.
- Writing `T_KEYBOARD_S3_PRO_WR_LCD_CS` selects which of the 5 LCDs receive SPI data (bit4=LCD1 ... bit0=LCD5). All screens must be selected during `gfx->begin()`; Vendor says SPI <= 4.5 MHz when slave boards are chained; MacroPad runs 20 MHz cleanly with 2 boards (lower it if icons glitch).
- Key state: read `T_KEYBOARD_S3_PRO_RD_KEY_TRIGGER`; bit4=KEY1 ... bit0=KEY5.
- LCD driver: `T_KEYBOARD_S3_PRO_LCD_DRIVER` (`..._GC9107` or `..._ST7735`) picks class, IPS and offsets. `pin_config.h` defaults to ST7735 despite upstream comments saying GC9107; override per env with `-D` (MacroPad pins GC9107). One build drives all chained boards, so mixed LCD types do not work.
- STM32 I2C lag: a write is applied only when the next write transaction to that address starts, and key reads return state latched at the previous read. Follow command writes with an empty write (`Wire.beginTransmission(id); Wire.endTransmission();`).

## Dependencies

### External
- PlatformIO `espressif32 @6.5.0`, Arduino framework, ESP32-S3 with 16MB flash + OPI PSRAM
- STM32 co-processor firmware: source and per-address `.hex` images on branch `stm32cubeg0-firmware-package_V1.6.2` (flash via ST-Link/SWD)

## Manual Notes

Notes under this heading are written by humans and preserved on regeneration.
