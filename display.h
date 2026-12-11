#pragma once
#include "config.h"

void displayInit();
void displayUpdate(const SensorData &d, State s, AlarmCause c);   // non bloquant