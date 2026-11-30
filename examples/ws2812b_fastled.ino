/*
  NEXUS — WS2812B using FastLED
  Board: classic 5V Arduino Nano
  DIN: D2
  Library: FastLED
*/

#include <FastLED.h>

const byte LED_PIN = 2;
const byte LED_COUNT = 1; // Change to the number of LEDs in your module/strip
CRGB leds[LED_COUNT];

void setup() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, LED_COUNT);
  FastLED.setBrightness(40);
  FastLED.clear(true);
}

void loop() {
  fill_solid(leds, LED_COUNT, CRGB::Red);
  FastLED.show();
  delay(700);

  fill_solid(leds, LED_COUNT, CRGB::Green);
  FastLED.show();
  delay(700);

  fill_solid(leds, LED_COUNT, CRGB::Blue);
  FastLED.show();
  delay(700);

  FastLED.clear(true);
  delay(400);
}
