#include <stdint.h>
#include "Arduino.h"

#define electroMagnetsCount 3

const uint8_t electroMagnetPins[electroMagnetsCount] = { A0, A1, A2 };

void activateAllElectroMagnets(){
 for (uint8_t i = 0; i < electroMagnetsCount; i++) {
      digitalWrite(electroMagnetPins[i], HIGH);
    }
}

void setupEM(){
for (uint8_t i = 0; i < electroMagnetsCount; i++) {
    pinMode(electroMagnetPins[i], OUTPUT);
  }
}

