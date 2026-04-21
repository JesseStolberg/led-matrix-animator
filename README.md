# matrix-animator

ESP32-S3 firmware that drives a dual-sided 8×8 LED matrix display over SPI. Designed for a helmet with 7 panels per side (14 total), displaying animated eyes, a nose, and scrolling icons.

## Hardware

- **MCU:** ESP32-S3
- **Panels:** 14× 8×8 LED matrix modules (MAX7219-compatible), 7 per side
- **Interface:** SPI (SPI2_HOST), 8 MHz clock

| Pin | GPIO | Function |
|-----|------|----------|
| MOSI | 38 | Data |
| CLK | 48 | Clock |
| CS Right | 21 | Right display chip select |
| CS Left | 18 | Left display chip select |

## Project structure

```
├── CMakeLists.txt
├── main/
│   ├── CMakeLists.txt
│   ├── main.c          # SPI init, panel rendering, animation loop
│   └── expressions.h   # Pixel data for eyes, nose, icons, and effects
└── .devcontainer/      # Docker-based ESP-IDF dev environment
```

## Building

**With Dev Container (recommended):** Open in VS Code, select "Reopen in Container", then:

```bash
idf.py build
idf.py -p /dev/ttyACM0 flash
```

**Locally:** Requires [ESP-IDF v5.x](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/) with the `esp32s3` target.

```bash
idf.py set-target esp32s3
idf.py build
idf.py flash
```

## Expressions

Pixel bitmaps are defined in `expressions.h` for both the right and left sides (mirrored). Available patterns: `Eye01/02`, `noseLeft/Right`, `icon01–04`, `Glitch01–04`, `Angry1/2`, `Spooked1/2`.
