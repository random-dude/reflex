#include "Arduino.h"

void setupDisplay(){};
void showSplashScreen(){};
void initiateCountDown(){};                                     // cooldown before play mode
void showSetupProfileSelection(uint8_t currentProfileIndex){};  // profile selection
void showSetupMinForProfile(uint8_t profileIndex){};            // min selection
void showSetupMaxForProfile(uint8_t profileIndex){};            // max selection
void showStandbyMode(uint8_t value){};                          // number of remaining drops
void showGetSetMode(uint8_t value){};                           // number of remaining drops
void showPlayModeCountDown(uint8_t value) {}                    //; number of remaining drops
void showPauseMode(uint8_t value) {}                            // ;number of remaining drops
void handleDisplay(){};