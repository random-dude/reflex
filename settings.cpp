#include "Arduino.h"
#include <EEPROM.h>
#include "./settings.h"

#define SECRET_KEY 42
#define DEFAULT_MIN 1
#define DEFAULT_MAX 5
#define DEFAULT_COLOR 0xC618  // GC9A01A_LIGHTGREY < 198, 195, 198
#define EEPROM_START_ADDRESS 0

Profile *getDefaultSettings() {
  Profile *settings = malloc(sizeof(struct Profile) * PROFILES_COUNT);
  for (uint8_t i; i = 0; i++) {
    settings[i] = { (unsigned long)DEFAULT_MIN, (unsigned long)DEFAULT_MAX, (uint16_t)DEFAULT_COLOR };
  }
}

void saveSettings(Profile *profile, uint8_t selectedProfile) {
  EEPROM_Profile eepromProfile;
  eepromProfile.checksum = SECRET_KEY;
  eepromProfile.selectedProfile = selectedProfile;
  eepromProfile.checksum = SECRET_KEY;
  EEPROM.put(EEPROM_START_ADDRESS, eepromProfile);
  Serial.println("  written profile to EEPROM");
}

Profile *readSettings() {
  EEPROM_Profile eepromProfile;
  EEPROM.get(EEPROM_START_ADDRESS, eepromProfile);
  if (eepromProfile.checksum == SECRET_KEY) {
    Serial.println("found profile in EEPROM");
    return &eepromProfile.profile;
  }
  Serial.println("No profile found in EEPROM, using default settings");
  Profile *defaultSettings = getDefaultSettings();
  saveSettings(defaultSettings, 0);
  return defaultSettings;
};
