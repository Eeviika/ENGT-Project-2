#include <FastLED.h>
#include <cstdint>

/// Brightness for the LED.
static constexpr uint8_t LED_BRIGHTNESS = 10;

/// Baud rate to communicate over Serial with.
static constexpr uint32_t SERIAL_BAUD_RATE = 115200;

/// LED color for black. Convenient alias.
static constexpr CRGB BLACK_LED_COLOR = CRGB::Black;

/// LED color for displaying that the board is currently setting up.
static constexpr CRGB BOOTING_LED_COLOR = CRGB::White;

/// LED color for displaying that the board is currently working.
static constexpr CRGB WORKING_LED_COLOR = CRGB::Blue;

/// LED color for displaying that the board has encountered an error.
static constexpr CRGB ERROR_LED_COLOR = CRGB::Red;

/// LED color for displaying that the board is trying to print via Serial.
static constexpr CRGB SERIAL_LED_COLOR = CRGB::Orange;

/// The amount of loops to do.
static constexpr uint16_t READINGS_LIMIT = 50;

/// Time to delay before looping.
static constexpr uint16_t LOOP_DELAY = 1000;

/// Time to delay before starting the program.
static constexpr uint16_t INITIAL_DELAY = 2500;

/// Capacitance threshold where pump is activated to drain water;
static constexpr float CAPACITANCE_THRESHOLD = 0.0;

/// Determines whether to output to serial.
/// You should turn this off when disconnecting the board,
/// as the program will hang (lag) when attempting to print to Serial.
/// This is an ESP32S3 bug, and we can't do anything ourselves.
static constexpr bool USE_SERIAL = false;