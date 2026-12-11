#include "alarm.h"

static unsigned long lastBeep = 0;
static bool buzzerOn = false;

void alarmInit() {
  pinMode(PIN_RELAY,  OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_G,  OUTPUT);
  pinMode(PIN_LED_Y,  OUTPUT);
  pinMode(PIN_LED_R,  OUTPUT);
  digitalWrite(PIN_RELAY, LOW);
  digitalWrite(PIN_BUZZER, LOW);
}

void alarmApply(bool cooling, State state) {
  // Compresseur simulé
  digitalWrite(PIN_RELAY, cooling ? HIGH : LOW);

  // LED d'état
  digitalWrite(PIN_LED_G, state == NORMAL);
  digitalWrite(PIN_LED_Y, state == COOLING || state == DOOR_OPEN);
  digitalWrite(PIN_LED_R, state == ALARM);

  // Buzzer : bips intermittents (non bloquant) en alarme
  if (state == ALARM) {
    unsigned long now = millis();
    if (now - lastBeep >= BEEP_PERIOD_MS) {
      lastBeep = now;
      buzzerOn = !buzzerOn;
      digitalWrite(PIN_BUZZER, buzzerOn);
    }
  } else {
    buzzerOn = false;
    digitalWrite(PIN_BUZZER, LOW);
  }
}