#pragma once
#include <FastLED.h>

#define NUM_LEDS 28
#define LED_PIN 19

extern CRGB leds[NUM_LEDS];

void ledsInit();
void ledsSetOff();
void ledsSetGreen();
void ledsSetYellow();
void ledsSetRed();
