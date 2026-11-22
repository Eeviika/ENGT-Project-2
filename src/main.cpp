#include <Arduino.h>
#include <FastLED.h>
#include <Wire.h>

#include <SparkFunBME280.h>
#include <SparkFunTMP102.h>
#include <SparkFun_CY8CMBR3.h>
#include <SparkFun_VEML7700_Arduino_Library.h>

#include <SensorMonitor.h>
#include <program_settings.h>

/* #region Global Sensor Variables */

SensorMonitor sensorMonitor;

/* #endregion */

/* #region Global Variables */

CRGB leds[NUM_LEDS];
HWCDC hwcdc;

static int readings = 0;

// Light sensor units:
static float recentLuxReadings[READINGS_LIMIT];

// Pressure sensor units:
static float recentPascalReadings[READINGS_LIMIT];

// Temperature sensor units (in Celcius):
static float recentTempReadings[READINGS_LIMIT];

// Soil moisture sensor units:
static float recentCapacitanceReadings[READINGS_LIMIT];

/* #endregion */

/* #region Function Declarations */

void showColor(CRGB);
void readSensorData();

float sumArray(float *, int);
float *calculateMeans();

bool isSerialOK();
void serialPrint(const char *);
void serialPrintln(const char *);
void serialPrint(float);
void serialPrintln(float);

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
  serialPrintln("Program starting.");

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
  serialPrint(sensorMonitor.getCurrentLux());
  serialPrint(",");
  serialPrint(sensorMonitor.getCurrentTemp());
  serialPrint(",");
  serialPrint(sensorMonitor.getCurrentHumidity());
  serialPrint(",");
  serialPrintln(sensorMonitor.getCurrentCapacitance());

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

  static float meanLux = sumArray(recentLuxReadings, readings) / readings;
  static float meanTemp = sumArray(recentTempReadings, readings) / readings;
  static float meanPascals =
      sumArray(recentPascalReadings, readings) / readings;
  static float meanCapacitance =
      sumArray(recentCapacitanceReadings, readings) / readings;

  means[0] = meanLux;
  means[1] = meanTemp;
  means[2] = meanPascals;
  means[3] = meanCapacitance;

  return means;
}

[[noreturn]] void fatal_error(const char *message) {
  while (true) {
    serialPrint("FATAL: ");
    serialPrintln(message);

    if (leds[0] == ERROR_LED_COLOR) {
      showColor(BLACK_LED_COLOR);
    } else {
      showColor(ERROR_LED_COLOR);
    }

    delay(LOOP_DELAY);
  }
}

bool isSerialOK() {
  return Serial.isConnected() && Serial.isPlugged() && USE_SERIAL;
}

void serialPrint(const char *text) {
  if (!isSerialOK()) {
    return;
  }
  CRGB originalColor = leds[0];
  showColor(SERIAL_LED_COLOR);
  Serial.print(text);
  showColor(originalColor);
}

void serialPrintln(const char *text) {
  if (!isSerialOK()) {
    return;
  }
  CRGB originalColor = leds[0];
  showColor(SERIAL_LED_COLOR);
  Serial.println(text);
  showColor(originalColor);
}

void serialPrint(float num) {
  if (!isSerialOK()) {
    return;
  }
  CRGB originalColor = leds[0];
  showColor(SERIAL_LED_COLOR);
  Serial.print(num);
  showColor(originalColor);
}

void serialPrintln(float num) {
  if (!isSerialOK()) {
    return;
  }
  CRGB originalColor = leds[0];
  showColor(SERIAL_LED_COLOR);
  Serial.println(num);
  showColor(originalColor);
}

/* #endregion */