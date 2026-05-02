
#include "buttons.h"
#include "scheduler.h"

const uint8_t electroMagnetPins[3] = { A0, A1, A2 };
const uint8_t electroMagnetsCount = sizeof(electroMagnetPins) / sizeof(electroMagnetPins[0]);
const uint8_t rbgLedPins[3] = { 1, 2, 3 };
const uint8_t NO_LIGHT[3] = { 0, 0, 0 };
const uint8_t RED[3] = { 255, 0, 0 };
const uint8_t GREEN[3] = { 0, 255, 0 };
const uint8_t BLUE[3] = { 0, 0, 255 };

enum Mode { OFF,
            PLAY,
            PAUSE,
            COOLDOWN,
            SETUP };

Mode currentMode = OFF;

void setCurrentMode(Mode mode) {
  if (mode == OFF || mode == SETUP) {
    for (uint8_t i = 0; i < electroMagnetsCount; i++) {
      digitalWrite(electroMagnetPins[i], LOW);
    }
    if (mode == OFF) setRGBled(BLUE);
    else setRGBled(NO_LIGHT);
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

void setup() {
  Serial.begin(9600);
  Serial.println("entering setup...");

  for (uint8_t i = 0; i < electroMagnetsCount; i++) {
    pinMode(electroMagnetPins[i], OUTPUT);
  }
  for (uint8_t i = 0; i < 3; i++) {
    pinMode(rbgLedPins[i], OUTPUT);
  }

  setupButtons();
  setupScheduler();
  createTestEvents();
}

void loop() {
  readAllButtons();
  executeScheduledEvents();
}
