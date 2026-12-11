#pragma once
#include <Arduino.h>

// ---------- Broches ----------
#define PIN_DS18B20 4    // Température de stockage
#define PIN_DHT     15   // Température/humidité ambiantes
#define PIN_DOOR    27   // Porte (reed switch simulé), INPUT_PULLUP
#define PIN_LDR     34   // Luminosité (entrée analogique)
#define PIN_RELAY   26   // Compresseur simulé
#define PIN_BUZZER  25
#define PIN_LED_G   32   // Normal
#define PIN_LED_Y   33   // Refroidissement / porte ouverte
#define PIN_LED_R   13   // Alarme
// LCD I2C : SDA = 21, SCL = 22 (broches par défaut de l'ESP32)

// ---------- Porte ----------
// Contact fermé (LOW) = porte fermée, contact ouvert (HIGH) = porte ouverte
#define DOOR_OPEN_LEVEL HIGH

// ---------- Seuils (paramètres du scénario) ----------
#define T_COOL_ON    6.0f
#define T_COOL_OFF   4.0f
#define T_ALARM_ON   8.0f
#define T_ALARM_OFF  7.0f
const unsigned long DOOR_TIMEOUT_MS = 30000UL;

// ---------- Périodes (ms) ----------
const unsigned long SENSOR_PERIOD_MS  = 1000;
const unsigned long DHT_PERIOD_MS     = 2000;
const unsigned long DISPLAY_PERIOD_MS = 500;
const unsigned long DEBOUNCE_MS       = 50;
const unsigned long BEEP_PERIOD_MS    = 300;

// ---------- Types partagés ----------
enum State { NORMAL, COOLING, DOOR_OPEN, ALARM };
enum AlarmCause { NONE, SENSOR_FAULT, TEMP_HIGH, DOOR_TIMEOUT };

struct SensorData {
  float tStorage;   // DS18B20 (°C)
  float tAmbient;   // DHT22 (°C)
  float humidity;   // DHT22 (%)
  bool  doorOpen;
  int   light;      // LDR (0..4095)
  bool  sensorOk;   // false si le DS18B20 est absent/incohérent
};