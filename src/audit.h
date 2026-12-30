// Persistent audit log on internal flash (LittleFS). Never log credentials.
#pragma once
#include <LittleFS.h>
#include <esp_system.h>
#include <stdarg.h>
#include <time.h>

#define AUDIT_PATH "/audit.log"
#define AUDIT_OLD "/audit.old"
const size_t AUDIT_MAX = 32 * 1024;
bool auditReady = false;

void audit(const char *level, const char *fmt, ...) {
    char msg[120];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);

    // collapse identical repeats so a long outage does not wear the flash
    static String last;
    static unsigned long lastAt = 0;
    String key = String(level) + " " + msg;
    if (key == last && millis() - lastAt < 15 * 60 * 1000UL) return;
    last = key;
    lastAt = millis();

    char stamp[24];
    struct tm ti;
    if (getLocalTime(&ti, 0)) strftime(stamp, sizeof(stamp), "%d/%m %H:%M:%S", &ti);
    else snprintf(stamp, sizeof(stamp), "boot+%lus", millis() / 1000);
    String line = String(stamp) + " " + key;
    Serial.println(line);
    if (!auditReady) return;

    File f = LittleFS.open(AUDIT_PATH, "a");
    if (!f) return;
    f.println(line);
    size_t size = f.size();
    f.close();
    if (size > AUDIT_MAX) {
        LittleFS.remove(AUDIT_OLD);
        LittleFS.rename(AUDIT_PATH, AUDIT_OLD);
    }
}

void auditBegin() {
    auditReady = LittleFS.begin(true); // formats the data partition on first use
    int reason = esp_reset_reason();
    bool crash = reason == ESP_RST_PANIC || reason == ESP_RST_INT_WDT || reason == ESP_RST_TASK_WDT ||
                 reason == ESP_RST_WDT || reason == ESP_RST_BROWNOUT;
    audit(crash ? "ERROR" : "INFO", "boot, reset reason %d", reason);
    if (!auditReady) audit("ERROR", "log storage failed to mount");
}

// Send "l" over serial to print the whole log
void auditSerialDump() {
    if (!Serial.available() || Serial.read() != 'l') return;
    for (const char *path : {AUDIT_OLD, AUDIT_PATH}) {
        if (!LittleFS.exists(path)) continue;
        File f = LittleFS.open(path, "r");
        while (f && f.available()) Serial.write(f.read());
    }
    Serial.println("--- end of log ---");
}
