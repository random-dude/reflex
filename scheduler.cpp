#include "scheduler.h"
#include <stdint.h>
#include "Arduino.h"

#define EVENT_BUFFER_SIZE 50

Event scheduledEvents[EVENT_BUFFER_SIZE];
uint8_t eventIndex = 0;

// add delayed events to the scheduler's buffer
void scheduleEvent(Event event, unsigned int delay = 0) {
  if (delay > 0) event.timestamp = millis() + delay;
  event.isDone = false;
  scheduledEvents[eventIndex] = event;
  if (eventIndex < EVENT_BUFFER_SIZE - 1) eventIndex++;
  else eventIndex = 0;
  Serial.print("  added event to schedule in ");
  Serial.print(millis() - scheduledEvents[eventIndex].timestamp);
  Serial.print(" ms at index ");
  Serial.print(eventIndex - 1);
  Serial.print(" to set pin #");
  Serial.print(event.pin);
  Serial.print(" to ");
  Serial.println(event.state);
}

// this will parse the buffer to find and execute active scheduled events
void executeScheduledEvents() {
  for (int8_t i = 0; i < EVENT_BUFFER_SIZE; i++) {  // this will cause overflow if SCHEDULE_BUFFER_SIZE is set over 255, however the lack of memory available will prevent it.
    if (!scheduledEvents[i].isDone && scheduledEvents[i].timestamp <= millis()) {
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

// initializing buffer with inactive events
void clearScheduler() {
  for (uint8_t i = 0; i < EVENT_BUFFER_SIZE; i++) {
    scheduledEvents[i].isDone = true;
  }
}

void offsetAllSchedules(const unsigned long duration) {
  const unsigned long currentTime = millis();
  for (uint8_t i = 0; i < EVENT_BUFFER_SIZE; i++) {
    if (!scheduledEvents[i].isDone && scheduledEvents[i].timestamp > currentTime) {
      scheduledEvents[i].timestamp += duration;
      Serial.print("  rescheduled event for ");
      Serial.print(duration);
      Serial.print(" ms ");
    }
  }
}

// void scheduleElectroMagnetsdrops(const uint8_t min, const uint8_t max, uint8_t emPins[electroMagnetsCount]) {
//   // first we shuffle the emPins array at random
//   for (uint8_t i = 0; i < electroMagnetsCount; i++) {
//     uint8_t n = random(0, electroMagnetsCount);
//     const uint8_t currentPin = emPins[n];
//     emPins[n] = emPins[i];
//     emPins[i] = currentPin;
//   }

//   // then we schedule an event for each pin at a random delay between min and max
//   for (uint8_t i = 0; i < electroMagnetsCount; i++) {
//     const uint8_t delay = random(min, max);
//     const unsigned long timestamp = millis()+delay;
//     const uint8_t pin = emPins[i];
//     scheduleEvent({timestamp, pin, LOW, false});
//   }
// }


// FIXME: debug
void createTestEvents() {
  Serial.println("initializing test events");

  Event firstTestEvent = { 0, 2, LOW, false };
  scheduleEvent(firstTestEvent, 2000);
  Event secondTestEvent = { 0, 4, LOW, false };
  scheduleEvent(secondTestEvent, 4000);
  Event thirdTestEvent = { 0, 5, LOW, false };
  scheduleEvent(thirdTestEvent, 6000);
}