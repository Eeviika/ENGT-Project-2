#include "HardwareSerial.h"
#include "SensorMonitor.h"
#include "WString.h"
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
float* serverMeans;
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
  String message = "";
  message += value;

  webServer.send(200, "application/json", message);
}

void sendJSONValue(int value) {
  String message = "";
  message += value;

  webServer.send(200, "application/json", message);
}

void sendJSONValue(const char* value) {
  String message = "";
  message += value;

  webServer.send(200, "application/json", message);
}

void sendJSONValue(bool value) {
  const char* text = value ? "true" : "false";

  String message = "";
  message += text;

  webServer.send(200, "application/json", message);
}

String createJSONArray(float* values, int startingIndex, int size) {
  String json = "[";

  for (int i = startingIndex; i < size; i++) {
    float value = values[i];
    json += value;
    if (i + 1 < size) {
      json += ",";
    }
  }

  return json;
}

void sendJSONArray(float* values) {
  String json = createJSONArray(values, 50 - ptrMonitor->getReadingCount(), 50);

  webServer.send(200, "application/json", json);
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

void handleAPILuxReadings() {
  CHECK_REGISTERED;
  sendJSONArray(ptrMonitor->getLuxReadings());
}

void handleAPITempReadings() {
  CHECK_REGISTERED;
  sendJSONArray(ptrMonitor->getTempReadings());
}

void handleAPIHumidityReadings() {
  CHECK_REGISTERED;
  sendJSONArray(ptrMonitor->getTempReadings());
}

void handleAPICapacitanceReadings() {
  CHECK_REGISTERED;
  sendJSONArray(ptrMonitor->getCapacitanceReadings());
}

void handleAPIMeanLux() {
  CHECK_REGISTERED;
  sendJSONValue(serverMeans[0]);
}

void handleAPIMeanTemp() {
  CHECK_REGISTERED;
  sendJSONValue(serverMeans[1]);
}

void handleAPIMeanHumidity() {
  CHECK_REGISTERED;
  sendJSONValue(serverMeans[2]);
}

void handleAPIMeanCapacitance() {
  CHECK_REGISTERED;
  sendJSONValue(serverMeans[3]);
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
    webServer.on("/api/luxreadings", handleAPILuxReadings);
    webServer.on("/api/tempreadings", handleAPITempReadings);
    webServer.on("/api/humidityreadings", handleAPIHumidityReadings);
    webServer.on("/api/capacitancereadings", handleAPICapacitanceReadings);
    webServer.on("/api/meanlux", handleAPIMeanLux);
    webServer.on("/api/meantemp", handleAPIMeanTemp);
    webServer.on("/api/meanhumidity", handleAPIMeanHumidity);
    webServer.on("/api/meancapacitance", handleAPIMeanCapacitance);
    webServer.on("/api/pumpstatus", handleAPIPumpStatus);
    webServer.onNotFound(handleNotFound);
    webServer.begin();
}

void serverRegisterSensorMonitor(SensorMonitor* monitor) {
  registeredMonitor = true;
  ptrMonitor = monitor;
} 

void serverRegisterMeansArray(float arr[4]) {
  serverMeans = arr;
}

void handleClients() {
    webServer.handleClient();
}