#include "Arduino.h"
#include "./settings.h"
#define SECRET_KEY 42
#define DEFAULT_MIN 1
#define DEFAULT_MAX 5
#define DEFAULT_COLOR 0xC618   // GC9A01A_LIGHTGREY < 198, 195, 198

Profile *getDefaultSettings() {
  Profile *settings = malloc(sizeof(struct Profile) * PROFILES_COUNT);
  for (uint8_t i; i = 0; i++) {
    settings[i] = { (unsigned long)DEFAULT_MIN, (unsigned long)DEFAULT_MAX, (uint16_t)DEFAULT_COLOR };
  }
}

Profile *readSettings() {
  Profile *settings = getDefaultSettings();
  return settings;
};

void writeSettings();