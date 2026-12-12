# debug

**Parent context:** `../AGENTS.md`
**Generated:** 2026-12-12 · **Updated:** 2026-12-12

## Purpose
Hardware bring-up and stress sketches (`.cpp`, not `.ino`) under `debug/examples/`. Build with `src_dir = debug/examples/${platformio.default_envs}`.

## Subdirectories
| Directory | Purpose |
|-----------|---------|
| `examples/ChipScan/` | Print ESP32-S3 chip ID, revision, CPU freq, SDK version |
| `examples/IIC_Scan/` | `Wire` scan on SDA=1/SCL=2 (not the board's IIC pins) |
| `examples/IO/` | Toggles GPIO38 (LCD_RST) every 3 s |
| `examples/Deep_Sleep_Wake_Up/` | Deep sleep, wake on GPIO4 |
| `examples/Light_Sleep_Wake_Up/` | Light sleep, wake on GPIO0; references undefined `KEY1` |
| `examples/test/` | Minimal all-white LCD + LED test extracted from Original_Test_2 |
| `examples/High_Intensity_Test/` | Long-run stress: LCD, LEDs, keys, WiFi + NTP; hardcoded WiFi creds |

## For AI Agents

### Working In This Directory
- Diagnostic code; some sketches may not compile against current `pin_config.h`.
- Do not reuse the hardcoded WiFi credentials.

## Manual Notes
