/*
  NEXUS — WS2812B using Adafruit NeoPixel
  Board: classic 5V Arduino Nano
  DIN: D2
  Library: Adafruit NeoPixel
*/

#include <Adafruit_NeoPixel.h>

const byte LED_PIN = 2;
const byte LED_COUNT = 1; // Change to the number of LEDs in your module/strip

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();
  strip.setBrightness(40); // 0..255; keep brightness modest for testing
  strip.show();            // Start with LEDs off
}

void loop() {
  strip.fill(strip.Color(255, 0, 0)); // Red
  strip.show();
  delay(700);

  strip.fill(strip.Color(0, 255, 0)); // Green
  strip.show();
  delay(700);

  strip.fill(strip.Color(0, 0, 255)); // Blue
  strip.show();
  delay(700);

  strip.clear();
  strip.show();
  delay(400);
}
