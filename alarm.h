#pragma once
#include "config.h"

void alarmInit();
// Applique relais, LED et buzzer selon l'état du système
void alarmApply(bool cooling, State state);