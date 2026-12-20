# DOOM32 OLED 

**Real DOOM running natively on an ESP32-WROOM-32 with a 0.96-inch monochrome OLED display, without PSRAM.**

Yes. It actually runs DOOM.

## Demo

<video src="Vid_DOOM32.mp4" controls width="100%">
  Your browser does not support embedded videos.
</video>

[Watch demo video (Vid_DOOM32.mp4)](Vid_DOOM32.mp4)

## Overview

DOOM32 OLED is a hardware adaptation of [HenrysCat/cyd-doom](https://github.com/HenrysCat/cyd-doom), based on GBADoom and PrBoom.

The original project targets the ESP32 Cheap Yellow Display with a 320×240 SPI screen.

This version replaces the display driver with an SSD1306 OLED implementation, allowing the game to run on an ESP32 OLED-0.96 V3.0 board.

The DOOM engine runs directly on the ESP32. No external computer, video streaming, or emulation server is required.

## Hardware

| Component | Specification |
|---|---|
| Board | ideaSpark ESP32 OLED-0.96 V3.0 |
| MCU | ESP32-D0WD-V3 |
| CPU | Dual-core Xtensa LX6, 240 MHz |
| Flash | 8 MB |
| PSRAM | None |
| Display | SSD1306 OLED |
| Resolution | 128×64 monochrome |
| Display interface | I²C |
| I²C address | 0x3C |
| SDA | GPIO21 |
| SCL | GPIO22 |
| USB-UART | CH340 |

No additional display hardware is required.

## Performance

Observed during testing:

| Metric | Result |
|---|---|
| Engine frame updates | Approximately 27–30 FPS |
| Free heap during runtime | Approximately 82 KB |
| Original framebuffer | 240×160, 8-bit indexed |
| OLED framebuffer | 128×64, 1-bit |
| WAD size | 3,042,648 bytes |

The reported FPS measures engine frame updates, not independently measured OLED refresh performance.

## Features

- Native GBADoom engine
- No external PSRAM required
- DOOM Shareware 1.9 support
- SSD1306 OLED rendering
- Bayer 4×4 dithering
- Framebuffer scaling
- Serial keyboard input
- Onboard BOOT button support
- Flash-mapped game resources

## Software Requirements

Development environment:

- Kali Linux
- Visual Studio Code
- Python 3
- PlatformIO Core
- Wine
- Git

PlatformIO configuration:

- Platform: `espressif32@6.9.0`
- Board: `esp32dev`
- Framework: Arduino
- CPU frequency: 240 MHz
- Flash size: 8 MB

Libraries:

- Adafruit GFX Library
- Adafruit SSD1306

## Building

Clone the upstream project:

`git clone https://github.com/HenrysCat/cyd-doom.git`

The OLED modifications are maintained separately in the `oled-port` branch of the local project.

After applying the OLED modifications, build using:

`pio run -e cyd`

The resulting firmware is located at:

`.pio/build/cyd/firmware.bin`

## Flashing Firmware

Connect the ESP32 through USB.

Check the available serial port:

`ls /dev/ttyUSB*`

Upload the firmware:

`pio run -e cyd -t upload`

The port may change between `/dev/ttyUSB0` and `/dev/ttyUSB1` after reconnecting the device.

## Preparing DOOM WAD

The project uses DOOM Shareware 1.9.

Original IWAD:

`DOOM1.WAD`

Verified MD5:

`f0cefca49926d00903cf57551d901abe`

Convert the WAD using GbaWadUtil:

`wine tools/GbaWadUtil/GbaWadUtil.exe -in DOOM1.WAD -out doom1_gba.wad`

Trim the converted WAD:

`python3 tools/wadtrim.py trim doom1_gba.wad doom1_cyd.wad --limit 0x2E8000 --drop-maps E1M6,E1M7,E1M9`

The resulting WAD is approximately 3 MB.

Flash the game data:

`python3 tools/flashwad.py --port /dev/ttyUSB0`

Adjust the serial port if necessary.

## Flash Layout

| Partition | Offset | Size |
|---|---|---|
| Application | 0x10000 | 1 MB |
| Save data | 0x110000 | 32 KB |
| WAD | 0x118000 | 2.9 MB |

The project uses a custom partition table.

## Controls

Controls are sent over USB Serial at 115200 baud.

| Key | Action |
|---|---|
| W | Move forward |
| S | Move backward |
| A | Turn left |
| D | Turn right |
| Q / E | Strafe |
| F | Fire |
| Space | Use / Confirm |
| M | Menu |
| T | Automap |

Open a serial terminal:

`python3 -m serial.tools.miniterm /dev/ttyUSB0 115200`

Exit miniterm using `Ctrl+]`.

## Known Limitations

### Display readability

The 128×64 monochrome display makes the original DOOM interface difficult to read.

Menus, small sprites, and dark environments can be difficult to distinguish.

### No PSRAM

The project operates entirely within the ESP32's internal memory.

Memory-intensive modifications may cause allocation failures.

### USB connection

During testing, the CH340 USB-UART connection occasionally disconnected and reconnected under a different device name.

Linux reported USB protocol errors.

### Controls

Serial keyboard input works, but individual keypresses are released automatically after approximately 180 ms.

Continuous movement requires repeated input.

### Game data

The trimmed Shareware WAD excludes E1M6, E1M7, and E1M9.

## Future Improvements

- Improve monochrome contrast and dithering
- Optimize OLED rendering
- Add automatic E1M1 startup
- Implement Wi-Fi-based controls
- Improve menu readability
- Investigate physical button controls
- Measure actual OLED refresh performance

## Credits

**Hardware adaptation:** Abdulatif Yusupov

**Original ESP32 port:** HenrysCat/cyd-doom

**Game engine:** GBADoom / PrBoom

**Original game:** DOOM by id Software

This project is an experimental hardware adaptation of existing open-source software.

Original source-code licenses and copyright notices must be preserved.

DOOM game assets are not included in the source repository.

## Final Result

Real DOOM was successfully compiled and executed on an ESP32-WROOM-32 without PSRAM.

The game displayed its original graphics on a 128×64 SSD1306 OLED and reported approximately 27–30 engine frame updates per second.

**It runs DOOM. 💀**
