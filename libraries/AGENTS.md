# libraries

**Parent context:** `../AGENTS.md`
**Generated:** 2026-12-12 · **Updated:** 2026-12-12

## Purpose
PlatformIO `lib_dir`. Board-specific headers plus vendored third-party libraries pinned to versions compatible with arduino-esp32 2.0.14.

## Subdirectories
| Directory | Purpose |
|-----------|---------|
| `common/` | `pin_config.h`: LCD driver selection (`T_KEYBOARD_S3_PRO_LCD_DRIVER`, default ST7735), I2C (42/2, ext 6/7), LCD SPI (MOSI 40, SCLK 41, DC 39, RST 38, BL 1), knob (A 4, B 5), LCD 128x128 |
| `T-Keyboard-S3-Pro_Drive/` | STM32 register IDs (`T_KEYBOARD_S3_PRO_*`), `T_Keyboard_S3_Pro_Device_KEY` struct; class is an empty stub |
| `Arduino_DriveBus/` | LILYGO bus lib 1.1.16: `Arduino_HWIIC` I2C wrapper (`IIC_WriteC8D8`, `IIC_ReadC8_Data`, `IIC_Device_7Bit_Scan`) plus drivers for chips not on this board |
| `Arduino_GFX-1.3.7/` | Display lib; `Arduino_GC9107`/`Arduino_ST7735` + `Arduino_HWSPI` used here |
| `USB/` | Espressif USB lib 2.0.0: `USBHIDKeyboard`, `USBHIDConsumerControl`, etc. |
| `lvgl-8.3.5/` | LVGL; project config in `lv_conf.h` |
| `TFT_eSPI-2.5.0/` | Used only by `examples/Lvgl_UI` |

## For AI Agents

### Working In This Directory
- `common` and `T-Keyboard-S3-Pro_Drive` are project code (`common` is upstream-maintained; prefer `-D` overrides to edits).
- Everything else is vendored upstream code. Do not modify or document internally; change via app code or config (`lv_conf.h`, `TFT_eSPI` `User_Setup*.h`) only.
- For Arduino IDE builds these folders are copied into the sketchbook `libraries/`.

## Manual Notes
