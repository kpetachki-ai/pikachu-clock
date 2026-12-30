// Screens, animation and touch gestures. Included by main.cpp after its globals and helpers.
#pragma once
#include "assets/sprites.h"
#include "game_volt_leap.h"

enum Screen { SCR_CLOCK, SCR_MASCOT, SCR_FORECAST, SCR_WEEK, SCR_DETAILS, SCR_GAME, SCR_LEAP, SCR_COUNT,
              SCR_PLACE }; // the location picker sits outside the tap/swipe cycle
int screen = SCR_CLOCK;
int artIndex = 0;
int placePick = 0;  // highlighted entry in the location picker
int lastHour = -1;  // for the hour chime
unsigned long lastInput = 0, artSince = 0, toastUntil = 0, excitedUntil = 0;

const uint32_t IDLE_HOME_MS = 30000;
const uint32_t ART_ROTATE_MS = 6000;

constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

struct Theme { uint8_t top[3], bottom[3]; uint16_t ink, pill, pillText, soft; };
const Theme DAY   = {{255, 224, 70}, {255, 190, 30}, rgb(74, 40, 20), rgb(255, 248, 215), rgb(74, 40, 20), rgb(150, 90, 20)};
const Theme NIGHT = {{34, 24, 20}, {20, 14, 12}, rgb(255, 170, 50), rgb(52, 36, 26), rgb(255, 170, 50), rgb(150, 100, 40)};

bool isNight() {
    struct tm ti;
    return getLocalTime(&ti, 0) && (ti.tm_hour >= NIGHT_START_HOUR || ti.tm_hour < NIGHT_END_HOUR);
}

const Theme &theme() { return isNight() ? NIGHT : DAY; }

uint16_t mix(const uint8_t *a, const uint8_t *b, int t, int n) {
    return rgb(a[0] + (b[0] - a[0]) * t / n, a[1] + (b[1] - a[1]) * t / n, a[2] + (b[2] - a[2]) * t / n);
}

// 0..1 triangle-free smooth pulse with the given period
float pulse(uint32_t period) { return 0.5f - 0.5f * cosf((millis() % period) * 2 * PI / period); }

void drawBackground() {
    const Theme &t = theme();
    for (int y = 0; y < H; y += 2) tft->fillRect(0, y, W, 2, mix(t.top, t.bottom, y, H));
}

void drawEarTips() {
    uint16_t c = isNight() ? rgb(80, 52, 32) : rgb(74, 40, 20);
    tft->fillTriangle(0, 0, 50, 0, 0, 36, c);
    tft->fillTriangle(W - 1, 0, W - 51, 0, W - 1, 36, c);
}

void thickLine(float x0, float y0, float x1, float y1, int r, uint16_t c) {
    int steps = max(1, (int)(max(fabsf(x1 - x0), fabsf(y1 - y0)) / 2));
    for (int i = 0; i <= steps; i++)
        tft->fillCircle(lroundf(x0 + (x1 - x0) * i / steps), lroundf(y0 + (y1 - y0) * i / steps), r, c);
}

// Rounded stroke digits on a 4 x 8 grid; each pair of characters is a point, spaces lift the pen
const char *const DIGITS[10] = {
    "103041473818070110", "112028 1838", "01103041430848", "01103041433414 3445473818 07",
    "3830 300545", "4000033344473818 07", "30100107183847453404", "00404118",
    "103041433414030110 143445473818070514", "4414030110304147381807"};

void drawDigit(int d, int x, int y, uint16_t c) {
    const char *p = DIGITS[d];
    int px = -1, py = -1;
    while (*p) {
        if (*p == ' ') { px = -1; p++; continue; }
        int nx = x + (p[0] - '0') * 11, ny = y + (p[1] - '0') * 9;
        if (px >= 0) thickLine(px, py, nx, ny, 5, c);
        px = nx; py = ny; p += 2;
    }
}

void printCentered(const String &s, int cx, int y, int size, uint16_t c) {
    tft->setTextSize(size);
    tft->setTextColor(c);
    tft->setCursor(cx - (int)s.length() * 3 * size, y);
    tft->print(s);
}

void drawSprite(const Sprite &s, int x, int y) {
    tft->draw16bitRGBBitmapWithTranColor(x, y, const_cast<uint16_t *>(s.px), SPRITE_KEY, s.w, s.h);
}

bool stormy() { return weatherLoaded && current.code >= 95; }

void drawBolt(int x, int y, uint16_t c) {
    tft->fillTriangle(x + 7, y, x, y + 10, x + 7, y + 9, c);
    tft->fillTriangle(x + 4, y + 8, x + 11, y + 7, x + 3, y + 18, c);
}

void drawWifiBolt(int x, int y) {
    bool up = WiFi.status() == WL_CONNECTED;
    if (up) drawBolt(x, y, pulse(2400) > 0.5f ? theme().ink : theme().soft);
    else if ((millis() / 500) % 2) drawBolt(x, y, C_GRAY);
}

void drawCheek(int cx, int cy) {
    bool excited = millis() < excitedUntil || stormy();
    float p = pulse(excited ? 600 : 2600);
    int r = excited ? 17 : 14;
    const uint8_t *bg = theme().bottom;
    const uint8_t red[3] = {(uint8_t)(isNight() ? 120 : 235), (uint8_t)(isNight() ? 40 : 45), 35};
    int glow = 2 + (int)(p * (excited ? 6 : 4));
    for (int i = glow; i > 0; i--) tft->fillCircle(cx, cy, r + i, mix(bg, red, glow - i + 1, glow + 2));
    tft->fillCircle(cx, cy, r, mix(bg, red, 1, 1));
}

void drawClock() {
    const Theme &t = theme();
    bool night = isNight();
    drawBackground();
    drawEarTips();
    drawCheek(23, 96);
    drawCheek(W - 24, 96);

    struct tm ti;
    bool timeOk = getLocalTime(&ti, 0);
    if (timeOk) {
        drawDigit(ti.tm_hour / 10, 52, 30, t.ink);
        drawDigit(ti.tm_hour % 10, 104, 30, t.ink);
        drawDigit(ti.tm_min / 10, 172, 30, t.ink);
        drawDigit(ti.tm_min % 10, 224, 30, t.ink);
    } else {
        printCentered("--:--", W / 2, 50, 5, t.ink);
    }

    // nose and smile act as the colon
    float p = pulse(2000);
    tft->fillTriangle(156, 58, 164, 58, 160, 63 + (int)(p * 2), t.ink);
    int dip = 3 + (int)(p * 3);
    thickLine(152, 74, 156, 74 + dip, 1, t.ink);
    thickLine(156, 74 + dip, 160, 74, 1, t.ink);
    thickLine(160, 74, 164, 74 + dip, 1, t.ink);
    thickLine(164, 74 + dip, 168, 74, 1, t.ink);

    if (night) {  // sleepy closed eyes
        for (int cx : {102, 218}) {
            thickLine(cx - 12, 13, cx - 5, 18, 1, t.ink);
            thickLine(cx - 5, 18, cx + 5, 18, 1, t.ink);
            thickLine(cx + 5, 18, cx + 12, 13, 1, t.ink);
        }
        printCentered("z", 250, 16 - (int)(p * 4), 1, t.soft);
        printCentered("Z", 262, 8 - (int)(p * 4), 2, t.soft);
    }
    drawWifiBolt(154, 4);

    printCentered(weatherLoaded ? current.desc : String("Loading weather..."), W / 2, 117, 1, t.ink);

    // Poke ball pill: date + temperature
    tft->fillRoundRect(34, 132, 252, 32, 16, t.pill);
    tft->fillCircle(50, 148, 12, C_WHITE);
    tft->fillRect(38, 136, 25, 12, night ? rgb(120, 40, 35) : rgb(220, 45, 40));
    tft->drawCircle(50, 148, 12, C_BG);
    tft->drawFastHLine(38, 148, 25, C_BG);
    tft->fillCircle(50, 148, 4, C_WHITE);
    tft->drawCircle(50, 148, 4, C_BG);
    if (timeOk) {
        char buf[16];
        strftime(buf, sizeof(buf), "%a %d %b", &ti);
        printCentered(buf, 138, 141, 2, t.pillText);
    }
    String temp = weatherLoaded ? String((int)lroundf(current.temp)) + "C" : String("--C");
    printCentered(temp, 244, 141, 2, t.pillText);
}

#include "game.h"

const Sprite *const ART[] = {&spr_sit, &spr_wave, &spr_cap, &spr_sparkle, &spr_leap, &spr_dash, &spr_forest};
const char *const ART_TITLE[] = {"Pika!", "Hello!", "Cap on!", "Sparkle", "Zap!", "Zoom!", "Evening"};
const int ART_COUNT = sizeof(ART) / sizeof(ART[0]);
enum { ART_SIT, ART_WAVE, ART_CAP, ART_SPARKLE, ART_LEAP, ART_DASH, ART_FOREST };

int contextArt() {
    struct tm ti;
    int hour = getLocalTime(&ti, 0) ? ti.tm_hour : 12;
    if (isNight()) return ART_SPARKLE;
    if (stormy()) return ART_LEAP;
    if (weatherLoaded && current.code >= 71 && current.code <= 77) return ART_DASH;
    if (weatherLoaded && current.code >= 51) return ART_CAP;
    if (hour < 11) return ART_WAVE;
    if (hour >= 17) return ART_FOREST;
    return ART_SIT;
}

void drawSparks(int x, int y) {
    if ((millis() / 180) % 7 > 2) return;
    uint16_t c = isNight() ? theme().ink : C_WHITE;
    thickLine(x, y, x + 6, y - 6, 1, c);
    thickLine(x + 3, y + 4, x + 12, y + 3, 1, c);
}

void drawMascot() {
    const Theme &t = theme();
    drawBackground();
    const Sprite &s = *ART[artIndex];
    if (artIndex == ART_FOREST) {
        drawSprite(s, 14, 0);
    } else {
        int bob = lroundf(sinf(millis() / 450.0f) * 4);
        drawSprite(s, 88 - s.w / 2, 164 - s.h + bob);
        drawSparks(150, 48);
        drawSparks(14, 96);
    }

    struct tm ti;
    char buf[8] = "--:--";
    if (getLocalTime(&ti, 0)) strftime(buf, sizeof(buf), "%H:%M", &ti);
    printCentered(buf, 248, 26, 4, t.ink);
    printCentered(ART_TITLE[artIndex], 248, 72, 2, t.soft);
    if (weatherLoaded) {
        printCentered(String((int)lroundf(current.temp)) + "C", 248, 104, 3, t.ink);
        printCentered(current.desc, 248, 138, 1, t.ink);
    }
    drawWifiBolt(303, 6);
}

void draw7DayPillStrip() {
    const char *days[] = {"MO", "TU", "WE", "TH", "FR", "SA", "SU"};
    struct tm ti;
    int today = getLocalTime(&ti, 0) ? (ti.tm_wday + 6) % 7 : -1;
    const Theme &t = theme();
    for (int i = 0; i < 7; i++) {
        int y = 12 + i * 22;
        tft->fillRoundRect(284, y, 28, 19, 9, i == today ? t.ink : t.pill);
        printCentered(days[i], 298, y + 6, 1, i == today ? t.pill : t.pillText);
    }
}

void drawInfo() {
    const Theme &t = theme();
    drawBackground();
    tft->fillRoundRect(10, 10, 264, 152, 16, t.pill);
    if (screen == SCR_FORECAST) {
        printCentered("TOMORROW FORECAST", 142, 20, 2, t.pillText);
        if (weatherLoaded) {
            drawWeatherIcon(30, 52, tomorrow.code);
            tft->setTextSize(2);
            tft->setTextColor(t.pillText);
            tft->setCursor(76, 46);
            tft->print(tomorrow.desc);
            tft->setCursor(76, 72);
            tft->printf("Hi %.0fC Lo %.0fC", tomorrow.tMax, tomorrow.tMin);
            tft->setCursor(76, 98);
            tft->printf("Rain %d%%", tomorrow.precipProb);
        } else {
            printCentered("Loading...", 142, 70, 2, t.pillText);
        }
    } else {
        printCentered(place().name, 142, 16, 2, t.pillText);
        printCentered("Hold to change location", 142, 35, 1, t.soft);
        tft->setTextSize(2);
        tft->setTextColor(t.pillText);
        tft->setCursor(26, 50);
        if (weatherLoaded) tft->printf("Now %.1fC", current.temp);
        else tft->print("Now --");
        tft->setCursor(26, 76);
        tft->print(weatherLoaded ? current.desc : String("Loading..."));
        tft->setCursor(26, 102);
        tft->printf("SD card: %s", sdPresent ? "OK" : "No");
        tft->setCursor(26, 128);
        tft->printf("Wi-Fi: %s", WiFi.status() == WL_CONNECTED ? "OK" : "--");
    }
    drawSprite(ico_head, 222, 118);
    drawSprite(ico_sit, 230, 52);
    draw7DayPillStrip();
}

void drawDayIcon(int cx, int cy, int code) {
    uint16_t cloud = rgb(150, 160, 175);
    if (code <= 2) {
        tft->fillCircle(cx - (code ? 4 : 0), cy - (code ? 3 : 0), 9, rgb(255, 150, 0));
        if (code == 0) return;
    }
    tft->fillCircle(cx - 4, cy + 2, 6, cloud);
    tft->fillCircle(cx + 4, cy, 8, cloud);
    tft->fillRect(cx - 6, cy + 2, 14, 7, cloud);
    if (code >= 95) drawBolt(cx - 5, cy + 6, rgb(230, 120, 0));
    else if (code >= 71 && code <= 77) for (int i = -6; i <= 6; i += 6) tft->fillCircle(cx + i, cy + 14, 2, rgb(90, 150, 230));
    else if (code >= 51) for (int i = -6; i <= 6; i += 6) thickLine(cx + i, cy + 12, cx + i - 2, cy + 17, 1, rgb(40, 100, 230));
}

void drawWeek() {
    const Theme &t = theme();
    const char *names[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
    drawBackground();
    printCentered("THIS WEEK", W / 2, 6, 2, t.ink);
    if (!weekCount) {
        printCentered("No forecast yet", W / 2, 80, 2, t.ink);
        return;
    }
    for (int i = 0; i < weekCount; i++) {
        int x = 3 + i * 45, cx = x + 22;
        tft->fillRoundRect(x, 28, 43, 140, 8, t.pill);
        printCentered(names[weekDay[i]], cx, 36, 1, t.pillText);
        drawDayIcon(cx, 62, week[i].code);
        printCentered(String((int)lroundf(week[i].tMax)), cx, 90, 2, t.pillText);
        printCentered(String((int)lroundf(week[i].tMin)), cx, 114, 2, t.soft);
        printCentered(String(week[i].precipProb) + "%", cx, 146, 1, t.pillText);
    }
}

void drawPlacePicker() {
    const Theme &t = theme();
    drawBackground();
    printCentered("LOCATION", W / 2, 8, 2, t.ink);
    printCentered(PLACES[(placePick + PLACE_COUNT - 1) % PLACE_COUNT].name, W / 2, 38, 2, t.soft);
    tft->fillRoundRect(30, 62, 260, 46, 20, t.pill);
    printCentered(PLACES[placePick].name, W / 2, 74, 3, t.pillText);
    printCentered(PLACES[(placePick + 1) % PLACE_COUNT].name, W / 2, 118, 2, t.soft);
    printCentered("Swipe: browse   Tap: choose   Hold: cancel", W / 2, 154, 1, t.ink);
}

void render() {
    if (screen == SCR_LEAP) return voltleap::draw(isNight()); // flushes its own changes
    if (screen == SCR_CLOCK) drawClock();
    else if (screen == SCR_MASCOT) drawMascot();
    else if (screen == SCR_WEEK) drawWeek();
    else if (screen == SCR_GAME) drawGame();
    else if (screen == SCR_PLACE) drawPlacePicker();
    else drawInfo();
    if (millis() < toastUntil) {
        tft->fillRoundRect(90, 66, 140, 36, 18, C_BG);
        printCentered("Light " + String(backlightLevel + 1) + "/3", W / 2, 77, 2, C_WHITE);
    }
    tft->flush();
}

// --- Touch: tap = next screen, swipe = change artwork/screen, long press = brightness ---
bool readTouchAt(uint8_t addr, uint8_t reg, uint8_t len, uint8_t *buf) {
    Wire.beginTransmission(addr);
    Wire.write(reg);
    if (Wire.endTransmission() != 0 || Wire.requestFrom(addr, len) < len) return false;
    for (int i = 0; i < len; i++) buf[i] = Wire.read();
    return true;
}

bool readTouch(int &x, int &y) {
    uint8_t d[6];
    // AXS5106L as used by Waveshare (0x63), then the address this sketch used before (0x3B)
    if (readTouchAt(0x63, 0x01, 6, d)) {
        if (d[1] < 1 || d[1] > 5) return false;
        x = ((d[2] & 0x0F) << 8) | d[3];
        y = ((d[4] & 0x0F) << 8) | d[5];
        return true;
    }
    if (readTouchAt(0x3B, 0x02, 5, d)) {
        if (d[0] < 1 || d[0] > 5) return false;
        x = ((d[1] & 0x0F) << 8) | d[2];
        y = ((d[3] & 0x0F) << 8) | d[4];
        return true;
    }
    return false;
}

void showScreen(int s) {
    if (screen == SCR_LEAP) voltleap::leave();
    screen = (s + SCR_COUNT) % SCR_COUNT;
    if (screen == SCR_LEAP) voltleap::enter();
    if (screen == SCR_GAME) gameState = G_READY;
    if (screen == SCR_MASCOT) { artIndex = contextArt(); artSince = millis(); }
}

void checkTouch() {
    static bool down = false, longDone = false;
    static int x0, y0, x1, y1;
    static unsigned long t0;
    int x, y;
    unsigned long now = millis();
    if (readTouch(x, y)) {
        if (!down) {
            down = true; longDone = false; x0 = x; y0 = y; t0 = now;
            static bool touched = false;
            if (!touched) { touched = true; audit("INFO", "first touch %d,%d", x, y); }
            if (screen == SCR_GAME) gameTap();  // jump on press, not release
            if (screen == SCR_LEAP) voltleap::press(x, y);
        }
        x1 = x; y1 = y;
        lastInput = now;
        excitedUntil = now + 1500;
        if (!longDone && now - t0 > 800 && abs(x1 - x0) < 25 && abs(y1 - y0) < 25) {
            longDone = true;
            if (screen == SCR_LEAP) { voltleap::recalibrate(); return; }
            if (screen == SCR_GAME) { showScreen(SCR_CLOCK); return; }
            if (screen == SCR_DETAILS) { placePick = placeIndex; screen = SCR_PLACE; return; }
            if (screen == SCR_PLACE) { showScreen(SCR_DETAILS); return; }
            backlightLevel = (backlightLevel + 1) % 3;
            applyBacklight();
            toastUntil = now + 1200;
        }
    } else if (down) {
        down = false;
        if (longDone) return;
        int dx = x1 - x0, dy = y1 - y0;
        int d = abs(dx) > abs(dy) ? dx : dy;
        if (screen == SCR_GAME) {
            if (abs(d) >= 40) showScreen(d > 0 ? SCR_LEAP : SCR_CLOCK);
        } else if (screen == SCR_LEAP) {
            if (abs(d) >= 40) showScreen(d > 0 ? SCR_CLOCK : SCR_GAME);
            else voltleap::tap(x1, y1);
        } else if (screen == SCR_PLACE) {
            if (abs(d) >= 40) {
                placePick = (placePick + (d > 0 ? 1 : PLACE_COUNT - 1)) % PLACE_COUNT;
            } else {
                changePlace(placePick);
                lastHour = -1; // a new time zone is not an hour chime
                showScreen(SCR_DETAILS);
            }
        } else if (abs(d) < 40) {
            showScreen(screen + 1);
        } else if (screen == SCR_MASCOT) {
            artIndex = (artIndex + (d > 0 ? 1 : ART_COUNT - 1)) % ART_COUNT;
            artSince = now;
        } else {
            showScreen(screen + (d > 0 ? 1 : -1));
        }
    }
}

// Visual hour chime, idle return to clock, artwork rotation
void updateUi() {
    unsigned long now = millis();
    struct tm ti;
    if (getLocalTime(&ti, 0) && ti.tm_hour != lastHour) {
        if (lastHour >= 0 && !isNight() && screen != SCR_GAME && screen != SCR_LEAP && screen != SCR_PLACE) {
            screen = SCR_MASCOT;
            artIndex = ART_LEAP;
            artSince = lastInput = now;
            excitedUntil = now + 4000;
        }
        lastHour = ti.tm_hour;
    }
    if (screen != SCR_CLOCK && now - lastInput > IDLE_HOME_MS && !(screen == SCR_GAME && gameState == G_PLAY)) showScreen(SCR_CLOCK);
    if (screen == SCR_MASCOT && now - artSince > ART_ROTATE_MS) {
        artIndex = (artIndex + 1) % ART_COUNT;
        artSince = now;
    }
}
