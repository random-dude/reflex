#ifndef SETTINGS_H
#define SETTINGS_H

#include "Arduino.h"
#define PROFILES_COUNT 3

struct Profile {
  unsigned long minDelay;
  unsigned long maxDelay;
  uint16_t color;
};

Profile *readSettings();
void writeSettings();


#endif