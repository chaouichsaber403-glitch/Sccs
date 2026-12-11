#pragma once
#include "config.h"

void controllerInit();
void controllerUpdate(const SensorData &d);

State      controllerState();
AlarmCause controllerCause();
bool       controllerCooling();