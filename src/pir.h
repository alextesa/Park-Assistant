#ifndef PIR_H
#define PIR_H

#include <Arduino.h>

void pirInit(uint8_t pin);
bool pirMotionDetected();
void pirEnableWakeup();

#endif
