#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <SD.h>
#include <FS.h>
#include <Arduino_GFX_Library.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <time.h>
#include "secrets.h"
#include "audit.h"
#include "location.h"

// --- Hardware Pins (Waveshare ESP32-C6-Touch-LCD-1.47) ---
#define LCD_BL    23
#define TFT_MOSI  2
#define TFT_SCLK  1
#define TFT_MISO  3
#define TFT_CS    14
#define TFT_DC    15
#define TFT_RST   22

#define SD_CS     4

// --- Touch Pins (AXS5106L over I2C) ---
#define TP_SDA    18
#define TP_SCL    19
#define TP_RST    20
#define TP_INT    21

// --- Display Resolution (Landscape 320x172) ---
#define W 320
#define H 172

// Arduino_GFX Setup for ST7789 (172x320 portrait native, rotated to 320x172 landscape via Canvas)
Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, TFT_SCLK, TFT_MOSI, TFT_MISO);
Arduino_GFX *gfx_raw = new Arduino_ST7789(bus, TFT_RST, 0, false /* no colour inversion */, 172, 320, 34, 0, 34, 0);
Arduino_Canvas *tft = new Arduino_Canvas(172, 320, gfx_raw, 0, 0, 1); // native 172x320, rotation 1 = 320x172 landscape

// --- Colors ---
#define C_BG      0x0000
#define C_WHITE   0xFFFF
#define C_CYAN    0x07FF
#define C_YELLOW  0xFFE0
#define C_GRAY    0x8410
#define C_DKGRAY  0x2104
#define C_BLUE    0x3B9F
#define C_RED     0xF800
#define C_GREEN   0x07E0

// --- Weather Data Structures ---
struct CurrentWeather {
    float temp;
    int code;
    String desc;
};

struct DailyForecast {
    int code;
    float tMax;
    float tMin;
    int precipProb;
    String desc;
};

CurrentWeather current;
DailyForecast tomorrow;
DailyForecast week[7];
int weekDay[7]; // 0 = Sunday
int weekCount = 0;
bool weatherLoaded = false;
bool sdPresent = false;

// --- App State ---
int backlightLevel = 2; // 0 = low, 1 = med, 2 = high
const int backlightLevels[3] = {32, 80, 128}; // day levels, capped at 50%
const int NIGHT_LEVEL = 20;      // ~8%
const int NIGHT_START_HOUR = 22;
const int NIGHT_END_HOUR = 7;
const uint32_t BL_PWM_FREQ = 5000;
const uint8_t BL_PWM_BITS = 8;
#if ESP_ARDUINO_VERSION_MAJOR < 3
const uint8_t BL_PWM_CHANNEL = 0;
#endif
int appliedDuty = -1;

unsigned long lastWeatherFetch = 0;
const unsigned long WEATHER_INTERVAL = 15 * 60 * 1000UL; // 15 minutes


void writeBacklight(int duty) {
    if (duty == appliedDuty) return;
    appliedDuty = duty;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWrite(LCD_BL, duty);
#else
    ledcWrite(BL_PWM_CHANNEL, duty);
#endif
}

void applyBacklight() {
    struct tm ti;
    bool night = getLocalTime(&ti, 0) &&
                 (ti.tm_hour >= NIGHT_START_HOUR || ti.tm_hour < NIGHT_END_HOUR);
    writeBacklight(night ? NIGHT_LEVEL : backlightLevels[backlightLevel]);
}

String getWeatherDesc(int code) {
    if (code == 0) return "Clear Sky";
    if (code <= 2) return "Partly Cloudy";
    if (code == 3) return "Overcast";
    if (code <= 48) return "Foggy";
    if (code <= 55) return "Drizzle";
    if (code <= 65) return "Rain";
    if (code <= 75) return "Snow";
    if (code <= 82) return "Showers";
    if (code == 95) return "Thunderstorm";
    return "Weather";
}

void drawWeatherIcon(int x, int y, int code) {
    if (sdPresent) {
        char path[32];
        sprintf(path, "/icons/%d.raw", code);
        if (SD.exists(path)) {
            File f = SD.open(path, FILE_READ);
            if (f) {
                int iconW = 32;
                int iconH = 32;
                uint16_t* lineBuf = (uint16_t*)malloc(iconW * sizeof(uint16_t));
                if (lineBuf) {
                    for (int row = 0; row < iconH; row++) {
                        if (f.read((uint8_t*)lineBuf, iconW * sizeof(uint16_t)) == iconW * sizeof(uint16_t)) {
                            tft->draw16bitRGBBitmap(x, y + row, lineBuf, iconW, 1);
                        }
                    }
                    free(lineBuf);
                }
                f.close();
                return;
            }
        }
    }

    // Fallback procedural icon
    tft->fillRect(x, y, 32, 32, C_BG);
    if (code == 0) {
        tft->fillCircle(x + 16, y + 16, 8, C_YELLOW);
        for (int i = 0; i < 8; i++) {
            float ang = i * 3.14159 / 4;
            int x1 = x + 16 + cos(ang) * 12;
            int y1 = y + 16 + sin(ang) * 12;
            int x2 = x + 16 + cos(ang) * 15;
            int y2 = y + 16 + sin(ang) * 15;
            tft->drawLine(x1, y1, x2, y2, C_YELLOW);
        }
    } else if (code <= 3) {
        tft->fillCircle(x + 12, y + 16, 6, C_YELLOW);
        tft->fillRoundRect(x + 8, y + 14, 20, 12, 6, C_WHITE);
    } else {
        tft->fillRoundRect(x + 6, y + 10, 20, 12, 6, C_WHITE);
        tft->drawLine(x + 10, y + 25, x + 8, y + 29, C_CYAN);
        tft->drawLine(x + 16, y + 25, x + 14, y + 29, C_CYAN);
        tft->drawLine(x + 22, y + 25, x + 20, y + 29, C_CYAN);
    }
}

bool parseWeatherJson(const String& payload) {
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, payload);
    if (err) {
        audit("ERROR", "weather JSON: %s", err.c_str());
        return false;
    }
    if (doc["current"]["temperature_2m"].isNull()) {
        audit("ERROR", "weather reply has no temperature");
        return false;
    }

    current.temp = doc["current"]["temperature_2m"];
    current.code = doc["current"]["weather_code"];
    current.desc = getWeatherDesc(current.code);

    tomorrow.code = doc["daily"]["weather_code"][1];
    tomorrow.tMax = doc["daily"]["temperature_2m_max"][1];
    tomorrow.tMin = doc["daily"]["temperature_2m_min"][1];
    tomorrow.precipProb = doc["daily"]["precipitation_probability_max"][1];
    tomorrow.desc = getWeatherDesc(tomorrow.code);

    weekCount = 0;
    for (int i = 0; i < 7; i++) {
        const char *date = doc["daily"]["time"][i];
        struct tm d = {};
        if (!date || sscanf(date, "%d-%d-%d", &d.tm_year, &d.tm_mon, &d.tm_mday) != 3) break;
        d.tm_year -= 1900;
        d.tm_mon -= 1;
        d.tm_hour = 12;
        mktime(&d);
        weekDay[i] = d.tm_wday;
        week[i].code = doc["daily"]["weather_code"][i];
        week[i].tMax = doc["daily"]["temperature_2m_max"][i];
        week[i].tMin = doc["daily"]["temperature_2m_min"][i];
        week[i].precipProb = doc["daily"]["precipitation_probability_max"][i];
        weekCount = i + 1;
    }

    weatherLoaded = true;
    audit("INFO", "weather ok %.1fC code %d, %d days", current.temp, current.code, weekCount);
    return true;
}

void saveWeatherCache(const String& payload) {
    if (!sdPresent) return;
    File f = SD.open("/weather_cache.json", FILE_WRITE);
    if (f) {
        f.print(payload);
        f.close();
    }
}

bool loadWeatherCache() {
    if (!sdPresent) return false;
    if (!SD.exists("/weather_cache.json")) return false;
    File f = SD.open("/weather_cache.json", FILE_READ);
    if (!f) return false;
    String payload = f.readString();
    f.close();
    return parseWeatherJson(payload);
}

bool fetchWeatherData() {
    HTTPClient http;
    String url = "https://api.open-meteo.com/v1/forecast?latitude=" + String(place().lat, 4) + "&longitude=" + String(place().lon, 4) + "&current=temperature_2m,weather_code&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max&timezone=auto&forecast_days=7";
    
    WiFiClientSecure client;
    client.setInsecure(); // public forecast data; server certificate is not checked
    http.begin(client, url);
    int httpCode = http.GET();
    Serial.printf("weather HTTP %d (%s), wifi status %d, heap %lu\n", httpCode, http.errorToString(httpCode).c_str(), (int)WiFi.status(), (unsigned long)ESP.getFreeHeap());
    if (httpCode < 0) {
        char err[96] = "";
        client.lastError(err, sizeof(err));
        Serial.printf("weather TLS: %s\n", err);
    }
    if (httpCode != 200) {
        audit("ERROR", "weather HTTP %d, wifi %d", httpCode, (int)WiFi.status());
        http.end();
        return false;
    }
    String payload = http.getString();
    http.end();

    if (parseWeatherJson(payload)) {
        saveWeatherCache(payload);
        return true;
    }
    return false;
}

// Switch to another place: new time zone now, new weather on the next loop
void changePlace(int index) {
    if (index == placeIndex) return;
    placeIndex = index;
    placeSave();
    placeApplyTimeZone();
    if (sdPresent) SD.remove("/weather_cache.json"); // it belongs to the old place
    weatherLoaded = false;
    weekCount = 0;
    lastWeatherFetch = millis() - 30000UL + 300; // leaves time to draw "Loading" first
    audit("INFO", "location changed");
}

#include "ui.h"

// Log changes in Wi-Fi, clock sync and memory
void monitorHealth() {
    static bool wasUp = true, lowHeap = false, ntpChecked = false;
    bool up = WiFi.status() == WL_CONNECTED;
    if (up != wasUp) {
        wasUp = up;
        audit(up ? "INFO" : "ERROR", up ? "wifi reconnected" : "wifi lost");
    }
    struct tm ti;
    if (!ntpChecked && millis() > 60000) {
        ntpChecked = true;
        if (!getLocalTime(&ti, 0)) audit("ERROR", "no time from NTP after 60s");
    }
    bool low = ESP.getFreeHeap() < 30000;
    if (low && !lowHeap) audit("ERROR", "low memory: %lu bytes", (unsigned long)ESP.getFreeHeap());
    lowHeap = low;
}

void setup() {
    // 1. Backlight on (day level) immediately before anything else
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(LCD_BL, BL_PWM_FREQ, BL_PWM_BITS);
#else
    ledcSetup(BL_PWM_CHANNEL, BL_PWM_FREQ, BL_PWM_BITS);
    ledcAttachPin(LCD_BL, BL_PWM_CHANNEL);
#endif
    writeBacklight(backlightLevels[backlightLevel]);

    Serial.begin(115200);
    delay(500);
    auditBegin();
    gameLoadBest();
    placeLoad();
    voltleap::begin(tft, gfx_raw, {spr_sit.px, spr_sit.w, spr_sit.h, SPRITE_KEY},
                    {spr_hero.px, spr_hero.w, spr_hero.h, SPRITE_KEY});

    // Touch reset
    pinMode(TP_RST, OUTPUT);
    digitalWrite(TP_RST, LOW);
    delay(10);
    digitalWrite(TP_RST, HIGH);
    delay(50);

    // 4. Safely initialize SPI chip selects HIGH before initialization
    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);

    pinMode(SD_CS, OUTPUT);
    digitalWrite(SD_CS, HIGH);

    // Initialize display via Arduino_GFX
    gfx_raw->begin();
    tft->begin();
    // JD9853 panel: mirror columns (0x40) and BGR order (0x08). Must follow tft->begin().
    bus->beginWrite();
    bus->writeC8D8(0x36, 0x48);
    bus->endWrite();
    tft->fillScreen(C_BG);
    drawSprite(spr_wave, (W - spr_wave.w) / 2, (H - spr_wave.h) / 2); // splash while connecting
    tft->flush();

    // Mount SD Card on shared SPI bus (SCLK=1, MISO=3, MOSI=2)
    SPI.begin(TFT_SCLK, TFT_MISO, TFT_MOSI, TFT_CS);
    if (SD.begin(SD_CS, SPI, 4000000)) {
        sdPresent = true;
    }
    audit("INFO", "SD card %s", sdPresent ? "mounted" : "not present");

    if (sdPresent) {
        loadWeatherCache();
    }

    // Init I2C for touch (AXS5106L)
    Wire.begin(TP_SDA, TP_SCL, 400000);
    delay(100);
    bool found = false;
    for (uint8_t addr : {0x63, 0x3B}) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            audit("INFO", "touch controller at 0x%02X", addr);
            found = true;
        }
    }
    if (!found) audit("ERROR", "no touch controller found");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    
    int retries = 0;
    while (WiFi.status() != WL_CONNECTED && retries < 20) {
        delay(500);
        retries++;
    }

    if (WiFi.status() != WL_CONNECTED) audit("ERROR", "wifi not connected, status %d", (int)WiFi.status());
    configTzTime(place().tz, "pool.ntp.org", "time.google.com");

    fetchWeatherData();
    lastWeatherFetch = millis();
}

void loop() {
    unsigned long now = millis();

    if (!(screen == SCR_GAME && gameState == G_PLAY) && now - lastWeatherFetch >= (weatherLoaded ? WEATHER_INTERVAL : 30000UL)) {
        fetchWeatherData();
        lastWeatherFetch = now;
    }

    checkTouch();
    updateUi();
    auditSerialDump();
    monitorHealth();

    static unsigned long lastFrame = 0, lastBl = 0;
    if (now - lastBl >= 1000) {
        lastBl = now;
        applyBacklight();
    }
    if (now - lastFrame >= (screen >= SCR_GAME ? 40UL : 80UL)) {
        lastFrame = now;
        render();
    }

    delay(10);
}
