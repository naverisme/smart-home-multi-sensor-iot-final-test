#ifndef UTILS_H
#define UTILS_H

#include <Arduino.h>
#include "system_state.h"

// ========== TIME FUNCTIONS ==========
unsigned long getUnixTime();
String getTimeString();
String getUptimeString();

// ========== JSON FORMATTING ==========
String formatSensorJSON(const SensorReadings& readings);
String formatRelayJSON(bool state);
String formatAlertJSON(const char* type, float value);

// ========== VALIDATION ==========
bool isValidTemperature(float temp);
bool isValidHumidity(float humidity);
bool isValidGasLevel(int gas);
bool isValidLightLevel(float lux);

// ========== LED CONTROL ==========
void blinkLED(int pin, int times, int delayMs = 200);
void setStatusLED(bool ok);

// ========== STRING HELPERS ==========
String urlEncode(const String& str);
String base64Encode(const String& str);

#endif // UTILS_H
