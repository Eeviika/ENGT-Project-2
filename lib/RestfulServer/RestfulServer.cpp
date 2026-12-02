#include "HardwareSerial.h"
#include "WebServer.h"
#include <LittleFS.h>
#include <RestfulServer.h>
#include <WiFi.h>
#include <esp_wifi_types_generic.h>
#include <SerialHelper.h>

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

void sendErrorScreen(String text) {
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
  webServer.send(404, "text/plain", message);
}

void sendErrorScreen(const char* text) {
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
  webServer.send(404, "text/plain", message);
}

void serveStatic(const char* path, const char* contentType) {
  File serveFile = LittleFS.open(path, "r");

  if (!serveFile) {
    String errorText = "Could not find: \"";
    errorText += path;
    errorText += "\" .";
    sendErrorScreen(errorText);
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
  sendErrorScreen("Content not found. That page does not exist.");
}

void initializeServer() {
    startWiFi(WIFI_SSID, WIFI_PASS);

    webServer.on("/", handleRoot);
    webServer.on("/script.js", handleScript);
    webServer.on("/style.css", handleStyle);
    webServer.onNotFound(handleNotFound);
    webServer.begin();
}

void handleClients() {
    webServer.handleClient();
}