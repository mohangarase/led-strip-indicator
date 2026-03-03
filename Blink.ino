#include <Adafruit_NeoPixel.h>

#define LED_PIN     28    // GP28
#define LED_COUNT   8     // Total LEDs in strip

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Function to generate rainbow colors
uint32_t Wheel(byte WheelPos) {
  WheelPos = 255 - WheelPos;
  if(WheelPos < 85) {
    return strip.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  } else if(WheelPos < 170) {
    WheelPos -= 85;
    return strip.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  } else {
    WheelPos -= 170;
    return strip.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
  }
}

void setup() {
  strip.begin();
  strip.show(); // Initialize all LEDs to off
}

void loop() {
  static byte colorIndex = 0; // Color changing index

  // Cumulative LEDs ON
  for(int i = 0; i < LED_COUNT; i++) {
    for(int j = 0; j <= i; j++) {
      strip.setPixelColor(j, Wheel(colorIndex + j*10)); // Each LED gets slightly different color
    }
    strip.show();
    delay(100); // Speed of adding LEDs
  }

  // Reset for next cycle
  strip.clear();
  strip.show();

  // Increment color index to shift colors in next cycle
  colorIndex += 20;
}