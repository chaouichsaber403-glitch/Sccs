#include <Arduino.h>
#include "telemetry.h"
#include "config.h"
#include "sensors.h"
#include "controller.h"
#include "alarm.h"
#include "display.h"
static SensorData data = {25.0, 25.0, 50.0, false, 0, true};
static State lastState = NORMAL;
static AlarmCause lastCause = NONE;
static unsigned long lastLog = 0;

// ---- Conversion de l'état en texte pour le dashboard ----
// VERIFIE l'ordre dans controller.h (voir étape 2)
static const char* stateToText(int s) {
  switch (s) {
    case 0: return "NORMAL";
    case 1: return "COOLING";
    case 2: return "DOOR_OPEN";
    case 3: return "ALARM";
  }
  return "NORMAL";
}

// ---- Conversion de la cause en texte ----
// VERIFIE l'ordre dans controller.h (voir étape 2)
static const char* causeToText(int c) {
  switch (c) {
    case 0: return "";
    case 1: return "Temperature critique";
    case 2: return "Porte ouverte > 30 s";
  }
  return "";
}

void setup() {
  Serial.begin(115200);
  sensorsInit();
  alarmInit();
  displayInit();
  controllerInit();
  telemetry_init();
  Serial.println("SCCS pret");
}

void loop() {
  sensorsUpdate(data);
  controllerUpdate(data);
  alarmApply(controllerCooling(), controllerState());
  displayUpdate(data, controllerState(), controllerCause());

  // Envoi vers le dashboard (la fonction limite elle-même à 1 envoi / 2 s)
  telemetry_publish(
    data.tStorage,
    data.tAmbient,
    data.humidity,
    data.doorOpen,
    controllerCooling(),
    stateToText((int)controllerState()),
    causeToText((int)controllerCause())
  );

  // Journal série : sur changement d'état, et toutes les 2 s
  unsigned long now = millis();
  if (controllerState() != lastState || controllerCause() != lastCause || now - lastLog >= 2000) {
    lastState = controllerState();
    lastCause = controllerCause();
    lastLog = now;
    Serial.printf("temp=%.1fC tempAmb=%.1fC hum=%.0f%% door=%s light=%d state=%d cause=%d relais=%d\n",
                  data.tStorage, data.tAmbient, data.humidity,
                  data.doorOpen ? "OUV" : "FER", data.light,
                  (int)lastState, (int)lastCause, (int)controllerCooling());
  }
  sensorsUpdate(data);
  controllerUpdate(data);
  alarmApply(controllerCooling(), controllerState());
  displayUpdate(data, controllerState(), controllerCause());
  // ... le reste ne change pas
}