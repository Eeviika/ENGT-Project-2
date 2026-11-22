#include "SensorMonitor.h"

#include <stdexcept>

using namespace std;

#define CHECK_INITIALIZED                                                      \
  if (!initialized)                                                            \
  throw runtime_error("Sensor monitor was not initialized properly.")
#define SET_MIN_MAX(x, min, max)                                               \
  if (x > max)                                                                 \
    max = x;                                                                   \
  else if (x < min)                                                            \
  min = x

SENSOR_MONITOR_ERROR SensorMonitor::getLastError() {
  SENSOR_MONITOR_ERROR lastError = previousError;
  previousError = NONE;
  return lastError;
}

void SensorMonitor::addReading(float *arr, float value) {
  for (int i = 0; i < MAX_READINGS - 1; i++) {
    arr[i] = arr[i + 1];
  }
  arr[MAX_READINGS - 1] = value;
}

const char *SensorMonitor::getErrorAsMessage() {
  switch (getLastError()) {
  case NONE:
    return "No error.";
  case LIGHT_SENSOR_FAILED:
    return "Could not connect to light sensor (VEML7700). Check wiring.";
  case TEMP_SENSOR_FAILED:
    return "Could not connect to temperature sensor (TMP102). Check wiring.";
  case ATMO_SENSOR_FAILED:
    return "Could not connect to atmospheric sensor (BME280). Check wiring.";
  case SOIL_SENSOR_FAILED:
    return "Could not connect to soil moisture sensor (CY8CMBR3). Check "
           "wiring.";
  case CAPACITANCE_READ_FAILED:
    return "Capacitance read failed.";
  default:
    return "An unexpected error occurred.";
  }
}

bool SensorMonitor::isInitialized() { return initialized; }

bool SensorMonitor::initializeSensors() {
  if (initialized)
    return true;

  if (!lightSensor.begin()) {
    previousError = LIGHT_SENSOR_FAILED;
    return false;
  }
  if (!tempSensor.begin()) {
    previousError = TEMP_SENSOR_FAILED;
    return false;
  }
  if (!atmoSensor.beginI2C()) {
    previousError = ATMO_SENSOR_FAILED;
    return false;
  }
  if (!soilMoistureSensor.begin()) {
    previousError = SOIL_SENSOR_FAILED;
    return false;
  }

  initialized = true;

  readSensors();

  minLux = maxLux = lux;
  minTemp = maxTemp = temp;
  minHumidity = maxHumidity = humidity;

  return true;
}

void SensorMonitor::readSensors() {
  CHECK_INITIALIZED;

  lux = lightSensor.getLux();
  temp = tempSensor.readTempC();
  humidity = atmoSensor.readFloatHumidity();
  capacitance = soilMoistureSensor.readCapacitancePF();

  addReading(recentLuxReadings, lux);
  addReading(recentTempReadings, temp);
  addReading(recentHumidityReadings, humidity);
  addReading(recentCapacitanceReadings, capacitance);

  SET_MIN_MAX(lux, minLux, maxLux);
  SET_MIN_MAX(temp, minTemp, maxTemp);
  SET_MIN_MAX(humidity, minHumidity, maxHumidity);

  if (capacitance == 0)
    previousError = CAPACITANCE_READ_FAILED;

  readings++;
  if (readings > MAX_READINGS) {
    readings = MAX_READINGS;
  }
}

int SensorMonitor::getReadingCount() { return readings; }

float SensorMonitor::getCurrentLux() {
  CHECK_INITIALIZED;
  return lux;
}

float *SensorMonitor::getLuxReadings() {
  CHECK_INITIALIZED;
  static float readings[MAX_READINGS];
  std::copy(std::begin(recentLuxReadings), std::end(recentLuxReadings),
            std::begin(readings));
  return readings;
}

float SensorMonitor::getMinLux() {
  CHECK_INITIALIZED;
  return minLux;
}

float SensorMonitor::getMaxLux() {
  CHECK_INITIALIZED;
  return maxLux;
}

float SensorMonitor::getCurrentTemp() {
  CHECK_INITIALIZED;
  return temp;
}

float *SensorMonitor::getTempReadings() {
  CHECK_INITIALIZED;
  static float readings[MAX_READINGS];
  std::copy(std::begin(recentTempReadings), std::end(recentTempReadings),
            std::begin(readings));
  return readings;
}

float SensorMonitor::getMinTemp() {
  CHECK_INITIALIZED;
  return minTemp;
}

float SensorMonitor::getMaxTemp() {
  CHECK_INITIALIZED;
  return maxTemp;
}

float SensorMonitor::getCurrentHumidity() {
  CHECK_INITIALIZED;
  return humidity;
}

float *SensorMonitor::getHumidityReadings() {
  CHECK_INITIALIZED;
  static float readings[MAX_READINGS];
  std::copy(std::begin(recentHumidityReadings),
            std::end(recentHumidityReadings), std::begin(readings));
  return readings;
}

float SensorMonitor::getMinHumidity() {
  CHECK_INITIALIZED;
  return minHumidity;
}

float SensorMonitor::getMaxHumidity() {
  CHECK_INITIALIZED;
  return maxHumidity;
}

float SensorMonitor::getCurrentCapacitance() {
  CHECK_INITIALIZED;
  return capacitance;
}

float *SensorMonitor::getCapacitanceReadings() {
  CHECK_INITIALIZED;
  static float readings[MAX_READINGS];
  std::copy(std::begin(recentCapacitanceReadings),
            std::end(recentCapacitanceReadings), std::begin(readings));
  return readings;
}
