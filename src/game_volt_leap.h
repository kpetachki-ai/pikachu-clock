// "Volt Leap": original idle jumping companion game.
#pragma once
#include <Arduino_GFX_Library.h>

namespace voltleap {

struct Art {
    const uint16_t *px;
    int w, h;
    uint16_t key;
};

void begin(Arduino_Canvas *canvas, Arduino_GFX *panel, Art coach, Art jumper);
void enter();                // screen opened
void leave();                // screen closed: save
void draw(bool night);       // draws and flushes its own changes
void press(int rx, int ry);  // raw touch down (timing game)
void tap(int rx, int ry);    // raw touch released without a swipe
void recalibrate();

}
