#include <Arduino.h>
#include <FastLED.h>
#include <Wire.h>

#include <SparkFunBME280.h>
#include <SparkFunTMP102.h>
#include <SparkFun_CY8CMBR3.h>
#include <SparkFun_VEML7700_Arduino_Library.h>

#include <SensorMonitor.h>
#include <SerialHelper.h>
#include <program_settings.h>

/* #region Global Sensor Variables */

SensorMonitor sensorMonitor;

/* #endregion */

/* #region Global Variables */

CRGB leds[NUM_LEDS];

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
  if (USE_SERIAL) {
    Serial.begin(SERIAL_BAUD_RATE);
  }

  Wire.begin();
  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(LED_BRIGHTNESS);

  showColor(BOOTING_LED_COLOR);

  delay(INITIAL_DELAY);
  serialPrintln("Program starting.", leds);

  sensorMonitor.initializeSensors();

  if (!sensorMonitor.isInitialized()) {
    fatal_error(sensorMonitor.getErrorAsMessage());
  }
}

void loop() {
  readSensorData();
  delay(LOOP_DELAY);
}

/* #endregion */

/* #region Functions */

void showColor(CRGB color) {
  leds[0] = color;
  FastLED.show();
}

void readSensorData() {
  showColor(BLACK_LED_COLOR);

  sensorMonitor.readSensors();
  serialPrint(sensorMonitor.getCurrentLux(), leds);
  serialPrint(",", leds);
  serialPrint(sensorMonitor.getCurrentTemp(), leds);
  serialPrint(",", leds);
  serialPrint(sensorMonitor.getCurrentHumidity(), leds);
  serialPrint(",", leds);
  serialPrintln(sensorMonitor.getCurrentCapacitance(), leds);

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
  static float means[4];

  float *luxReadings = sensorMonitor.getLuxReadings();
  float *tempReadings = sensorMonitor.getTempReadings();
  float *humidityReadings = sensorMonitor.getHumidityReadings();
  float *capacitanceReadings = sensorMonitor.getCapacitanceReadings();

  float sumLux = sumArray(luxReadings, MAX_READINGS);
  float sumTemp = sumArray(tempReadings, MAX_READINGS);
  float sumHumidity = sumArray(humidityReadings, MAX_READINGS);
  float sumCapacitance = sumArray(capacitanceReadings, MAX_READINGS);

  means[0] = sumLux / sensorMonitor.getReadingCount();
  means[1] = sumTemp / sensorMonitor.getReadingCount();
  means[2] = sumHumidity / sensorMonitor.getReadingCount();
  means[3] = sumCapacitance / sensorMonitor.getReadingCount();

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