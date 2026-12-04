#pragma once

#include "SensorMonitor.h"
#include <LittleFS.h>
#include <WebServer.h>
#include <WiFi.h>
#include <esp_wifi_types_generic.h>

static constexpr int SERVER_PORT = 8080;
static constexpr char *WIFI_SSID = "TheDJAYs";
static constexpr char *WIFI_PASS = "!HelloWorld!";

static constexpr char *HANDLE_API_MESSAGE =
    "Hello, world! \n\
You seem to be attempting to access /api itself, which is not valid. \n\
You may instead want to try one of these: \n\
\n\
For getting the current readings: \n\
/api/lux \n\
/api/temp \n\
/api/humidity \n\
/api/capacitance \n\
\n\
For getting the previous N amount of readings: \n\
/api/luxreadings \n\
/api/tempreadings \n\
/api/humidityreadings \n\
/api/capacitancereadings \n\
\n\
For getting the mean of the previous N amount of readings: \n\
/api/meanlux \n\
/api/meantemp \n\
/api/meanhumidity \n\
/api/meancapacitance \n\
\n\
For getting the current state of the pump: \n\
/api/pumpstatus \n\
\n\
";

void setPumpStatus(bool);
void initializeServer();
void handleClients();
void serverRegisterMeansArray(float arr[4]);
void serverRegisterSensorMonitor(SensorMonitor *);