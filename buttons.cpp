#include "buttons.h"
#include <stdint.h>
#include "Arduino.h"

#define DEBOUNCE_DELAY 50

struct Button {
  uint8_t pin;
  uint8_t lastState;
  unsigned long debouncedAt;
};

Button plusButton{ 4, 0, 0 };
Button minusButton{ 5, 0, 0 };
Button actionButton{ 6, 0, 0 };

Button buttons[3] = { plusButton, minusButton, actionButton };

// debounce button input to mitigate noise
void readButtonState(Button button) {
  const uint8_t currentReading = digitalRead(button.pin);
  const unsigned long currentTime = millis();

  if (currentReading != button.lastState) {
    button.debouncedAt = currentTime;
  }
  if (currentTime - button.debouncedAt > DEBOUNCE_DELAY && currentReading != button.lastState) {
    Serial.print("button");
    Serial.print(button.pin);
    Serial.println("updated");
    button.lastState = currentReading;
  }
}

// declare all buttons pins as inputs and reset state and debounce
void setupButtons() {
  for (uint8_t i = 0; i < 3; i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
    buttons[i].lastState = digitalRead(buttons[i].pin);
    buttons[i].debouncedAt = millis();
  }
}

// will store the state of each button in his struct
ButtonsStatus readAllButtons() {
  for (uint8_t i = 0; i < 3; i++) {
    readButtonState(buttons[i]);
  }
  if (plusButton.lastState) Serial.println("  plus button pressed");
  if (minusButton.lastState) Serial.println("  minus button pressed");
  if (actionButton.lastState) Serial.println("  action button pressed");
  if (plusButton.lastState && minusButton.lastState) {
    Serial.println("plus and minus pressed at the same time -> entering setup mode");
  }
  return { (bool)plusButton.lastState, (bool)minusButton.lastState, (bool)actionButton.lastState };
}