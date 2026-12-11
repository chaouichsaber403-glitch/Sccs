#include <LiquidCrystal_I2C.h>
#include "display.h"

static LiquidCrystal_I2C lcd(0x27, 16, 2);
static unsigned long lastUpdate = 0;

static const char* stateText(State s, AlarmCause c) {
  switch (s) {
    case NORMAL:    return "NORMAL";
    case COOLING:   return "REFROIDISSEMENT";
    case DOOR_OPEN: return "PORTE OUVERTE";
    case ALARM:
      if (c == TEMP_HIGH)    return "ALARME: TEMP";
      if (c == DOOR_TIMEOUT) return "ALARME: PORTE";
      return "ALARME: CAPTEUR";
  }
  return "";
}

void displayInit() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("SCCS demarrage..");
}

void displayUpdate(const SensorData &d, State s, AlarmCause c) {
  unsigned long now = millis();
  if (now - lastUpdate < DISPLAY_PERIOD_MS) return;
  lastUpdate = now;

  char l1[17], l2[17];
  if (d.sensorOk)
    snprintf(l1, sizeof(l1), "T:%5.1fC P:%s", d.tStorage, d.doorOpen ? "OUV" : "FER");
  else
    snprintf(l1, sizeof(l1), "T: --.-C P:%s", d.doorOpen ? "OUV" : "FER");
  snprintf(l2, sizeof(l2), "%s", stateText(s, c));

  // Remplissage à 16 caractères pour effacer l'ancien texte
  char b1[17], b2[17];
  snprintf(b1, sizeof(b1), "%-16s", l1);
  snprintf(b2, sizeof(b2), "%-16s", l2);
  lcd.setCursor(0, 0); lcd.print(b1);
  lcd.setCursor(0, 1); lcd.print(b2);
}