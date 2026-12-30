#include "game_volt_leap.h"
#include <Preferences.h>

namespace voltleap {
namespace {

const int W = 320, H = 172, MAIN_Y = 24, MAIN_H = 106, BTN_Y = 132;

struct Stats {
    uint16_t generation = 1, foodLevel = 1, trainLevel = 1, leagueTier = 0;
    uint32_t jumpPower = 10, maxJP = 120, coins = 0, bestHeightCm = 0;
} st;

// Maps raw touch to the screen, learned from two dots
struct Cal {
    int16_t ax, ay, bx, by;
    uint8_t swapped, valid;
} cal = {};

enum Mode { CALIBRATE, HOME, SHOP, FEED, TRAIN, JUMP };
Mode mode = HOME;

Arduino_Canvas *g;
Arduino_GFX *panel;
Art coach, jumper;
bool full = true, night = false;
unsigned long modeStart = 0, msgUntil = 0, trainDoneAt = 0;
char msg[48] = "";
int calStep = 0, calX, calY;

struct Berry { int16_t x, y; unsigned long born; bool alive; } berries[3];
float trainPos = 0;
uint32_t jumpCm = 0;
bool jumpSettled = false;

struct Rival { const char *name; uint16_t cm; };
const Rival RIVALS[8] = {{"Pebble Pip", 40}, {"Mossy Moe", 80}, {"Dandy Finch", 130}, {"Bramble Bo", 190},
                         {"Gusty Gale", 260}, {"Comet Cara", 340}, {"Storm Stan", 430}, {"Sky Sovereign", 540}};

constexpr uint16_t rgb(uint8_t r, uint8_t gr, uint8_t b) {
    return ((r & 0xF8) << 8) | ((gr & 0xFC) << 3) | (b >> 3);
}
uint16_t bg() { return night ? rgb(30, 22, 30) : rgb(170, 220, 255); }
uint16_t ink() { return night ? rgb(255, 170, 50) : rgb(50, 35, 30); }
uint16_t card() { return night ? rgb(60, 44, 40) : rgb(255, 248, 215); }

float multiplier() { return 1.0f + 0.25f * (st.generation - 1); }
uint32_t maxFor(int gen) { return 80 + 40 * gen; }
uint32_t foodCost() { return 20 * st.foodLevel; }
uint32_t trainCost() { return 30 * st.trainLevel; }

void save() {
    Preferences p;
    if (!p.begin("voltleap", false)) return;
    p.putBytes("stats", &st, sizeof(st));
    p.putBytes("cal", &cal, sizeof(cal));
    p.end();
}

void load() {
    Preferences p;
    if (!p.begin("voltleap", true)) return;
    if (p.getBytesLength("stats") == sizeof(st)) p.getBytes("stats", &st, sizeof(st));
    if (p.getBytesLength("cal") == sizeof(cal)) p.getBytes("cal", &cal, sizeof(cal));
    p.end();
}

void say(const char *text) {
    strlcpy(msg, text, sizeof(msg));
    msgUntil = millis() + 2200;
}

void setMode(Mode m) {
    mode = m;
    modeStart = millis();
    full = true;
}

void gainJP(uint32_t n) { st.jumpPower = min(st.maxJP, st.jumpPower + n); }

// ---- drawing helpers ----
void text(const char *s, int cx, int y, int size, uint16_t c) {
    g->setTextSize(size);
    g->setTextColor(c);
    g->setCursor(cx - (int)strlen(s) * 3 * size, y);
    g->print(s);
}

void sprite(const Art &a, int x, int y, bool dim) {
    for (int row = 0; row < a.h; row++)
        for (int col = 0; col < a.w; col++) {
            uint16_t c = a.px[row * a.w + col];
            if (c == a.key) continue;
            if (dim) c = (c >> 1) & 0x7BEF;
            g->drawPixel(x + col, y + row, c);
        }
}

void button(int x, int w, const char *label, const char *sub, bool enabled) {
    g->fillRoundRect(x, BTN_Y, w, H - BTN_Y - 2, 10, enabled ? card() : rgb(120, 120, 120));
    text(label, x + w / 2, sub ? BTN_Y + 6 : BTN_Y + 12, 2, ink());
    if (sub) text(sub, x + w / 2, BTN_Y + 26, 1, ink());
}

// Send one landscape rectangle of the canvas to the panel
void push(int x, int y, int w, int h) {
    uint16_t *fb = g->getFramebuffer();
    int nx = H - y - h;
    for (int row = x; row < x + w; row++) panel->draw16bitRGBBitmap(nx, row, fb + row * H + nx, h, 1);
}

void drawHeader() {
    g->fillRect(0, 0, W, MAIN_Y, card());
    char b[64];
    snprintf(b, sizeof(b), "Gen %u  JP %lu/%lu  $%lu  Best %lucm", st.generation, (unsigned long)st.jumpPower,
             (unsigned long)st.maxJP, (unsigned long)st.coins, (unsigned long)st.bestHeightCm);
    text(b, W / 2, 8, 1, ink());
}

void drawButtons() {
    g->fillRect(0, BTN_Y - 2, W, H - BTN_Y + 2, bg());
    if (mode == HOME) {
        button(2, 76, "FEED", nullptr, true);
        button(82, 76, "TRAIN", nullptr, true);
        button(162, 76, "JUMP", night ? "morning" : nullptr, !night);
        button(242, 76, "SHOP", nullptr, true);
    } else if (mode == SHOP) {
        char a[24], b[24];
        snprintf(a, sizeof(a), st.foodLevel < 10 ? "Lv %u  $%lu" : "Lv %u max", st.foodLevel, (unsigned long)foodCost());
        snprintf(b, sizeof(b), st.trainLevel < 10 ? "Lv %u  $%lu" : "Lv %u max", st.trainLevel, (unsigned long)trainCost());
        button(2, 116, "Food", a, st.foodLevel < 10 && st.coins >= foodCost());
        button(122, 116, "Drill", b, st.trainLevel < 10 && st.coins >= trainCost());
        button(242, 76, "BACK", nullptr, true);
    } else if (mode == TRAIN) {
        text("Tap when the marker is in the middle", W / 2, BTN_Y + 14, 1, ink());
    } else if (mode == FEED) {
        text("Tap the berries!", W / 2, BTN_Y + 12, 2, ink());
    }
}

void drawHome() {
    g->fillRect(0, MAIN_Y, W, MAIN_H, bg());
    g->fillRect(0, MAIN_Y + MAIN_H - 8, W, 8, night ? rgb(40, 50, 35) : rgb(90, 180, 80));
    int ground = MAIN_Y + MAIN_H - 6;
    if (night) {
        sprite(coach, 60, ground - coach.h, true);
        text("Z z z", 130, MAIN_Y + 24, 2, ink());
    } else {
        int hop = (int)(fabsf(sinf(millis() / 300.0f)) * 14);
        sprite(coach, 24, ground - coach.h, false);
        sprite(jumper, 90, ground - jumper.h - hop, false);
    }
    char b[40];
    if (st.leagueTier < 8) {
        text("Next rival", 236, MAIN_Y + 16, 1, ink());
        text(RIVALS[st.leagueTier].name, 236, MAIN_Y + 30, 2, ink());
        snprintf(b, sizeof(b), "%u cm", RIVALS[st.leagueTier].cm);
        text(b, 236, MAIN_Y + 52, 2, ink());
    } else {
        text("CHAMPION!", 236, MAIN_Y + 30, 2, ink());
    }
    if (millis() < msgUntil) text(msg, W / 2, MAIN_Y + 4, 1, ink());
}

void spawnBerry(Berry &b) {
    b = {(int16_t)random(24, W - 24), (int16_t)random(MAIN_Y + 16, MAIN_Y + MAIN_H - 16), millis(), true};
}

void drawFeed() {
    g->fillRect(0, MAIN_Y, W, MAIN_H, bg());
    for (auto &b : berries) {
        if (millis() - b.born > 1700) spawnBerry(b);
        if (!b.alive) continue;
        g->fillCircle(b.x, b.y, 11, rgb(220, 40, 110));
        g->fillCircle(b.x - 4, b.y - 4, 3, 0xFFFF);
        g->fillTriangle(b.x, b.y - 10, b.x + 10, b.y - 17, b.x + 3, b.y - 7, rgb(50, 150, 60));
    }
    int left = 8 - (int)((millis() - modeStart) / 1000);
    char s[8];
    snprintf(s, sizeof(s), "%d", max(0, left));
    text(s, W - 14, MAIN_Y + 4, 2, ink());
}

void drawTrain() {
    g->fillRect(0, MAIN_Y, W, MAIN_H, bg());
    sprite(coach, 20, MAIN_Y + 8, night);
    g->fillRoundRect(20, 92, 280, 22, 11, card());
    g->fillRect(130, 92, 60, 22, rgb(255, 200, 40));
    g->fillRect(152, 92, 16, 22, rgb(90, 190, 70));
    if (!trainDoneAt) {
        float t = (millis() - modeStart) % 1400 / 700.0f;
        trainPos = t < 1 ? t : 2 - t;
    }
    g->fillRect(22 + (int)(trainPos * 272), 86, 5, 34, ink());
    if (trainDoneAt) text(msg, W / 2 + 20, MAIN_Y + 24, 2, ink());
}

void settleJump() {
    jumpSettled = true;
    if (jumpCm > st.bestHeightCm) st.bestHeightCm = jumpCm;
    if (st.leagueTier >= 8) {
        say("A champion's leap!");
    } else if (jumpCm >= RIVALS[st.leagueTier].cm) {
        st.coins += 20 * (st.leagueTier + 1);
        st.leagueTier++;
        say("You win! Up a league");
    } else if (st.jumpPower >= st.maxJP) {
        st.generation++;
        st.maxJP = maxFor(st.generation);
        st.jumpPower = 10;
        st.leagueTier = 0;
        say("Retired! New generation");
    } else {
        say("Not yet - feed and train!");
    }
    save();
}

void drawJump() {
    g->fillRect(0, MAIN_Y, W, MAIN_H, bg());
    float rival = st.leagueTier < 8 ? RIVALS[st.leagueTier].cm : 0;
    float scale = (MAIN_H - 44) / max((float)jumpCm, rival) / 1.05f;
    float t = min(1.0f, (millis() - modeStart) / 1600.0f);
    float cm = jumpCm * sinf(t * PI / 2);
    int ground = MAIN_Y + MAIN_H - 4;
    // height ruler
    g->drawFastVLine(40, MAIN_Y + 4, MAIN_H - 8, ink());
    for (int i = 0; i <= 4; i++) g->drawFastHLine(34, ground - i * (MAIN_H - 44) / 4, 12, ink());
    if (rival > 0) {
        int y = ground - (int)(rival * scale);
        g->drawFastHLine(40, y, 250, rgb(220, 40, 40));
        text(RIVALS[st.leagueTier].name, 250, y - 10, 1, rgb(220, 40, 40));
    }
    sprite(jumper, 90, ground - jumper.h - (int)(cm * scale), false);
    char b[16];
    snprintf(b, sizeof(b), "%d cm", (int)cm);
    text(b, 200, MAIN_Y + 6, 2, ink());
    if (t >= 1 && !jumpSettled) {
        settleJump();
        drawHeader();
        push(0, 0, W, MAIN_Y);
    }
    if (jumpSettled) text(msg, 200, MAIN_Y + 28, 1, ink());
}

void drawCalibrate() {
    g->fillScreen(bg());
    text("VOLT LEAP setup", W / 2, 60, 2, ink());
    text("Tap the red dot", W / 2, 90, 2, ink());
    if (millis() < msgUntil) text(msg, W / 2, 116, 1, ink());
    g->fillCircle(calStep ? W - 20 : 20, calStep ? H - 20 : 20, 12, rgb(220, 40, 40));
}

bool toScreen(int rx, int ry, int &x, int &y) {
    if (!cal.valid) return false;
    if (cal.swapped) { int t = rx; rx = ry; ry = t; }
    x = 20 + (long)(rx - cal.ax) * (W - 40) / (cal.bx - cal.ax);
    y = 20 + (long)(ry - cal.ay) * (H - 40) / (cal.by - cal.ay);
    return true;
}

void calibrationTap(int rx, int ry) {
    if (calStep == 0) {
        calX = rx;
        calY = ry;
        calStep = 1;
    } else {
        int dx = rx - calX, dy = ry - calY;
        // the screen's long side moves more between the two dots
        bool swapped = abs(dy) > abs(dx);
        calStep = 0;
        if (abs(swapped ? dy : dx) < 120 || abs(swapped ? dx : dy) < 50) {
            say("Missed - try again");
        } else {
            cal = {(int16_t)(swapped ? calY : calX), (int16_t)(swapped ? calX : calY),
                   (int16_t)(swapped ? ry : rx), (int16_t)(swapped ? rx : ry), swapped, 1};
            save();
            setMode(HOME);
        }
    }
    full = true;
}

} // namespace

void begin(Arduino_Canvas *canvas, Arduino_GFX *out, Art coachArt, Art jumperArt) {
    g = canvas;
    panel = out;
    coach = coachArt;
    jumper = jumperArt;
    load();
}

void enter() {
    calStep = 0;
    setMode(cal.valid ? HOME : CALIBRATE);
}

void leave() { save(); }

void recalibrate() {
    calStep = 0;
    setMode(CALIBRATE);
}

void press(int rx, int ry) {
    if (mode != TRAIN || trainDoneAt || millis() - modeStart < 250) return;
    float close = max(0.0f, 1.0f - fabsf(trainPos - 0.5f) * 2);
    uint32_t jp = lroundf((1 + 2 * st.trainLevel) * multiplier() * close);
    uint32_t coins = lroundf((2 + st.trainLevel) * close);
    gainJP(jp);
    st.coins += coins;
    snprintf(msg, sizeof(msg), "+%lu JP  +$%lu", (unsigned long)jp, (unsigned long)coins);
    trainDoneAt = millis();
    full = true;
    save();
}

void tap(int rx, int ry) {
    if (mode == CALIBRATE) return calibrationTap(rx, ry);
    int x, y;
    if (!toScreen(rx, ry, x, y)) return;
    if (mode == FEED) {
        for (auto &b : berries)
            if (b.alive && abs(x - b.x) < 24 && abs(y - b.y) < 24) {
                b.alive = false;
                gainJP(max(1L, lroundf(st.foodLevel * multiplier())));
                full = true;
            }
    } else if (mode == HOME && y >= BTN_Y - 6) {
        int i = constrain(x / 80, 0, 3);
        if (i == 0) {
            for (auto &b : berries) spawnBerry(b);
            setMode(FEED);
        } else if (i == 1) {
            trainDoneAt = 0;
            setMode(TRAIN);
        } else if (i == 2 && !night) {
            // 2 cm per JP, give or take 5 percent
            jumpCm = st.jumpPower * 2 * random(95, 106) / 100;
            jumpSettled = false;
            setMode(JUMP);
        } else if (i == 3) {
            setMode(SHOP);
        }
    } else if (mode == SHOP && y >= BTN_Y - 6) {
        if (x >= 240) return setMode(HOME);
        uint16_t &level = x < 120 ? st.foodLevel : st.trainLevel;
        uint32_t cost = x < 120 ? foodCost() : trainCost();
        if (level < 10 && st.coins >= cost) {
            st.coins -= cost;
            level++;
            save();
            full = true;
        }
    }
}

void draw(bool isNight) {
    if (isNight != night) {
        night = isNight;
        full = true;
        if (night && mode == JUMP) mode = HOME;
    }
    unsigned long elapsed = millis() - modeStart;
    if (mode == FEED && elapsed > 8000) {
        save();
        say("Yum! Snack time over");
        setMode(HOME);
    } else if (mode == TRAIN && trainDoneAt && millis() - trainDoneAt > 1500) {
        setMode(HOME);
    } else if (mode == JUMP && elapsed > 4500) {
        setMode(HOME);
    }

    if (mode == CALIBRATE) {
        if (full || (msgUntil && millis() < msgUntil)) {
            drawCalibrate();
            g->flush();
            full = false;
        }
        return;
    }

    static bool hadMsg = false;
    bool hasMsg = millis() < msgUntil;
    if (hadMsg && !hasMsg && mode == HOME) full = true; // clear an expired message
    hadMsg = hasMsg;
    bool wasFull = full;
    full = false;
    if (wasFull) {
        g->fillScreen(bg());
        drawHeader();
        drawButtons();
    }
    if (mode == FEED) drawFeed();
    else if (mode == TRAIN) drawTrain();
    else if (mode == JUMP) drawJump();
    else drawHome();

    if (wasFull) g->flush();
    else if (mode == TRAIN) push(20, 86, 280, 34);             // just the moving bar
    else if (mode == HOME && night) return;                    // nothing moves
    else if (mode == HOME) push(80, MAIN_Y, 80, MAIN_H - 8);   // just the hopping jumper
    else push(0, MAIN_Y, W, MAIN_H);
}

} // namespace voltleap
