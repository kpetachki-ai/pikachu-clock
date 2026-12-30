# Contributing

Bug reports, ideas and pull requests are welcome.

## Reporting a bug
Open an issue with:
- your board model and what you expected to happen
- what happened instead, with a photo of the screen if it helps
- the log: open the serial monitor (`pio device monitor`) and send `l`

Never post your `include/secrets.h`, Wi-Fi details or home coordinates.

## Changing the code
1. Fork the repo and create a branch.
2. Make sure `pio run` builds without errors, and try it on a board if you have one.
3. Open a pull request saying what changed and whether you tested it on hardware.

- Places are listed in `src/location.h`.
- Do not edit `src/assets/sprites.h` by hand. Change `tools/draw_sprites.py` and run it.
- Only contribute artwork you drew yourself. Do not add copied or traced images.
