#include <Adafruit_NeoPixel.h>

// How many WS2812 LEDs are connected on the board (usually 1)
#define NUM_LEDS 1

// Candidate pins to probe
const int pinsToTest[] = {38, 48};
const int numPins = sizeof(pinsToTest) / sizeof(pinsToTest[0]);

// Brightness (keep low to avoid glare/power spikes)
const uint8_t BRIGHT = 20;  // 0..255

// Each probe shows R->G->B for this many milliseconds each
const uint16_t STEP_MS = 1000;

Adafruit_NeoPixel *strip = nullptr;

void showRGB(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < NUM_LEDS; i++) {
    strip->setPixelColor(i, strip->Color(r, g, b));
  }
  strip->show();
}

void probePin(int gpio) {
  // Delete old instance (if any) and create a new one on this GPIO
  if (strip) { delete strip; strip = nullptr; }

  strip = new Adafruit_NeoPixel(NUM_LEDS, gpio, NEO_GRB + NEO_KHZ800);
  strip->begin();
  strip->setBrightness(BRIGHT);
  strip->clear();
  strip->show();

  Serial.print(F("\n=== Probing GPIO "));
  Serial.print(gpio);
  Serial.println(F(" ==="));
  Serial.println(F("You should see: RED, then GREEN, then BLUE"));

  // RED
  showRGB(255, 0, 0);
  delay(STEP_MS);
  // GREEN
  showRGB(0, 255, 0);
  delay(STEP_MS);
  // BLUE
  showRGB(0, 0, 255);
  delay(STEP_MS);

  // Turn off before switching pins
  strip->clear();
  strip->show();
  delay(300);
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println(F("\nESP32-S3 WS2812 Pin Probe (GPIO 38 vs 48)"));
  Serial.println(F("Install Adafruit NeoPixel library if not already."));
}

void loop() {
  for (int i = 0; i < numPins; i++) {
    probePin(pinsToTest[i]);
  }
}

