# Lvgl_UI

**Parent context:** `../AGENTS.md`
**Generated:** 2026-12-12 · **Updated:** 2026-12-12

## Purpose
Factory LVGL 8.3 demo: Home, Clock, Key_Mode, Keyboard screens rendered on the key LCDs, navigated with keys and knob; includes a dinosaur runner game and HID output. Matches `firmware/...[Lvgl_UI]...bin`.

## Key Files
| File | Description |
|------|-------------|
| `Lvgl_UI.ino` | Entry: hardware init, LVGL display flush/keypad drivers, key/knob loops, I2C task |
| `gui_guider.cpp/.h` | GUI Guider (NXP) generated screen struct `lv_ui` and setup |
| `setup_scr_*.cpp` | Generated per-screen builders |
| `events_init.cpp/.h` | Screen event handlers |
| `widgets_init.cpp/.h`, `custom.cpp/.h` | Widget helpers and custom glue (`custom.h` pulls in `TFT_eSPI`) |
| `google_dinosaur.cpp/.h` | Runner game logic |
| `_N_alpha_*.c`, `_1_gif_*.c` | Generated LVGL image descriptors |
| `lv_font_*.c`, `guider_fonts.h` | Generated fonts |

## Subdirectories
| Directory | Purpose |
|-----------|---------|
| `Google_Dinosaur/` | Game config and sprite headers (`config.h`, `imgData.h`, `gameover.h`, `noInternet.h`) |

## For AI Agents

### Working In This Directory
- Most files are GUI Guider output; prefer changes in `Lvgl_UI.ino`, `custom.cpp`, `events_init.cpp`.
- LVGL config is `libraries/lvgl-8.3.5/lv_conf.h`; build flags `LV_LVGL_H_INCLUDE_SIMPLE`, `LV_USE_DCLOCK`, `LV_USE_CAROUSEL` in `platformio.ini`.

### Testing Requirements
- Compile with `default_envs = Lvgl_UI`, `src_dir = examples/...`.

## Dependencies

### Internal
- `libraries/lvgl-8.3.5`, `libraries/Arduino_GFX-1.3.7`, `libraries/TFT_eSPI-2.5.0`, `libraries/Arduino_DriveBus`, `libraries/USB`

## Manual Notes
