#include "HardwareSerial.h"
#include "SensorMonitor.h"
#include "WebServer.h"
#include <LittleFS.h>
#include <RestfulServer.h>
#include <WiFi.h>
#include <esp_wifi_types_generic.h>
#include <SerialHelper.h>

#define CHECK_REGISTERED if (registeredMonitor == false) return

bool registeredMonitor = false;
bool pumpIsActive = false;
SensorMonitor* ptrMonitor;
WebServer webServer(SERVER_PORT);

void startWiFi(const char *SSID, const char *PASS) {
  WiFi.mode(WIFI_MODE_AP);
  WiFi.softAP(SSID, PASS);

  if (USE_SERIAL) {
    Serial.print("WiFi SSID: ");
    Serial.println(SSID);
    Serial.print("WiFi Password: ");
    Serial.println(PASS);
    Serial.print("Web Server Address: 192.168.4.1:");
    Serial.println(SERVER_PORT);
  }
}

void sendErrorScreen(String text, int error_code) {
  String message = text;
  message += "\n\n";
  message += "URI: ";
  message += webServer.uri();
  message += "\nMethod: ";
  message += (webServer.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += webServer.args();
  message += "\n";
  for (int i = 0; i < webServer.args(); i++) {
    message += " " + webServer.argName(i) + ": " + webServer.arg(i) + "\n";
  }
  webServer.send(error_code, "text/plain", message);
}

void setPumpStatus(bool status) {
  pumpIsActive = status;
}

void sendErrorScreen(const char* text, int error_code) {
  String message = text;
  message += "\n\n";
  message += "URI: ";
  message += webServer.uri();
  message += "\nMethod: ";
  message += (webServer.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += webServer.args();
  message += "\n";
  for (int i = 0; i < webServer.args(); i++) {
    message += " " + webServer.argName(i) + ": " + webServer.arg(i) + "\n";
  }
  webServer.send(error_code, "text/plain", message);
}

void sendJSONValue(float value) {
  String message = "{\"value\":";
  message += value;
  message += "}";

  webServer.send(200, "application/json", message);
}

void sendJSONValue(int value) {
  String message = "{\"value\":";
  message += value;
  message += "}";

  webServer.send(200, "application/json", message);
}

void sendJSONValue(const char* value) {
  String message = "{\"value\":";
  message += value;
  message += "}";

  webServer.send(200, "application/json", message);
}

void sendJSONValue(bool value) {
  const char* text = value ? "true" : "false";

  String message = "{\"value\":";
  message += text;
  message += "}";

  webServer.send(200, "application/json", message);
}

void serveStatic(const char* path, const char* contentType) {
  File serveFile = LittleFS.open(path, "r");

  if (!serveFile) {
    String errorText = "Could not find: \"";
    errorText += path;
    errorText += "\" .";
    sendErrorScreen(errorText, 500);
    return;
  }

  webServer.send(200, contentType, serveFile.readString());
}

void handleRoot() {
  serveStatic("/index.html", "text/html");
}

void handleScript() {
  serveStatic("/script.js", "text/javascript");
}

void handleStyle() {
  serveStatic("/style.css", "text/css");
}

void handleNotFound() {
  sendErrorScreen("Content not found. That page does not exist.", 404);
}

void handleAPI() {
  sendErrorScreen(HANDLE_API_MESSAGE, 400);
}

void handleAPITemp() {
  CHECK_REGISTERED;
  sendJSONValue(ptrMonitor->getCurrentTemp());
}

void handleAPILux() {
  CHECK_REGISTERED;
  sendJSONValue(ptrMonitor->getCurrentLux());
}

void handleAPIHumidity() {
  CHECK_REGISTERED;
  sendJSONValue(ptrMonitor->getCurrentHumidity());
}

void handleAPICapacitance() {
  CHECK_REGISTERED;
  sendJSONValue(ptrMonitor->getCurrentCapacitance());
}

void handleAPIPumpStatus() {
  CHECK_REGISTERED;
  sendJSONValue(pumpIsActive);
}

void initializeServer() {
    startWiFi(WIFI_SSID, WIFI_PASS);

    webServer.on("/", handleRoot);
    webServer.on("/script.js", handleScript);
    webServer.on("/style.css", handleStyle);
    webServer.on("/api", handleAPI);
    webServer.on("/api/lux", handleAPILux);
    webServer.on("/api/temp", handleAPITemp);
    webServer.on("/api/humidity", handleAPIHumidity);
    webServer.on("/api/capacitance", handleAPICapacitance);
    webServer.on("/api/pumpstatus", handleAPIPumpStatus);
    webServer.onNotFound(handleNotFound);
    webServer.begin();
}

void serverRegisterSensorMonitor(SensorMonitor* monitor) {
  registeredMonitor = true;
  ptrMonitor = monitor;
} 

void handleClients() {
    webServer.handleClient();
}