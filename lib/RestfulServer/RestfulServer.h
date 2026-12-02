#pragma once

#include <WebServer.h>
#include <LittleFS.h>
#include "WiFi.h"
#include "esp_wifi_types_generic.h"

static constexpr int SERVER_PORT = 80;
static constexpr char *WIFI_SSID = "ESP32S3-Wifi";
static constexpr char *WIFI_PASS = "!HelloWorld!";

class SensorServer {
private:

};