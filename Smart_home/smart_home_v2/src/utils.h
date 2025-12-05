#ifndef UTILS_H
#define UTILS_H

#include <Arduino.h>
#include "system_state.h"

// ========== HAM THOI GIAN ==========
// Lay thoi gian Unix (giay tu epoch)
// Tra ve chuoi thoi gian dang "YYYY-MM-DD HH:MM:SS" (khong dau)
// Tra ve thoi gian hoat dong (uptime) dang "Xh Ym Zs" (khong dau)
unsigned long getUnixTime();
String getTimeString();
String getUptimeString();

// ========== DINH DANG JSON ==========
// Tao chuoi JSON cho doc lieu cam bien. Khoa va gia tri duoc tra ve khong dau.
// Chu thong bao va khoa JSON trong cac ham nay nen la tieng Viet khong dau.
String formatSensorJSON(const SensorReadings& readings);
String formatRelayJSON(bool state);
String formatAlertJSON(const char* type, float value);

// ========== KIEM TRA HOP LE ==========
// Kiem tra neu gia tri hop le theo gioi han mong muon
bool isValidTemperature(float temp);
bool isValidHumidity(float humidity);
bool isValidGasLevel(int gas);
bool isValidLightLevel(float lux);

// ========== DIEU KHIEN LED ==========
// Blink LED tren chan 'pin' voi 'times' lan, do tre mac dinh la 200 ms
void blinkLED(int pin, int times, int delayMs = 200);
// Dat den trang thai: true = ok, false = loi
// Neu in thong tin tren Serial, su dung tieng Viet khong dau
void setStatusLED(bool ok);

// ========== HAM HO TRO CHUOI ==========
// Ham ma hoa URL va Base64. Ket qua tra ve la chuoi ASCIIs (khong dau)
String urlEncode(const String& str);
String base64Encode(const String& str);

#endif // UTILS_H
