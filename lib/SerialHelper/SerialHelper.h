#pragma once

#include <FastLED.h>

/// Determines whether to output to serial.
/// You should turn this off when disconnecting the board,
/// as the program will hang (lag) when attempting to print to Serial.
/// This is an ESP32S3 bug, and we can't do anything ourselves.
static constexpr bool USE_SERIAL = false;

/// LED color for displaying that the board is trying to print via Serial.
static constexpr CRGB SERIAL_LED_COLOR = CRGB::Orange;

/// Baud rate to communicate over Serial with.
static constexpr uint32_t SERIAL_BAUD_RATE = 115200;

bool isSerialOk();

void startSerial();

void serialPrint(const char *, CRGB *);
void serialPrint(float, CRGB *);

void serialPrintln(const char *, CRGB *);
void serialPrintln(float, CRGB *);