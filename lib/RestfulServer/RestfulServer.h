#pragma once

#include <WebServer.h>
#include <LittleFS.h>
#include <WiFi.h>
#include <esp_wifi_types_generic.h>

static constexpr int SERVER_PORT = 8080;
static constexpr char *WIFI_SSID = "TheDJAYs";
static constexpr char *WIFI_PASS = "!HelloWorld!";

void initializeServer();
void handleClients();