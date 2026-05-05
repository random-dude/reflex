#include "scheduler.h"
#include "buttons.h"
#include "EM.h"

// TODO: https://github.com/PaintYourDragon/Adafruit_GC9A01A/blob/main/examples/graphicstest/graphicstest.ino
// TODO: move modes outside of this files
// TODO: move LCD outside of this files

const uint8_t rbgLedPins[3] = { 1, 2, 3 };
const uint8_t NO_LIGHT[3] = { 0, 0, 0 };
const uint8_t RED[3] = { 255, 0, 0 };
const uint8_t GREEN[3] = { 0, 255, 0 };
const uint8_t BLUE[3] = { 0, 0, 255 };

enum Mode {
  OFF,
  PLAY,
  PAUSE,
  COOLDOWN,
  SETUP
};

Mode currentMode = OFF;

void setCurrentMode(Mode mode) {
  if (mode == OFF || mode == SETUP) {
    activateAllElectroMagnets();
    if (mode == OFF)
      setRGBled(BLUE);
    else
      setRGBled(NO_LIGHT);
  } else if (mode == PAUSE) {
    setRGBled(RED);
  } else if (mode == PLAY) {
    setRGBled(GREEN);
  }
  currentMode = mode;
}

void setRGBled(uint8_t RGBvalue[]) {
  Serial.println("setting rgb led to ");
  for (uint8_t i = 0; i < 3; i++) {
    digitalWrite(rbgLedPins[i], RGBvalue[i]);
  }
}

void scheduleElectroMagnetsdrops(const unsigned long min, const unsigned long max, uint8_t emPins[electroMagnetsCount]) {
  // first we shuffle the emPins array at random
  for (uint8_t i = 0; i < electroMagnetsCount; i++) {
    uint8_t n = random(0, electroMagnetsCount);
    const uint8_t currentPin = emPins[n];
    emPins[n] = emPins[i];
    emPins[i] = currentPin;
  }

  // then we schedule an event for each pin at a random delay between min and max
  unsigned long timestamp = millis();
  for (uint8_t i = 0; i < electroMagnetsCount; i++) {
    const unsigned long delay = random(min, max);
    timestamp = timestamp + delay;
    const uint8_t pin = emPins[i];
    Event event = { timestamp, pin, (uint8_t)LOW, false };
    scheduleEvent(event);
  }
}

// settings
//  10 profiles with min drop time and max drop time
void readSettings() {}
void writeSettings() {}

// + and - at the same time -> setup
// profile choice, + and - will increase or decrease the selected profile
// action will edit the selected profile, if no button for 3s, return to standby mode
// if action was pressed, + and minus will increase the minimal time
// action will switch to the maximum time
// + and - will increase or decrease the maximum time
// no action for 5 s will set the value and return to the profile selected
// no action for 3s will save and quit to standby mode

// screen
void showSplashScreen() {}
void initiateCountDown() {}                                     // cooldown before play mode
void showSetupProfileSelection(uint8_t currentProfileIndex) {}  // profile selection
void showSetupMinForProfile(uint8_t profileIndex) {}            // min selection
void showSetupMaxForProfile(uint8_t profileIndex) {}            // max selection
void showStandbyMode(uint8_t value) {}                          // number of remaining drops
void showGetSetMode(uint8_t value) {}                           // number of remaining drops
void showPlayModeCountDown(uint8_t value) {}                    // number of remaining drops
void showPauseMode(uint8_t value) {}                            // number of remaining drops
void handleDisplay() {}

void setup() {
  Serial.begin(9600);
  Serial.println("entering setup...");

  setupEM();

  for (uint8_t i = 0; i < 3; i++) {
    pinMode(rbgLedPins[i], OUTPUT);
  }

  setupButtons();
  clearScheduler();
  createTestEvents();
  // FIXME: debug
  scheduleElectroMagnetsdrops(3000, 10000, electroMagnetPins);
  Serial.println("setup done");
}

void loop() {
  ButtonsStatus buttonStatus = readAllButtons();
  executeScheduledEvents();
}
