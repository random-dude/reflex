#ifndef SETTINGS_H
#define SETTINGS_H

#include "Arduino.h"
#define PROFILES_COUNT 3

struct Profile {
  unsigned long minDelay;
  unsigned long maxDelay;
  uint16_t color;
};

struct EEPROM_Profile {
  Profile profile;
  uint8_t selectedProfile;
  uint8_t checksum;
};

Profile *readSettings();
void saveSettings(Profile *profile, uint8_t selectedProfile);


#endif