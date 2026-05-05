#ifndef SCHEDULER_H
#define SCHEDULER_H
#include "Arduino.h"

struct Event {
  unsigned long timestamp;
  uint8_t pin;
  uint8_t state;
  bool isDone;
};

void clearScheduler();
void createTestEvents();
void executeScheduledEvents();
void scheduleEvent(Event event, unsigned int delay);
void offsetAllSchedules(const unsigned long duration);

#endif