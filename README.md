# DOOM32 OLED

**Real DOOM running natively on an ESP32-WROOM-32 with a 0.96" monochrome OLED, without PSRAM.**

Yes. It actually runs DOOM.

## Demo

<video src="Vid_DOOM32.mp4" controls width="100%">
  Your browser does not support embedded videos.
</video>

[Watch demo video](Vid_DOOM32.mp4)

## Overview

Hardware adaptation of [HenrysCat/cyd-doom](https://github.com/HenrysCat/cyd-doom) (based on GBADoom / PrBoom) for the ideaSpark ESP32 OLED-0.96 V3.0 board.

The original project targets a 320×240 SPI display. This version replaces the display driver with SSD1306 OLED support. The engine runs fully on the ESP32 — no external PC or streaming required.

**~27–30 FPS** engine updates · **~82 KB** free heap

## Hardware

| Component       | Specification                  |
|-----------------|--------------------------------|
| Board           | ideaSpark ESP32 OLED-0.96 V3.0 |
| MCU             | ESP32-D0WD-V3                  |
| CPU             | Dual-core Xtensa LX6 @ 240 MHz |
| Flash           | 8 MB                           |
| PSRAM           | None                           |
| Display         | SSD1306 OLED 128×64            |
| Interface       | I²C (SDA=GPIO21, SCL=GPIO22)   |
| I²C address     | 0x3C                           |

## Features

- Native GBADoom engine
- No PSRAM required
- DOOM Shareware 1.9 support
- Bayer 4×4 dithering + framebuffer scaling
- Serial keyboard input
- Onboard BOOT button support
- Flash-mapped WAD

## Controls

Serial (115200 baud):

| Key     | Action          |
|---------|-----------------|
| W / S   | Forward / Back  |
| A / D   | Turn            |
| Q / E   | Strafe          |
| F       | Fire            |
| Space   | Use / Confirm   |
| M       | Menu            |
| T       | Automap         |

```bash
python3 -m serial.tools.miniterm /dev/ttyUSB0 115200
```

## Build & Flash

```bash
# Build
pio run -e cyd

# Flash firmware
pio run -e cyd -t upload

# Prepare & flash WAD (DOOM1.WAD Shareware 1.9)
wine tools/GbaWadUtil/GbaWadUtil.exe -in DOOM1.WAD -out doom1_gba.wad
python3 tools/wadtrim.py trim doom1_gba.wad doom1_cyd.wad --limit 0x2E8000 --drop-maps E1M6,E1M7,E1M9
python3 tools/flashwad.py --port /dev/ttyUSB0
```

Custom partition table is used (app 1 MB + save 32 KB + WAD ~2.9 MB).

## Notes

- 128×64 monochrome makes menus and dark areas hard to read
- Serial keys auto-release after ~180 ms (hold requires repeats)
- Trimmed WAD excludes E1M6, E1M7, E1M9
- CH340 sometimes reconnects under a different `/dev/ttyUSB*` name

## Credits

**Hardware adaptation:** Abdulatif Yusupov  
**Original ESP32 port:** [HenrysCat/cyd-doom](https://github.com/HenrysCat/cyd-doom)  
**Engine:** GBADoom / PrBoom  
**Game:** DOOM by id Software

DOOM assets are not included. Original licenses must be preserved.
