#include "SerialHelper.h"

#include <HardwareSerial.h>

void setColor(CRGB *leds, CRGB targetColor) {
  leds[0] = targetColor;
  FastLED.show();
}

bool isSerialOk() {
  return USE_SERIAL && Serial.isConnected() && Serial.isPlugged();
}

void startSerial() {
  if (USE_SERIAL) {
    Serial.begin(SERIAL_BAUD_RATE);
  }
}

void serialPrint(const char *message, CRGB *leds) {
  if (!isSerialOk())
    return;

  CRGB originalColor = leds[0];
  setColor(leds, SERIAL_LED_COLOR);

  Serial.print(message);

  setColor(leds, originalColor);
}

void serialPrintln(const char *message, CRGB *leds) {
  if (!isSerialOk())
    return;

  CRGB originalColor = leds[0];
  setColor(leds, SERIAL_LED_COLOR);

  Serial.println(message);

  setColor(leds, originalColor);
}

void serialPrint(float value, CRGB *leds) {
  if (!isSerialOk())
    return;

  CRGB originalColor = leds[0];
  setColor(leds, SERIAL_LED_COLOR);

  Serial.print(value);

  setColor(leds, originalColor);
}

void serialPrintln(float value, CRGB *leds) {
  if (!isSerialOk())
    return;

  CRGB originalColor = leds[0];
  setColor(leds, SERIAL_LED_COLOR);

  Serial.println(value);

  setColor(leds, originalColor);
}