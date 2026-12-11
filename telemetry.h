#pragma once

void telemetry_init();
void telemetry_publish(float temp, float tempAmb, float hum,
                       bool door, bool cooling,
                       const char* state, const char* cause);