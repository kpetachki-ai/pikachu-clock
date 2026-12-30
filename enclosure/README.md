# 3D-printed case

A snap-together case and tilted stand for the Waveshare ESP32-C6-Touch-LCD-1.47.

![Front](images/front.png)

| Back | Side | Parts |
|---|---|---|
| ![Back](images/back.png) | ![Side](images/side.png) | ![Parts](images/parts.png) |

## Files
| File | Use |
|---|---|
| `case.3mf` | All three parts on two plates: case, then stand |
| `frame.stl`, `base.stl`, `stand.stl` | The parts separately, one of each needed |
| `case.scad` | Editable design for [OpenSCAD](https://openscad.org/) |

## Printing
Designed for PLA. Print every part flat, as supplied, without supports.
The design has been printed and fits the board.

## Assembly
1. Put the board in the frame, screen facing the window and USB-C at the slot.
2. Snap the base onto the frame. A small notch on the side opposite the USB-C port lets you open it again.
3. Slide the case onto the stand's dovetail.

## Changing it
Edit the values at the top of `case.scad`:
- `name_text`: engraves a name on the front of the stand
- `clearance`: more or less room around the board
- `extra_back_depth`: try 6 to 8 for the "-M" board with soldered pin headers (not tested)

Then export a part, for example:
```sh
openscad -o stand.stl -D 'part="stand"' case.scad
```
