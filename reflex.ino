
#include "buttons.h"
#define EVENT_BUFFER_SIZE 100

const uint8_t electroMagnetPins[3] = { A0, A1, A2 };
const uint8_t electroMagnetsCount = sizeof(electroMagnetPins) / sizeof(electroMagnetPins[0]);
const uint8_t rbgLedPins[3] = { 1, 2, 3 };
const uint8_t NO_LIGHT[3] = { 0, 0, 0 };
const uint8_t RED[3] = { 255, 0, 0 };
const uint8_t GREEN[3] = { 0, 255, 0 };
const uint8_t BLUE[3] = { 0, 0, 255 };

struct Event {
  unsigned long timestamp;
  uint8_t pin;
  uint8_t state;
  bool isDone;
};

enum Mode { OFF,
            PLAY,
            PAUSE,
            COOLDOWN,
            SETUP };

Mode currentMode = OFF;
unsigned long currentTime;
Event scheduledEvents[EVENT_BUFFER_SIZE];
uint8_t eventIndex = 0;



void scheduleEvent(Event event, unsigned int delay = 0) {
  if (delay > 0) event.timestamp = currentTime + delay;
  event.isDone = false;
  scheduledEvents[eventIndex] = event;
  if(eventIndex < EVENT_BUFFER_SIZE -1) eventIndex++;
  else eventIndex=0;
  Serial.print("  added event to schedule in ");
  Serial.print(millis()-scheduledEvents[eventIndex].timestamp);
  Serial.print(" ms at index ");
  Serial.print(eventIndex-1);
  Serial.print(" to set pin #");
  Serial.print(event.pin);
  Serial.print(" to ");
  Serial.println(event.state);
}

void executeScheduledEvents() {
  for (int8_t i = 0; i < EVENT_BUFFER_SIZE; i++) {  // this will cause overflow if SCHEDULE_BUFFER_SIZE is set over 255, however the lack of memory available will prevent it.
    if (!scheduledEvents[i].isDone && scheduledEvents[i].timestamp <= currentTime) {
      Serial.print("executing event #");
      Serial.print(i);
      Serial.print(", switching pin ");
      Serial.print(scheduledEvents[i].pin);
      Serial.print(" to state ");
      Serial.println(scheduledEvents[i].state);
      digitalWrite(scheduledEvents[i].pin, scheduledEvents[i].state);
      scheduledEvents[i].isDone = true;
    }
  }
}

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

  // initializing buffer with inactive events
  for (uint8_t i=0; i< EVENT_BUFFER_SIZE; i++){
    scheduledEvents[i].isDone = true;
  }
  Serial.println("initializing test events");

  Event firstTestEvent = { 0, electroMagnetPins[1], LOW, false };
  scheduleEvent(firstTestEvent, 2000);
  Event secondTestEvent = { 0, electroMagnetPins[2], LOW, false };
  scheduleEvent(secondTestEvent, 4000);
  Event thirdTestEvent = { 0, electroMagnetPins[3], LOW, false };
  scheduleEvent(thirdTestEvent, 6000);
}

void loop() {
  currentTime = millis();
  readAllButtons();
  executeScheduledEvents();
}
