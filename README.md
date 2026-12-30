# Pikachu weather clock

An unofficial, fan-made desk clock with weather, pixel art and two mini-games, for the
Waveshare ESP32-C6-Touch-LCD-1.47.

![Sprites](docs/sprites.png)

## Features
- Clock with date and temperature, and a dimmed night theme from 22:00 to 07:00
- Tomorrow's weather and a 7-day forecast from Open-Meteo, no API key needed
- Location picker with 26 cities, which also sets the time zone
- Pika Dash (tap to jump) and Volt Leap (idle jumping companion, progress saved on the board)
- Event log on internal flash: send `l` in the serial monitor to print it

## What you need
- Waveshare ESP32-C6-Touch-LCD-1.47 (172x320 screen, AXS5106L touch)
- A USB data cable and a 2.4 GHz Wi-Fi network
- [PlatformIO](https://platformio.org/install)
- Optional: a microSD card, used to keep the last forecast
- Optional: a 3D printer for the case

## 3D-printed case
[![Case](enclosure/images/front.png)](enclosure/README.md)

Print files, the editable design and instructions are in [enclosure/](enclosure/README.md).

## Install
The first upload formats the board's data partition. Back up the board first if it holds anything you need.

1. Download the code:
   ```sh
   git clone https://github.com/kpetachki-ai/pikachu-clock.git
   cd pikachu-clock
   ```
2. Create your settings file, then add your Wi-Fi name and password to it:
   ```sh
   cp include/secrets.example.h include/secrets.h
   ```
   You can also add your own place there (`HOME_...`). It appears first in the location list.
   Git ignores `secrets.h`, so it is not uploaded.
3. Check `upload_port` and `monitor_port` in `platformio.ini`. They are set to `/dev/ttyACM0` (Linux).
   On Windows use something like `COM3`; on macOS, `/dev/cu.usbmodem...`.
4. Plug in the board and run:
   ```sh
   pio run -t upload
   ```

## Controls
| Where | Action |
|---|---|
| Most screens | Tap: next screen. Swipe: previous or next. Hold: brightness |
| Artwork | Swipe: change picture |
| Details | Hold: open the location list |
| Location list | Swipe: browse. Tap: choose. Hold: cancel |
| Pika Dash | Tap: jump. Swipe right: Volt Leap. Swipe left or hold: clock |
| Volt Leap | Tap: press buttons. Swipe: leave. Hold: repeat the two-dot touch setup |

## Troubleshooting
- **Bolt icon blinks grey:** no Wi-Fi. Check `include/secrets.h` and that the network is 2.4 GHz.
- **Weather keeps loading:** it retries every 30 seconds. Send `l` in `pio device monitor` to see why.
- **Upload cannot find the board:** check the cable carries data and the port in `platformio.ini`.

## Status
The location picker and pixel art are new. They compile, but have not yet been tested on a board.

## Privacy
The clock sends the chosen coordinates to Open-Meteo to get the forecast, and gets the time from
`pool.ntp.org` and `time.google.com`. The weather server's certificate is not checked.

## Project layout
| Path | Contents |
|---|---|
| `src/main.cpp` | Setup, Wi-Fi, weather |
| `src/ui.h` | Screens and touch |
| `src/location.h` | Places and time zones |
| `src/game.h`, `src/game_volt_leap.cpp` | Games |
| `enclosure/` | 3D-printed case |
| `tools/draw_sprites.py` | Draws the sprites and writes `src/assets/sprites.h` (needs Pillow) |

## Contributing
See [CONTRIBUTING.md](CONTRIBUTING.md).

## Credits
- Weather data by [Open-Meteo.com](https://open-meteo.com/) (CC BY 4.0)
- Libraries: Arduino_GFX, Adafruit GFX, Adafruit ST7735/ST7789 and ArduinoJson, under their own licences

## Licence and trademarks
The code is under the [MIT License](LICENSE). The licence does not cover the Pokémon characters or names.

This is a non-commercial fan project. Pokémon and its characters belong to Nintendo, Creatures Inc.,
GAME FREAK inc. and The Pokémon Company. This project is not affiliated with or endorsed by them.
