#include "controller.h"

static State state = NORMAL;
static AlarmCause cause = NONE;
static bool cooling = false;
static bool tempAlarm = false;
static unsigned long doorOpenSince = 0;   // 0 = porte fermée

void controllerInit() {
  state = NORMAL;
  cause = NONE;
  cooling = false;
  tempAlarm = false;
  doorOpenSince = 0;
}

void controllerUpdate(const SensorData &d) {
  unsigned long now = millis();

  // Chrono de la porte (non bloquant)
  if (d.doorOpen) {
    if (doorOpenSince == 0) doorOpenSince = now;
  } else {
    doorOpenSince = 0;
  }
  bool doorTimeout = (doorOpenSince != 0) && (now - doorOpenSince >= DOOR_TIMEOUT_MS);

  // Hystérésis refroidissement et alarme température
    // Le compresseur démarre avec l'alarme de température
  if (d.sensorOk) {
    if (d.tStorage > T_ALARM_ON)  { tempAlarm = true; cooling = true; }
    if (d.tStorage < T_ALARM_OFF)   tempAlarm = false;
    if (d.tStorage <= T_COOL_OFF)   cooling = false;
  }

  // Décision (priorité : ALARM > DOOR_OPEN > COOLING > NORMAL)
  if (!d.sensorOk)        { state = ALARM;     cause = SENSOR_FAULT; }
  else if (tempAlarm)     { state = ALARM;     cause = TEMP_HIGH; }
  else if (doorTimeout)   { state = ALARM;     cause = DOOR_TIMEOUT; }
  else if (d.doorOpen)    { state = DOOR_OPEN; cause = NONE; }
  else if (cooling)       { state = COOLING;   cause = NONE; }
  else                    { state = NORMAL;    cause = NONE; }
}

State      controllerState()   { return state; }
AlarmCause controllerCause()   { return cause; }
bool       controllerCooling() { return cooling; }