#include <esp32-hal-gpio.h>
#include <esp32-hal.h>
#include <Arduino.h>
#include <FastLED.h>
#include <LittleFS.h>
#include <RestfulServer.h>
#include <SensorMonitor.h>
#include <SerialHelper.h>
#include <Wire.h>
#include <program_settings.h>

/* #region Global Sensor Variables */

SensorMonitor monitor;

/* #endregion */

/* #region Global Variables */

static constexpr int MOTOR_PIN = 4;

float means[4] = { 0 };
CRGB leds[NUM_LEDS];
int loopN;

/* #endregion */

/* #region Function Declarations */

void showColor(CRGB);
void readSensorData();

float sumArray(float *, int);
float *calculateMeans();

[[noreturn]] void fatal_error(const char *);

/* #endregion */

/* #region Setup and Loop */

void setup() {
  startSerial();

  Wire.begin();
  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(LED_BRIGHTNESS);

  showColor(BOOTING_LED_COLOR);

  delay(INITIAL_DELAY);
  LittleFS.begin(true);
  serialPrintln("Program starting.", leds);
  initializeServer();

  monitor.initializeSensors();

  if (!monitor.isInitialized()) {
    fatal_error(monitor.getErrorAsMessage());
  }

  serverRegisterSensorMonitor(&monitor);
  serverRegisterMeansArray(means);

  pinMode(MOTOR_PIN, OUTPUT);
}

void loop() {
  if (loopN >= LOOP_DELAY) {
    readSensorData();
    loopN = 0;
  }

  // todo: make the threshold code!
  // it must detect the current threshold
  // and operate the pump
  // the pump must operate until
  // the capacitance is below the threshold.

  if (monitor.getCurrentCapacitance() >= CAPACITANCE_THRESHOLD) {
    int motor_level =
        100 * (monitor.getCurrentCapacitance() / CAPACITANCE_THRESHOLD);
    if (motor_level >= 255)
      motor_level = 255;
    analogWrite(MOTOR_PIN, 250);
  } else {
    analogWrite(MOTOR_PIN, 0);
  }

  handleClients();
  loopN += 2;
  delay(2);
}

/* #endregion */

/* #region Functions */

void showColor(CRGB color) {
  leds[0] = color;
  FastLED.show();
}

void readSensorData() {
  showColor(BLACK_LED_COLOR);

  monitor.readSensors();
  serialPrint(monitor.getCurrentLux(), leds);
  serialPrint(",", leds);
  serialPrint(monitor.getCurrentTemp(), leds);
  serialPrint(",", leds);
  serialPrint(monitor.getCurrentHumidity(), leds);
  serialPrint(",", leds);
  serialPrintln(monitor.getCurrentCapacitance(), leds);

  showColor(WORKING_LED_COLOR);
}

float sumArray(float *arr, int size) {
  float sum = 0.0;

  for (int i = 0; i < size; i++) {
    float reading = arr[i];
    sum += reading;
  }

  return sum;
}

float *calculateMeans() {
  float *luxReadings = monitor.getLuxReadings();
  float *tempReadings = monitor.getTempReadings();
  float *humidityReadings = monitor.getHumidityReadings();
  float *capacitanceReadings = monitor.getCapacitanceReadings();

  float sumLux = sumArray(luxReadings, MAX_READINGS);
  float sumTemp = sumArray(tempReadings, MAX_READINGS);
  float sumHumidity = sumArray(humidityReadings, MAX_READINGS);
  float sumCapacitance = sumArray(capacitanceReadings, MAX_READINGS);

  means[0] = sumLux / monitor.getReadingCount();
  means[1] = sumTemp / monitor.getReadingCount();
  means[2] = sumHumidity / monitor.getReadingCount();
  means[3] = sumCapacitance / monitor.getReadingCount();

  return means;
}

[[noreturn]] void fatal_error(const char *message) {
  while (true) {
    serialPrint("FATAL: ", leds);
    serialPrintln(message, leds);

    if (leds[0] == ERROR_LED_COLOR) {
      showColor(BLACK_LED_COLOR);
    } else {
      showColor(ERROR_LED_COLOR);
    }

    delay(LOOP_DELAY);
  }
}

/* #endregion */