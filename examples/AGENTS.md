# examples

**Parent context:** `../AGENTS.md`
**Generated:** 2026-12-12 · **Updated:** 2026-12-12

## Purpose
Upstream LILYGO example sketches, one folder per PlatformIO env. Build by setting `src_dir = examples/${platformio.default_envs}` in `platformio.ini`.

## Subdirectories
| Directory | Purpose |
|-----------|---------|
| `GFX/` | Init all LCDs through the STM32 chip-select and draw test patterns |
| `IIC_Scan_2/` | Plain `Wire` I2C bus scan |
| `Keyboard/` | USB HID keyboard: keys send d/f/j/k/Enter, knob sends volume |
| `Lvgl_UI/` | LVGL 8.3 GUI (GUI Guider) factory demo (see `Lvgl_UI/AGENTS.md`) |
| `Original_Test/` | Factory test: LCD, LEDs, keys, knob, WiFi/HTTP download |
| `Original_Test_2/` | Factory test v2: all chained screens tested together, host-driven test switching |
| `Screen_Test/` | LCD border/font/color test cycling every 3 s |
| `Rotary_Encoder/` | Knob quadrature decoding over serial |
| `Shortcut-Keys/` | HID macro pad launching apps via Win+R; per-key icons. Has its own README |
| `T-Keyboard-S3-Pro_IIC_Command/` | Exercises STM32 register commands (LED mode/brightness/HSV, key read) |
| `T-Keyboard-S3-Pro_IIC_Scan/` | I2C scan via `Arduino_DriveBus` to find main/slave boards |

## For AI Agents

### Working In This Directory
- Treat as reference code. Put new work in `src/` instead of editing examples.
- Sketches duplicate the same helpers (`KNOB_Logical_Scan_Loop`, `IIC_KEY_Read_Loop`, `Select_Screen_All`, `LCD_Initialization`); copy from the closest one.
- `Original_Test*` hardcode a vendor WiFi SSID/password; do not reuse or publish them.
- `*_16Bit.h` files are Image2Lcd-generated RGB565 arrays.

### Testing Requirements
- Compile with the matching `default_envs`; hardware needed for behavior.

## Dependencies

### Internal
- `libraries/` (`common`, `T-Keyboard-S3-Pro_Drive`, `Arduino_DriveBus`, `Arduino_GFX-1.3.7`, `USB`; `Lvgl_UI` also `lvgl-8.3.5`, `TFT_eSPI-2.5.0`)

## Manual Notes
