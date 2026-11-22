#pragma once

#include <SparkFunBME280.h>
#include <SparkFunTMP102.h>
#include <SparkFun_CY8CMBR3.h>
#include <SparkFun_VEML7700_Arduino_Library.h>

static constexpr int MAX_READINGS = 50;

enum SENSOR_MONITOR_ERROR {
  NONE,
  LIGHT_SENSOR_FAILED,
  TEMP_SENSOR_FAILED,
  ATMO_SENSOR_FAILED,
  SOIL_SENSOR_FAILED,
  CAPACITANCE_READ_FAILED,
};

class SensorMonitor {
private:
  VEML7700 lightSensor;
  TMP102 tempSensor;
  BME280 atmoSensor;
  SfeCY8CMBR3ArdI2C soilMoistureSensor;

  float recentLuxReadings[MAX_READINGS] = { 0 };
  float recentTempReadings[MAX_READINGS] = { 0 };
  float recentHumidityReadings[MAX_READINGS] = { 0 };
  float recentCapacitanceReadings[MAX_READINGS] = { 0 };

  float minLux = 0, lux = 0, maxLux = 0;
  float minTemp = 0, temp = 0, maxTemp = 0;
  float minHumidity = 0, humidity = 0, maxHumidity = 0;
  float capacitance = 0;

  int readings = 0;

  bool initialized = false;
  SENSOR_MONITOR_ERROR previousError = NONE;

  void addReading(float*, float);

public:
  SENSOR_MONITOR_ERROR getLastError();
  const char *getErrorAsMessage();
  bool isInitialized();
  bool initializeSensors();
  void readSensors();
  int getReadingCount();
  float getCurrentLux();
  float* getLuxReadings();
  float getMinLux();
  float getMaxLux();
  float getCurrentTemp();
  float* getTempReadings();
  float getMinTemp();
  float getMaxTemp();
  float getCurrentHumidity();
  float* getHumidityReadings();
  float getMinHumidity();
  float getMaxHumidity();
  float getCurrentCapacitance();
  float* getCapacitanceReadings();
};