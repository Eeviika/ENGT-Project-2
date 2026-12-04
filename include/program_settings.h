#include <FastLED.h>
#include <cstdint>

/// Brightness for the LED.
static constexpr uint8_t LED_BRIGHTNESS = 10;

/// LED color for black. Convenient alias.
static constexpr CRGB BLACK_LED_COLOR = CRGB::Black;

/// LED color for displaying that the board is currently setting up.
static constexpr CRGB BOOTING_LED_COLOR = CRGB::White;

/// LED color for displaying that the board is currently working.
static constexpr CRGB WORKING_LED_COLOR = CRGB::Blue;

/// LED color for displaying that the board has encountered an error.
static constexpr CRGB ERROR_LED_COLOR = CRGB::Red;

/// The amount of loops to do.
static constexpr uint16_t READINGS_LIMIT = 50;

/// Time to delay before looping.
static constexpr uint16_t LOOP_DELAY = 1000;

/// Time to delay before starting the program.
static constexpr uint16_t INITIAL_DELAY = 2500;

/// Capacitance threshold where pump is activated to drain water;
static constexpr float CAPACITANCE_THRESHOLD = 60.0;

/// Pin number the motor should be connected to.
static constexpr int MOTOR_PIN = 4;