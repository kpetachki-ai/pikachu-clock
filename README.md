# Pikachu weather clock

Firmware for the Waveshare ESP32-C6-Touch-LCD-1.47 (172x320, AXS5106L touch), built with PlatformIO.

## Features
- Clock with date and temperature, night theme from 22:00 to 07:00 with dimmed backlight
- Artwork screen, tomorrow and weekly forecast (Open-Meteo), details
- Pika Dash (tap to jump) and Volt Leap (idle jumping companion, progress saved on the board)
- Audit log on internal flash: send `l` in the serial monitor to print it

## Setup
1. `cp include/secrets.example.h include/secrets.h` and add your Wi-Fi details.
2. Optional: add your own place (`HOME_...`) in the same file. It appears first in the location list.
3. `pio run -t upload`

The first upload formats the data partition for the log. Back up the board first if it holds anything you need.

## Controls
- Tap: next screen. Swipe: previous or next screen (changes picture on the artwork screen).
- Long press: brightness.
- Location: long press on the details screen, then swipe to browse, tap to choose, long press to cancel.
  This sets the weather and the time zone, and is remembered. Edit the list in `src/location.h`.
- Pika Dash: tap to jump; swipe right for Volt Leap, swipe left or long press for the clock.
- Volt Leap: taps press buttons; long press repeats the two-dot touch setup.

## Artwork
![Sprites](docs/sprites.png)

All sprites are pixel art drawn in code by `python3 tools/draw_sprites.py` (needs Pillow).
This is an unofficial fan project. Pokémon and its characters belong to their owners, and this
project is not affiliated with or endorsed by them.
