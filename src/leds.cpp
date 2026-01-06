#include "leds.h"

CRGB leds[NUM_LEDS];

void ledsInit() {
    FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(40); // #/255=X%
    FastLED.setMaxPowerInVoltsAndMilliamps(5, 400);
    FastLED.clear();
    FastLED.show();
}

void ledsSetOff() {
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
}

void ledsSetGreen() {
    fill_solid(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
}

void ledsSetYellow() {
    fill_solid(leds, NUM_LEDS, CRGB::Yellow);
    FastLED.show();
}

void ledsSetRed() {
    fill_solid(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
}
