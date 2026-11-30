#include <Arduino.h>
#include <FastLED.h>
#include <DevLab_AudioTools.h>
#include "BluetoothA2DPSink.h"

#define LED_PIN 27
#define BUTTON_PIN 39
#define LOUDNESS_THRESHOLD 300

CRGB leds[1];
volatile bool alertTriggered = false;
unsigned long ignoreUntil = 0;

// Receives the audio the phone sends and checks whether it's loud enough
class AudioDetector : public Print {
 public:
  size_t write(uint8_t b) override { return 1; }
  size_t write(const uint8_t *data, size_t len) override {
    const int16_t *samples = (const int16_t *)data;
    size_t count = len / 2;
    for (size_t i = 0; i < count; i++) {
      int s = samples[i];
      if (s < 0) s = -s;
      if (s > LOUDNESS_THRESHOLD) {
        alertTriggered = true;
        break;
      }
    }
    return len;
  }
};

AudioDetector detector;
BluetoothA2DPSink a2dp_sink(detector);

void showColor(CRGB color) {
  leds[0] = color;
  FastLED.show();
}

void setup() {
  Serial.begin(115200);
  delay(5000);
  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, 1);
  FastLED.setBrightness(40);
  showColor(CRGB::Green);          // green = idle, waiting

  pinMode(BUTTON_PIN, INPUT);      // button reads LOW when pressed

  a2dp_sink.start("Notif-Brick");
  Serial.println("Ready: pair 'Notif-Brick' in your phone's Bluetooth settings");
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {   // button pressed: reset
    alertTriggered = false;
    ignoreUntil = millis() + 2000;        // ignore leftover sound for 2 seconds
    showColor(CRGB::Green);
  }

  if (millis() < ignoreUntil) {
    alertTriggered = false;
  } else if (alertTriggered) {
    showColor(CRGB::Red);                 // red = notification heard
  }

  delay(20);
}