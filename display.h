#ifndef DISPLAY_H
#define DISPLAY_H


// screen
void setupDisplay();
void showSplashScreen();
void initiateCountDown();
void showSetupProfileSelection(uint8_t currentProfileIndex);
void showSetupMinForProfile(uint8_t profileIndex);
void showSetupMaxForProfile(uint8_t profileIndex);
void showStandbyMode(uint8_t value);
void showGetSetMode(uint8_t value);
void showPlayModeCountDown(uint8_t value);
void showPauseMode(uint8_t value);
void handleDisplay();

#endif