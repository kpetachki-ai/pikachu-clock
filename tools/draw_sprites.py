#!/usr/bin/env python3
"""Draws every sprite as pixel art from shapes and writes src/assets/sprites.h. Needs Pillow only.

  python3 tools/draw_sprites.py                    write sprites.h
  python3 tools/draw_sprites.py --preview out.png  write a preview sheet only
"""
import sys
from pathlib import Path
from PIL import Image, ImageChops, ImageDraw

OUT = Path(__file__).resolve().parent.parent / "src" / "assets" / "sprites.h"
KEY = 0xF81F
SS = 8  # shapes are drawn oversized, then snapped to the pixel grid

LINE = (62, 34, 24)
YEL, YEL_D = (255, 214, 52), (236, 168, 30)
BROWN, BROWN_D = (150, 84, 34), (112, 60, 26)
RED, RED_D = (230, 62, 44), (180, 40, 36)
WHITE, BLACK = (255, 255, 255), (36, 26, 28)
PINK = (240, 120, 120)


class Grid:
    def __init__(self, w, h):
        self.img = Image.new("RGBA", (w, h), (0, 0, 0, 0))

    def mask(self, *shapes):
        w, h = self.img.size
        big = Image.new("L", (w * SS, h * SS), 0)
        d = ImageDraw.Draw(big)
        for s in shapes:
            if len(s) == 4 and not isinstance(s[0], tuple):  # ellipse: cx, cy, rx, ry
                cx, cy, rx, ry = (v * SS for v in s)
                d.ellipse((cx - rx, cy - ry, cx + rx, cy + ry), fill=255)
            else:
                d.polygon([(x * SS, y * SS) for x, y in s], fill=255)
        return big.resize((w, h), Image.BOX).point(lambda a: 255 if a > 127 else 0)

    def part(self, *shapes, fill, shade=None, line=LINE, lit=(-1, -1)):
        """Filled shape with a one pixel outline and a shaded edge away from the light."""
        m = self.mask(*shapes)
        if line:
            ring = m
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                ring = ImageChops.lighter(ring, self.shift(m, dx, dy))
            self.img.paste(line + (255,), mask=ring)
        self.img.paste(fill + (255,), mask=m)
        if shade:
            inner = ImageChops.darker(m, self.shift(m, lit[0], lit[1]))
            self.img.paste(shade + (255,), mask=ImageChops.subtract(m, inner))
        return m

    def paint(self, clip, *shapes, fill):
        """Colour only the pixels that are inside an earlier part."""
        self.img.paste(fill + (255,), mask=ImageChops.darker(clip, self.mask(*shapes)))

    @staticmethod
    def shift(m, dx, dy):
        out = Image.new("L", m.size, 0)
        out.paste(m, (dx, dy))
        return out

    def dots(self, colour, *pts):
        for x, y in pts:
            if 0 <= x < self.img.width and 0 <= y < self.img.height:
                self.img.putpixel((x, y), colour + (255,))

    def rect(self, x, y, w, h, colour):
        self.dots(colour, *((x + i, y + j) for i in range(w) for j in range(h)))


# ---------------------------------------------------------------- Pikachu

def ear(g, base1, base2, tip, bulge):
    m = g.part((base1, bulge[0], tip, bulge[1], base2), fill=YEL, shade=YEL_D)
    # dark tip: the outer 38% of the ear
    mid = ((base1[0] + base2[0]) / 2, (base1[1] + base2[1]) / 2)
    cut = (tip[0] + (mid[0] - tip[0]) * .38, tip[1] + (mid[1] - tip[1]) * .38)
    ax, ay = tip[0] - mid[0], tip[1] - mid[1]
    n = (-ay, ax)
    g.paint(m, ((cut[0] + n[0], cut[1] + n[1]), (cut[0] - n[0], cut[1] - n[1]),
                (cut[0] - n[0] + ax, cut[1] - n[1] + ay), (cut[0] + n[0] + ax, cut[1] + n[1] + ay)), fill=BLACK)


def tail(g, x, y, flip=1):
    """Lightning tail; x, y is where it joins the body."""
    p = lambda dx, dy: (x + dx * flip, y + dy)
    m = g.part((p(0, 0), p(6, -2), p(4, -6), p(10, -8), p(8, -13), p(17, -20), p(19, -10),
                p(13, -8), p(14, -3), p(8, -1), p(9, 3), p(0, 4)), fill=YEL, shade=YEL_D)
    g.paint(m, (p(-1, -3), p(6, -3), p(6, 5), p(-1, 5)), fill=BROWN)


def face(g, cx, cy, mood="happy"):
    for s in (-1, 1):
        g.part((cx + s * 8.6 + .5, cy + 4.5, 2.4, 2.4), fill=RED, shade=RED_D, line=None)
    lx, rx = cx - 6, cx + 4
    if mood == "joy":  # eyes squeezed shut in a smile
        for x in (lx, rx):
            g.dots(BLACK, (x - 1, cy + 1), (x, cy), (x + 1, cy - 1), (x + 2, cy), (x + 3, cy + 1))
    else:
        for x in (lx, rx):
            g.rect(x, cy - 2, 3, 4, BLACK)
            g.dots(WHITE, (x + 1, cy - 2), (x, cy - 1))
            g.dots(WHITE, (x, cy - 2))
    g.dots(BLACK, (cx, cy + 2))
    if mood == "calm":
        g.dots(LINE, (cx - 2, cy + 4), (cx - 1, cy + 5), (cx, cy + 4), (cx + 1, cy + 5), (cx + 2, cy + 4))
    else:
        g.rect(cx - 2, cy + 4, 5, 1, LINE)
        g.rect(cx - 1, cy + 5, 3, 2, RED_D)
        g.dots(PINK, (cx, cy + 6))
        g.dots(LINE, (cx - 2, cy + 5), (cx + 2, cy + 5), (cx - 1, cy + 7), (cx, cy + 7), (cx + 1, cy + 7))


def front(g, cx, top, arms="down", mood="happy", ears="up", legs="sit"):
    """Front view. Head centre is (cx, top + 20)."""
    hy = top + 20
    tail(g, cx + 8, top + 36)
    if ears == "up":
        ear(g, (cx - 9, hy - 5), (cx - 3, hy - 8), (cx - 12, top), ((cx - 13.5, hy - 12), (cx - 6, hy - 14)))
        ear(g, (cx + 4, hy - 8), (cx + 10, hy - 5), (cx + 13, top), ((cx + 7, hy - 14), (cx + 14.5, hy - 12)))
    else:  # one ear flopped sideways
        ear(g, (cx - 10, hy - 3), (cx - 6, hy - 8), (cx - 21, hy - 9), ((cx - 15, hy - 3), (cx - 14, hy - 10)))
        ear(g, (cx + 7, hy - 8), (cx + 11, hy - 3), (cx + 22, hy - 9), ((cx + 15, hy - 10), (cx + 16, hy - 3)))
    # feet
    if legs == "sit":
        for s in (-1, 1):
            g.part((cx + .5 + s * 7, top + 43, 4.2, 2.2), fill=YEL, shade=YEL_D)
    elif legs == "stand":
        for s in (-1, 1):
            g.part((cx + .5 + s * 5, top + 43.4, 3.8, 1.9), fill=YEL, shade=YEL_D)
    else:  # kicked out in a jump
        g.part((cx - 8, top + 41, 3.4, 2.6), fill=YEL, shade=YEL_D)
        g.part((cx + 9, top + 40, 3.4, 2.6), fill=YEL, shade=YEL_D)
    g.part((cx + .5, top + 34, 9.4 if legs == "sit" else 8.2, 9), fill=YEL, shade=YEL_D)
    if legs == "sit":
        for s in (-1, 1):
            g.dots(LINE, (cx + s * 8, top + 43), (cx + s * 6, top + 43))
    # arms
    for s in (-1, 1):
        up = arms == "up" or (arms == "wave" and s < 0)
        if up:
            g.part(((cx + .5 + s * 6, top + 32), (cx + .5 + s * 8, top + 36), (cx + .5 + s * 16, top + 28),
                    (cx + .5 + s * 14, top + 25)), (cx + .5 + s * 15, top + 26.5, 2, 2), fill=YEL, shade=YEL_D)
        else:
            g.part((cx + .5 + s * 5.5, top + 33.5, 2.2, 3.6), fill=YEL, shade=YEL_D)
    g.part((cx + .5, hy, 12, 10), fill=YEL, shade=YEL_D)
    face(g, cx, hy + 1, mood)


def spark(g, x, y, c=WHITE):
    g.dots(c, (x, y - 2), (x, y - 1), (x, y), (x, y + 1), (x, y + 2), (x - 2, y), (x - 1, y), (x + 1, y), (x + 2, y))


def bolt(g, x, y):
    g.part(((x + 4, y), (x, y + 5), (x + 2.5, y + 5), (x + 1, y + 10), (x + 6, y + 4), (x + 3.5, y + 4), (x + 6, y)),
           fill=(255, 246, 120))


def sit():
    g = Grid(48, 47)
    front(g, 19, 1, mood="calm")
    return g


def wave():
    g = Grid(48, 47)
    front(g, 19, 1, arms="wave", legs="stand")
    return g


def cap():
    g = Grid(48, 47)
    front(g, 19, 1)
    blue, blue_d = (52, 110, 214), (34, 76, 160)
    m = g.part(((8, 17), (8.5, 12), (12, 9), (19.5, 7.6), (27, 9), (30.5, 12), (31, 17)), fill=blue, shade=blue_d)
    g.paint(m, ((14, 6), (25, 6), (24, 18), (15, 18)), fill=WHITE)
    g.part((19.5, 17, 13, 1.7), fill=blue_d)
    g.dots(YEL_D, (20, 10), (19, 11), (18, 12), (19, 12), (20, 12), (21, 12), (20, 13), (19, 14))
    return g


def leap():
    g = Grid(48, 47)
    front(g, 20, 1, arms="up", mood="joy", legs="jump")
    bolt(g, 0, 33)
    bolt(g, 38, 34)
    return g


def sparkle():
    """Close-up of the face."""
    g = Grid(53, 46)
    cx, cy = 26, 29
    ear(g, (12, 20), (20, 14), (4, 1), ((4, 11), (13, 7)))
    ear(g, (33, 14), (41, 20), (49, 1), ((40, 7), (49, 11)))
    g.part((26.5, 44, 14, 8), fill=YEL, shade=YEL_D)
    g.part((26.5, 29, 20, 15.5), fill=YEL, shade=YEL_D)
    for s in (-1, 1):
        g.part((26.5 + s * 14.5, 35, 3.8, 3.8), fill=RED, shade=RED_D, line=None)
        x = 26.5 + s * 9
        m = g.part((x, 27, 4.2, 5.2), fill=BLACK, line=None)
        g.paint(m, (x, 31, 3.2, 2.2), fill=BROWN)
        g.paint(m, (x - 1.4, 24.6, 1.8, 1.8), fill=WHITE)
        g.paint(m, (x + 1.8, 29, 1, 1), fill=WHITE)
    g.rect(cx - 1, 32, 3, 1, BLACK)
    g.dots(BLACK, (cx, 33))
    m = g.part(((cx - 4, 36), (cx + 5, 36), (cx + 3, 41), (cx - 2, 41)), fill=RED_D)
    g.paint(m, (cx + .5, 41, 2.6, 2), fill=PINK)
    spark(g, 25, 5)
    spark(g, 3, 22)
    spark(g, 50, 24)
    return g


def dash():
    """Running, side view, facing right."""
    g = Grid(46, 40)
    m = g.part(((13, 26), (9, 22), (11, 20), (5, 17), (7, 14), (0.5, 9), (2, 2), (12, 11), (10, 14),
                (16, 17), (14, 20), (18, 23)), fill=YEL, shade=YEL_D)
    g.paint(m, ((8, 19), (19, 19), (19, 28), (8, 28)), fill=BROWN)
    ear(g, (24, 12), (28, 8), (12, 2), ((17, 9), (20, 3)))
    g.part(((14, 30), (18, 33), (10, 38), (7, 36)), (8.5, 36.5, 2.2, 1.8), fill=YEL_D)       # far leg
    g.part(((28, 28), (31, 25), (38, 29), (37, 32)), (37.5, 30.5, 1.9, 1.9), fill=YEL_D)     # far arm
    m = g.part((21, 27, 10.5, 7), fill=YEL, shade=YEL_D)
    g.paint(m, ((14, 19), (16, 19), (17, 24), (15, 24)), ((18.5, 19), (20.5, 19), (21, 23.5), (19.5, 23.5)), fill=BROWN)
    g.part(((18, 30), (24, 30), (29, 36), (26, 38)), (28.5, 37, 2.8, 1.6), fill=YEL, shade=YEL_D)
    g.part((31.5, 17.5, 10.5, 9), fill=YEL, shade=YEL_D)
    ear(g, (28, 11), (34, 9), (24, 0.5), ((23, 7), (30, 3)))
    g.part((30.5, 22, 2.3, 2.3), fill=RED, shade=RED_D, line=None)
    g.rect(35, 14, 3, 4, BLACK)
    g.dots(WHITE, (36, 14), (35, 14), (35, 15))
    g.dots(BLACK, (41, 18))
    g.rect(35, 21, 4, 1, LINE)
    g.dots(LINE, (39, 20), (35, 22), (38, 22), (36, 23), (37, 23))
    g.dots(RED_D, (36, 22), (37, 22))
    return g


def hero():
    """Small runner for the games."""
    g = Grid(22, 23)
    m = g.part(((6, 16), (3, 13), (5, 11), (1, 8), (1.5, 3), (7, 8), (6, 10), (9, 12), (9, 15)), fill=YEL, shade=YEL_D)
    g.paint(m, ((4, 12.5), (10, 12.5), (10, 18), (4, 18)), fill=BROWN)
    m = g.part(((9, 8), (12, 6), (8, 1), (6, 1), (7, 5)), fill=YEL)
    g.paint(m, ((5, 0), (10, 0), (8, 3.4), (5, 3.4)), fill=BLACK)
    m = g.part(((13, 6), (17, 6), (16, 1), (14, 1)), fill=YEL)
    g.paint(m, ((12, 0), (18, 0), (18, 3), (12, 3)), fill=BLACK)
    g.part((6.5, 20.6, 2, 1.3), fill=YEL_D)
    g.part((14.5, 20.6, 2.2, 1.3), fill=YEL, shade=YEL_D)
    g.part((10.5, 17, 5.2, 3.6), fill=YEL, shade=YEL_D)
    g.part((14, 10.5, 6, 5), fill=YEL, shade=YEL_D)
    g.rect(16, 8, 2, 3, BLACK)
    g.dots(WHITE, (16, 8))
    g.rect(12, 12, 2, 2, RED)
    g.dots(LINE, (17, 13), (18, 12), (16, 13))
    return g


def head(w=20):
    """Tiny face icon."""
    g = Grid(20, 18)
    for pts, tip in ((((3, 8), (7, 6), (3, 1), (1, 1), (1, 5)), ((0, 0), (6, 0), (4, 3.2), (0, 3.2))),
                     (((13, 6), (17, 8), (19, 5), (19, 1), (17, 1)), ((14, 0), (20, 0), (20, 3.2), (16, 3.2)))):
        m = g.part(pts, fill=YEL)
        g.paint(m, tip, fill=BLACK)
    g.part((10, 11, 8, 6), fill=YEL, shade=YEL_D)
    for x in (6, 12):
        g.rect(x, 9, 2, 3, BLACK)
        g.dots(WHITE, (x, 9))
    g.rect(3, 12, 2, 2, RED)
    g.rect(15, 12, 2, 2, RED)
    g.dots(LINE, (8, 13), (9, 14), (10, 14), (11, 13))
    return g


def evening():
    """Full-height sunset scene."""
    g = Grid(48, 86)
    sky = [(58, 44, 104), (92, 58, 126), (142, 74, 134), (198, 96, 122), (240, 134, 98), (252, 178, 96)]
    for y in range(86):
        band = min(y / 11, len(sky) - 1)
        i = int(band)
        for x in range(48):  # dithered steps between the sky bands
            f = band - i
            step = ((x % 2) * 2 + (y % 2) * (3 - 4 * (x % 2))) / 4 + .125
            g.dots(sky[min(i + (f > step), len(sky) - 1)], (x, y))
    g.dots((255, 244, 200), (6, 6), (17, 12), (40, 5), (30, 18), (9, 22), (43, 24), (24, 4))
    g.part((37, 14, 5, 5), fill=(255, 240, 190), line=None)
    g.paint(g.mask((37, 14, 5, 5)), (39.5, 12.5, 4.6, 4.6), fill=sky[1])
    g.part((24, 58, 11, 11), fill=(255, 226, 130), line=None)
    g.part((8, 80, 26, 18), fill=(74, 70, 110), line=None)
    g.part((44, 82, 24, 18), fill=(62, 58, 98), line=None)
    g.part((24, 92, 40, 20), fill=(44, 84, 66), shade=(70, 118, 78), line=None, lit=(0, 1))
    # small Pikachu on the hill, watching the sun
    x, y = 12, 50
    s = hero_front()
    g.img.alpha_composite(s.img, (x, y))
    for fx, fy in ((4, 78), (41, 76), (36, 82), (9, 83), (44, 68), (4, 66)):
        g.dots((255, 244, 140), (fx, fy))
    for tx in range(1, 48, 5):
        g.dots((90, 146, 88), (tx, 84 - tx % 3), (tx + 1, 83 - tx % 3))
    return g


def hero_front():
    """Small sitting Pikachu used in the evening scene and as an icon."""
    g = Grid(24, 26)
    m = g.part(((15, 21), (18, 19), (17, 17), (20, 15), (19, 12), (23, 9), (23, 14), (21, 16), (22, 18),
                (19, 20), (19, 22), (15, 23)), fill=YEL, shade=YEL_D)
    g.paint(m, ((14, 19.5), (19, 19.5), (19, 24), (14, 24)), fill=BROWN)
    h = head()
    for sx in (-1, 1):
        g.part((10 + sx * 4, 24, 2.6, 1.2), fill=YEL, shade=YEL_D)
    g.part((10, 19.5, 5.6, 5), fill=YEL, shade=YEL_D)
    g.dots(LINE, (6, 19), (7, 20), (13, 19), (12, 20))
    g.img.alpha_composite(h.img, (0, 0))
    return g


# ------------------------------------------------- runner obstacles (19 x 18)

def eyes(g, lx, rx, y, h=2, c=BLACK):
    for x in (lx, rx):
        g.rect(x, y, 1, h, c)


def charmander():
    g = Grid(18, 18)
    o, od, cream = (246, 138, 58), (208, 100, 40), (255, 226, 150)
    g.part(((10, 14), (15, 12), (15, 8), (17, 8), (17, 14), (11, 17)), fill=o, shade=od)
    g.part((15.5, 5, 1.6, 2.8), fill=(255, 210, 60), line=(220, 60, 30))
    g.part((5, 16, 2, 1), (10, 16, 2, 1), fill=o)
    m = g.part((7.5, 12.5, 4, 4), fill=o, shade=od)
    g.paint(m, (7, 13.5, 2.3, 3.2), fill=cream)
    g.part((7, 5.5, 5, 4.4), fill=o, shade=od)
    eyes(g, 4, 9, 4, 3)
    g.rect(5, 8, 4, 1, LINE)
    return g


def squirtle():
    g = Grid(19, 18)
    b, bd = (126, 196, 226), (82, 150, 190)
    g.part((15, 14, 2.6, 2.6), fill=b, shade=bd)
    g.part((10.5, 12, 5.2, 4.6), fill=(170, 104, 48), shade=(126, 74, 36))
    g.part((5, 16, 2, 1), (11, 16, 2, 1), fill=b)
    g.part((8, 12.5, 3.6, 3.8), fill=(250, 222, 140), shade=(222, 184, 100))
    g.dots((200, 156, 80), (6, 12), (7, 12), (8, 12), (9, 12), (8, 14), (8, 13))
    g.part((3.8, 11.5, 1.6, 1.3), fill=b)
    g.part((8, 5.5, 5.4, 4.5), fill=b, shade=bd)
    eyes(g, 5, 10, 4, 3)
    g.dots(LINE, (6, 8), (7, 9), (8, 9), (9, 8))
    return g


def bulbasaur():
    g = Grid(19, 17)
    t, td, leaf, leafd = (124, 206, 178), (82, 160, 140), (92, 170, 78), (60, 128, 58)
    g.part(((8, 9), (7, 4), (12.5, 1), (18, 5), (17, 10)), fill=leaf, shade=leafd)
    g.dots(leafd, (12, 2), (12, 3), (11, 4), (11, 5), (14, 4), (15, 6))
    g.part((14, 14, 2, 2.4), (5, 14.5, 2, 1.9), fill=t, shade=td)
    g.part((11.5, 11.5, 6, 3.6), fill=t, shade=td)
    g.part(((2, 7), (2, 3), (5, 6)), ((8, 6), (11, 4), (11, 8)), fill=t)
    g.part((6.5, 9.5, 5.4, 4), fill=t, shade=td)
    eyes(g, 3, 9, 8, 2, (190, 40, 50))
    g.dots(td, (6, 6), (7, 7), (12, 11), (14, 12))
    g.rect(4, 12, 5, 1, LINE)
    return g


def meowth():
    g = Grid(18, 18)
    c, cd = (246, 226, 170), (214, 186, 126)
    g.part(((11, 14), (14, 13), (14, 8), (16, 8), (16.5, 14), (12, 16)), fill=c)
    g.dots(BROWN, (14, 8), (15, 8), (14, 9), (15, 9))
    g.part((5.5, 16, 2, 1), (10.5, 16, 2, 1), fill=BROWN)
    g.part((8, 13, 3.2, 3.6), fill=c, shade=cd)
    g.part(((2, 5), (2, 0.8), (6, 3)), ((10, 3), (14, 0.8), (14, 5)), fill=BLACK)
    g.part((8, 6.5, 6.2, 4.3), fill=c, shade=cd)
    g.part((8, 2.8, 1.3, 2), fill=(255, 208, 50))
    eyes(g, 5, 10, 6, 2)
    g.dots(LINE, (0, 6), (0, 9), (16, 6), (16, 9), (7, 9), (8, 9), (9, 9))
    return g


def psyduck():
    g = Grid(16, 18)
    y, yd, bill = (250, 208, 84), (218, 166, 50), (250, 232, 180)
    g.part((5, 16.2, 2.4, .9), (11, 16.2, 2.4, .9), fill=bill)
    g.part((8, 12.5, 4.6, 3.9), fill=y, shade=yd)
    g.part((8, 6, 5.2, 4), fill=y, shade=yd)
    g.dots(BLACK, (8, 0), (8, 1), (6, 0), (7, 1), (10, 0), (9, 1))
    for x in (4, 10):
        g.rect(x, 4, 2, 2, WHITE)
        g.dots(BLACK, (x + (x < 8), 5))
    g.part((8, 8.5, 3.4, 1.5), fill=bill, shade=(222, 196, 130))
    g.part((1.9, 6, 1, 2.6), (14.1, 6, 1, 2.6), fill=y)  # paws on its head
    return g


def jigglypuff():
    g = Grid(19, 18)
    p, pd = (250, 178, 200), (222, 134, 166)
    g.part(((2, 6), (2.4, 1), (7, 4)), ((12, 4), (16.6, 1), (17, 6)), fill=p)
    g.dots(BLACK, (3, 3), (3, 4), (15, 3), (15, 4))
    g.part((5.5, 16, 2.4, 1), (13.5, 16, 2.4, 1), fill=p)
    g.part((9.5, 9.5, 7.6, 6.6), fill=p, shade=pd)
    for x in (4, 11):
        g.rect(x, 7, 4, 4, WHITE)
        g.rect(x + 1, 7, 2, 4, (50, 150, 200))
        g.dots(WHITE, (x + 1, 7))
    g.part((9.5, 4, 2.6, 2), fill=p, shade=pd)
    g.dots(LINE, (8, 13), (9, 14), (10, 13))
    return g


def gengar():
    g = Grid(19, 18)
    v, vd = (124, 92, 170), (88, 62, 130)
    g.part(((2, 8), (1.6, 1), (7, 4)), ((12, 4), (17.4, 1), (17, 8)),
           ((6, 4), (7.5, 1.4), (9.5, 3), (11.5, 1.4), (13, 4)), fill=v, line=(48, 32, 76))
    g.part((5, 16, 2.4, 1), (14, 16, 2.4, 1), fill=v, line=(48, 32, 76))
    g.part((9.5, 10, 7.8, 6.2), fill=v, shade=vd, line=(48, 32, 76))
    for s, x in ((1, 4), (-1, 14)):
        g.dots((236, 50, 60), (x, 6), (x, 7), (x + s, 7), (x + s, 8), (x + 2 * s, 8), (x, 8))
        g.dots(WHITE, (x + s, 8))
    g.rect(5, 11, 9, 2, WHITE)
    g.dots(WHITE, (4, 10), (14, 10))
    g.dots(vd, (7, 11), (7, 12), (9, 11), (9, 12), (11, 11), (11, 12))
    return g


def snorlax():
    g = Grid(19, 18)
    b, bd, cream = (50, 104, 122), (34, 74, 92), (246, 228, 190)
    m = g.part((9.5, 11, 8, 6), fill=b, shade=bd)
    g.paint(m, (9.5, 12, 5.8, 4.8), fill=cream)
    g.part((4.5, 15.6, 2.6, 1.6), (14.5, 15.6, 2.6, 1.6), fill=cream, shade=(210, 184, 140))
    g.part(((4, 4), (4.6, 0.9), (7.4, 2.6)), ((11.6, 2.6), (14.4, 0.9), (15, 4)), fill=b)
    m = g.part((9.5, 5, 5.6, 3.6), fill=b, shade=bd)
    g.paint(m, (9.5, 6, 4.4, 2.8), fill=cream)
    g.rect(6, 5, 2, 1, LINE)
    g.rect(11, 5, 2, 1, LINE)
    g.rect(8, 7, 3, 1, LINE)
    g.dots(WHITE, (8, 6), (10, 6))
    return g


# ---------------------------------------------------------------- output

def finish(g, scale):
    img = g.img.crop(g.img.getbbox())
    return img.resize((img.width * scale, img.height * scale), Image.NEAREST)


def rgb565(p):
    if p[3] < 128:
        return KEY
    v = ((p[0] & 0xF8) << 8) | ((p[1] & 0xFC) << 3) | (p[2] >> 3)
    return v ^ 0x20 if v == KEY else v


def build():
    sprites = {
        "spr_sit": finish(sit(), 3), "spr_wave": finish(wave(), 3), "spr_cap": finish(cap(), 3),
        "spr_sparkle": finish(sparkle(), 3), "spr_leap": finish(leap(), 3), "spr_dash": finish(dash(), 3),
        "spr_forest": finish(evening(), 2), "ico_sit": finish(hero_front(), 1),
        "spr_hero": finish(hero(), 2), "ico_head": finish(head(), 2),
    }
    for f in (charmander, squirtle, bulbasaur, meowth, psyduck, jigglypuff, gengar, snorlax):
        sprites["foe_" + f.__name__] = finish(f(), 2)
    return sprites


def write_header(sprites):
    lines = ["// Generated by tools/draw_sprites.py - do not edit", "#pragma once", "#include <Arduino.h>",
             f"#define SPRITE_KEY 0x{KEY:04X}", "struct Sprite { const uint16_t *px; int16_t w, h; };"]
    for name, img in sprites.items():
        data = [rgb565(img.getpixel((x, y))) for y in range(img.height) for x in range(img.width)]
        lines.append(f"static const uint16_t {name}_px[] PROGMEM = {{")
        lines += [",".join(f"0x{v:04X}" for v in data[i:i + 16]) + "," for i in range(0, len(data), 16)]
        lines += ["};", f"static const Sprite {name} = {{{name}_px, {img.width}, {img.height}}};"]
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text("\n".join(lines) + "\n")


def write_preview(sprites, path):
    sheet = Image.new("RGB", (5 * 170, 2 * 185 + 60), (255, 205, 60))
    big = [s for n, s in sprites.items() if not n.startswith("foe_")]
    for i, img in enumerate(big):
        sheet.paste(img, (i % 5 * 170 + (170 - img.width) // 2, i // 5 * 185 + (180 - img.height)), img)
    for i, img in enumerate(s for n, s in sprites.items() if n.startswith("foe_")):
        sheet.paste(img, (i * 105 + 30, 2 * 185 + 50 - img.height), img)
    sheet.resize((sheet.width * 2, sheet.height * 2), Image.NEAREST).save(path)


if __name__ == "__main__":
    art = build()
    for n, s in art.items():
        print(f"{n:15s} {s.width:3d}x{s.height}")
    if len(sys.argv) == 3 and sys.argv[1] == "--preview":
        write_preview(art, sys.argv[2])
    else:
        write_header(art)
