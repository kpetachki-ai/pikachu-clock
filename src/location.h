// Selectable weather location and time zone, saved on the board. Included by main.cpp.
#pragma once
#include <Preferences.h>

struct Place { const char *name; float lat, lon; const char *tz; }; // tz is a POSIX time zone rule

#define TZ_UK  "GMT0BST,M3.5.0/1,M10.5.0"
#define TZ_CET "CET-1CEST,M3.5.0,M10.5.0/3"

const Place PLACES[] = {
#ifdef HOME_NAME
    {HOME_NAME, HOME_LAT, HOME_LON, HOME_TZ}, // private entry from secrets.h
#endif
    {"London", 51.51, -0.13, TZ_UK},
    {"Birmingham", 52.48, -1.90, TZ_UK},
    {"Bristol", 51.45, -2.59, TZ_UK},
    {"Cardiff", 51.48, -3.18, TZ_UK},
    {"Manchester", 53.48, -2.24, TZ_UK},
    {"Liverpool", 53.41, -2.98, TZ_UK},
    {"Leeds", 53.80, -1.55, TZ_UK},
    {"Newcastle", 54.98, -1.61, TZ_UK},
    {"Edinburgh", 55.95, -3.19, TZ_UK},
    {"Glasgow", 55.86, -4.25, TZ_UK},
    {"Belfast", 54.60, -5.93, TZ_UK},
    {"Dublin", 53.35, -6.26, TZ_UK},
    {"Paris", 48.86, 2.35, TZ_CET},
    {"Amsterdam", 52.37, 4.90, TZ_CET},
    {"Berlin", 52.52, 13.41, TZ_CET},
    {"Madrid", 40.42, -3.70, TZ_CET},
    {"Rome", 41.89, 12.48, TZ_CET},
    {"Athens", 37.98, 23.73, "EET-2EEST,M3.5.0/3,M10.5.0/4"},
    {"New York", 40.71, -74.01, "EST5EDT,M3.2.0,M11.1.0"},
    {"Chicago", 41.88, -87.63, "CST6CDT,M3.2.0,M11.1.0"},
    {"Los Angeles", 34.05, -118.24, "PST8PDT,M3.2.0,M11.1.0"},
    {"Dubai", 25.20, 55.27, "<+04>-4"},
    {"Mumbai", 19.08, 72.88, "IST-5:30"},
    {"Singapore", 1.35, 103.82, "<+08>-8"},
    {"Tokyo", 35.68, 139.69, "JST-9"},
    {"Sydney", -33.87, 151.21, "AEST-10AEDT,M10.1.0,M4.1.0/3"},
};
const int PLACE_COUNT = sizeof(PLACES) / sizeof(PLACES[0]);
int placeIndex = 0; // the first entry is the default

const Place &place() { return PLACES[placeIndex]; }

// Saved by name, so editing the list does not change the chosen place
void placeLoad() {
    Preferences p;
    if (!p.begin("place", true)) return;
    String name = p.getString("name", "");
    p.end();
    for (int i = 0; i < PLACE_COUNT; i++)
        if (name == PLACES[i].name) placeIndex = i;
}

void placeSave() {
    Preferences p;
    if (!p.begin("place", false)) return;
    p.putString("name", place().name);
    p.end();
}

void placeApplyTimeZone() {
    setenv("TZ", place().tz, 1);
    tzset();
}
