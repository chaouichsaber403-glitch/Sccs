#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>
#include "sensors.h"

static OneWire oneWire(PIN_DS18B20);
static DallasTemperature ds18(&oneWire);
static DHT dht(PIN_DHT, DHT22);

static unsigned long lastRead = 0;
static unsigned long lastDht  = 0;

// Anti-rebond de la porte
static bool doorRawLast = false;
static bool doorStable  = false;
static unsigned long doorChangeTime = 0;

void sensorsInit() {
  ds18.begin();
  ds18.setWaitForConversion(false);   // lecture non bloquante
  ds18.requestTemperatures();
  dht.begin();
  pinMode(PIN_DOOR, INPUT_PULLUP);
  pinMode(PIN_LDR, INPUT);
  lastRead = millis();
  lastDht  = millis();
}

void sensorsUpdate(SensorData &d) {
  unsigned long now = millis();

  // --- Porte (à chaque passage, avec anti-rebond) ---
  bool raw = (digitalRead(PIN_DOOR) == DOOR_OPEN_LEVEL);
  if (raw != doorRawLast) {
    doorRawLast = raw;
    doorChangeTime = now;
  }
  if (now - doorChangeTime >= DEBOUNCE_MS) doorStable = raw;
  d.doorOpen = doorStable;

  // --- DS18B20 + LDR (toutes les SENSOR_PERIOD_MS) ---
  if (now - lastRead >= SENSOR_PERIOD_MS) {
    lastRead = now;
    float t = ds18.getTempCByIndex(0);          // résultat de la conversion précédente
    d.sensorOk = (t != DEVICE_DISCONNECTED_C && t > -55.0 && t < 125.0);
    if (d.sensorOk) d.tStorage = t;
    ds18.requestTemperatures();                 // lance la prochaine conversion
    d.light = analogRead(PIN_LDR);
  }

  // --- DHT22 (toutes les DHT_PERIOD_MS) ---
  if (now - lastDht >= DHT_PERIOD_MS) {
    lastDht = now;
    float ta = dht.readTemperature();
    float h  = dht.readHumidity();
    if (!isnan(ta)) d.tAmbient = ta;
    if (!isnan(h))  d.humidity = h;
  }
}