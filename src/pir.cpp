#include "pir.h"
#include "esp_sleep.h"

static uint8_t pirPin;

void pirInit(uint8_t pin) {
    pirPin = pin;
    pinMode(pirPin, INPUT);
}

bool pirMotionDetected() {
    return digitalRead(pirPin) == HIGH;
}

void pirEnableWakeup() {
    esp_sleep_enable_ext0_wakeup((gpio_num_t)pirPin, 1); // wake on HIGH
}
