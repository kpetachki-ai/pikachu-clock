// "Pika Dash": one-tap runner. Jump the Pokemon, collect bolts; every 5 charges a Thunderbolt. Included by ui.h after its drawing helpers.
#pragma once

enum GameState { G_READY, G_PLAY, G_OVER };
GameState gameState = G_READY;
float heroY = 0, heroV = 0, rockX = W, starX = W * 1.5f, gameSpeed = 130;
const Sprite *const FOES[] = {&foe_charmander, &foe_squirtle, &foe_bulbasaur, &foe_meowth,
                              &foe_psyduck, &foe_jigglypuff, &foe_gengar, &foe_snorlax};
int foe = 0, starY = 80, score = 0, best = 0, bolts = 0;
unsigned long zapUntil = 0;
unsigned long gameLast = 0, overAt = 0;
const int GROUND = 146, HERO_X = 50;

void gameLoadBest() {
    File f = LittleFS.open("/best", "r");
    if (f) best = f.parseInt();
}

void gameReset() {
    heroY = heroV = 0;
    rockX = W;
    starX = W * 1.5f;
    gameSpeed = 130;
    score = 0;
    bolts = 0;
    zapUntil = 0;
    gameLast = millis();
}

void gameTap() {
    if (gameState == G_PLAY) {
        if (heroY <= 0) heroV = 330;
    } else if (gameState == G_READY || millis() - overAt > 600) {
        gameReset();
        gameState = G_PLAY;
    }
}

void drawBigBolt(int cx, int cy) {
    uint16_t edge = rgb(120, 60, 0), fill = rgb(255, 245, 60);
    tft->fillTriangle(cx + 4, cy - 13, cx - 9, cy + 3, cx + 2, cy + 2, edge);
    tft->fillTriangle(cx - 3, cy - 2, cx + 9, cy - 3, cx - 5, cy + 13, edge);
    tft->fillTriangle(cx + 2, cy - 9, cx - 6, cy + 1, cx + 1, cy, fill);
    tft->fillTriangle(cx - 1, cy, cx + 6, cy - 1, cx - 3, cy + 9, fill);
}

void gameStep() {
    unsigned long now = millis();
    float dt = min(0.08f, (now - gameLast) / 1000.0f);
    gameLast = now;
    if (gameState != G_PLAY) return;

    heroV -= 850 * dt;
    heroY = max(0.0f, heroY + heroV * dt);
    if (heroY == 0 && heroV < 0) heroV = 0;

    rockX -= gameSpeed * dt;
    starX -= gameSpeed * dt;
    if (rockX < -45) {
        rockX = W + random(0, 120);
        foe = random(sizeof(FOES) / sizeof(FOES[0]));
        score++;
        gameSpeed = min(260.0f, gameSpeed + 6);
    }
    if (starX < -10) {
        starX = W + random(80, 260);
        starY = random(60, 112);
    }
    float heroCy = GROUND - spr_hero.h / 2 - heroY;
    if (fabsf(starX - HERO_X) < 26 && fabsf(starY - heroCy) < 26) {
        score += 3;
        if (++bolts % 5 == 0) zapUntil = now + 4000; // Thunderbolt: smashes rocks
        starX = -20;
    }
    const Sprite &f = *FOES[foe];
    bool hit = rockX + 5 < HERO_X + 14 && rockX + f.w - 5 > HERO_X - 12 && heroY < f.h - 10;
    if (hit && now < zapUntil) {
        rockX = -46; // zapped; counted and respawned next frame
    } else if (hit) {
        gameState = G_OVER;
        overAt = now;
        if (score > best) {
            best = score;
            File f = LittleFS.open("/best", "w");
            if (f) f.print(best);
        }
    }
}

void drawGame() {
    gameStep();
    const Theme &t = theme();
    drawBackground();
    tft->fillRect(0, GROUND, W, H - GROUND, t.soft);

    // hero: the running pose from the supplied artwork
    bool zapping = millis() < zapUntil;
    int top = GROUND - spr_hero.h - (int)heroY;
    int cy = top + spr_hero.h / 2;
    if (zapping) {
        tft->fillCircle(HERO_X, cy, 29 + (millis() / 100) % 3, C_WHITE);
        drawBolt(HERO_X + 30, cy - 24, t.ink);
        drawBolt(HERO_X - 40, cy - 6, t.ink);
    }
    int hop = (gameState == G_PLAY && heroY == 0) ? (millis() / 110) % 2 * 2 : 0;
    drawSprite(spr_hero, HERO_X - spr_hero.w / 2, top - hop);

    drawSprite(*FOES[foe], rockX, GROUND - FOES[foe]->h);
    drawBigBolt(starX, starY);

    printCentered("Score " + String(score), 60, 8, 2, t.ink);
    drawBigBolt(140, 15);
    printCentered("x" + String(bolts), 166, 8, 2, t.ink);
    printCentered("Best " + String(best), 260, 8, 2, t.ink);
    if (gameState == G_READY) {
        printCentered("PIKA DASH", W / 2, 34, 3, t.ink);
        printCentered("Tap to jump", W / 2, 68, 2, t.ink);
        printCentered("5 bolts = Thunderbolt!", W / 2, 90, 1, t.ink);
        printCentered("Swipe or hold to leave", W / 2, 102, 1, t.ink);
    } else if (gameState == G_OVER) {
        printCentered("Pika... ouch!", W / 2, 50, 3, t.ink);
        printCentered("Tap to retry", W / 2, 86, 2, t.ink);
    }
}
