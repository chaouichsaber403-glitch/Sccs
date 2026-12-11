#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "telemetry.h"

static const char* WIFI_SSID = "Wokwi-GUEST";
static const char* BROKER    = "broker.hivemq.com";
static const char* TOPIC     = "sccs/saber2026/data";   // identique à app.js

static WiFiClient wifiClient;
static PubSubClient mqtt(wifiClient);
static unsigned long lastRetry = 0;
static unsigned long lastPublish = 0;
static bool wifiMsgShown = false;

void telemetry_init() {
  WiFi.begin(WIFI_SSID, "", 6);          // non bloquant
  mqtt.setServer(BROKER, 1883);
}

void telemetry_publish(float temp, float tempAmb, float hum,
                       bool door, bool cooling,
                       const char* state, const char* cause) {

  if (WiFi.status() != WL_CONNECTED) return;     // le contrôle local continue
  if (!wifiMsgShown) { Serial.println("WiFi connecte"); wifiMsgShown = true; }

  if (!mqtt.connected()) {
    if (millis() - lastRetry > 5000) {           // nouvelle tentative toutes les 5 s
      lastRetry = millis();
      Serial.println("Connexion MQTT...");
      if (mqtt.connect("sccs-esp32-saber2026")) Serial.println("MQTT connecte");
    }
    return;
  }
  mqtt.loop();

  if (millis() - lastPublish < 2000) return;     // publication toutes les 2 s
  lastPublish = millis();

  JsonDocument doc;
  doc["temp"]    = temp;
  doc["tempAmb"] = tempAmb;
  doc["hum"]     = hum;
  doc["door"]    = door ? 1 : 0;
  doc["cooling"] = cooling ? 1 : 0;
  doc["state"]   = state;
  doc["cause"]   = cause;

  char buf[256];
  serializeJson(doc, buf);
  mqtt.publish(TOPIC, buf);
  Serial.println(buf);
}