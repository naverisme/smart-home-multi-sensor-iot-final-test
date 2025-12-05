#include "utils.h"
#include "config.h"
#include "constants.h"
#include <ArduinoJson.h>
#include <time.h>

// ========== HAM LAM VIEC VOI THOI GIAN ==========
// Chuc nang: lay thoi gian unix, tra ve chuoi thoi gian hien tai,
// va tao chuoi thong tin uptime (khong dau tieng Viet)
unsigned long getUnixTime() {
  time_t now;
  time(&now);
  return (unsigned long)now;
}

String getTimeString() {
  time_t now = getUnixTime();
  struct tm* timeinfo = localtime(&now);
  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
  return String(buffer);
}

String getUptimeString() {
  // Tra ve dang: "<so> ngay <so> gio <so> phut <so> giay" (khong dau)
  unsigned long uptime = millis() - gState.bootTime;
  unsigned long seconds = uptime / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  unsigned long days = hours / 24;
  
  return String(days) + " ngay " + 
         String(hours % 24) + " gio " + 
         String(minutes % 60) + " phut " + 
         String(seconds % 60) + " giay";
}

// ========== DINH DANG JSON CHO CAM BIEN VA RELAY ==========
// Chuc nang: tao chuoi JSON tu thong tin sensor va trang thai relay
String formatSensorJSON(const SensorReadings& readings) {
  StaticJsonDocument<256> doc;
  
  doc["timestamp"] = readings.timestamp;
  doc["temp"] = round(readings.temperature * 10) / 10.0;  // 1 decimal
  doc["humidity"] = round(readings.humidity * 10) / 10.0;
  doc["gas"] = readings.gasLevel;
  doc["light"] = round(readings.light);
  doc["motion"] = readings.motion;
  // Thay doi noi dung trang thai relay sang tieng Viet khong dau (BAT/TAT)
  doc["relay"] = readings.relayState ? "BAT" : "TAT";
  
  String json;
  serializeJson(doc, json);
  return json;
}

String formatRelayJSON(bool state) {
  StaticJsonDocument<64> doc;
  // Tra ve "relay":"BAT" neu bat, "relay":"TAT" neu tat
  doc["relay"] = state ? "BAT" : "TAT";
  doc["timestamp"] = getUnixTime();
  
  String json;
  serializeJson(doc, json);
  return json;
}

String formatAlertJSON(const char* type, float value) {
  StaticJsonDocument<128> doc;
  doc["type"] = type;
  doc["value"] = value;
  doc["timestamp"] = getUnixTime();
  doc["device"] = DEVICE_ID;
  
  String json;
  serializeJson(doc, json);
  return json;
}

// ========== HAM KIEM TRA GIA TRI CAM BIEN ==========
// Chuc nang: tinh hop le cua nhiet do, do am, khi gas, anh sang
bool isValidTemperature(float temp) {
  return !isnan(temp) && temp >= TEMP_MIN && temp <= TEMP_MAX;
}

bool isValidHumidity(float humidity) {
  return !isnan(humidity) && humidity >= HUMIDITY_MIN && humidity <= HUMIDITY_MAX;
}

bool isValidGasLevel(int gas) {
  return gas >= GAS_MIN && gas <= GAS_MAX;
}

bool isValidLightLevel(float lux) {
  return !isnan(lux) && lux >= LIGHT_MIN && lux <= LIGHT_MAX;
}

// ========== DIEU KHIEN LED ==========
// Chuc nang: nhay led va dat trang thai led tinh trang (OK/LOI)
void blinkLED(int pin, int times, int delayMs) {
  for (int i = 0; i < times; i++) {
    digitalWrite(pin, HIGH);
    delay(delayMs);
    digitalWrite(pin, LOW);
    delay(delayMs);
  }
}

void setStatusLED(bool ok) {
  if (ok) {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);
  } else {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
  }
}

// ========== HAM XU LY CHUOI ==========
// Chuc nang: ma hoa URL va Base64 (su dung cho auth HTTP)
String urlEncode(const String& str) {
  String encoded = "";
  char c;
  for (size_t i = 0; i < str.length(); i++) {
    c = str.charAt(i);
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
      encoded += c;
    } else {
      encoded += '%';
      char hex[3];
      sprintf(hex, "%02X", c);
      encoded += hex;
    }
  }
  return encoded;
}

String base64Encode(const String& str) {
  // Simple Base64 encoding for HTTP Basic Auth
  const char* input = str.c_str();
  int len = str.length();
  
  const char* base64_chars = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  
  String output = "";
  int i = 0;
  unsigned char char_array_3[3];
  unsigned char char_array_4[4];
  
  while (len--) {
    char_array_3[i++] = *(input++);
    if (i == 3) {
      char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
      char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
      char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
      char_array_4[3] = char_array_3[2] & 0x3f;
      
      for (i = 0; i < 4; i++) output += base64_chars[char_array_4[i]];
      i = 0;
    }
  }
  
  if (i) {
    for (int j = i; j < 3; j++) char_array_3[j] = '\0';
    
    char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
    char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
    char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
    
    for (int j = 0; j < i + 1; j++) output += base64_chars[char_array_4[j]];
    while (i++ < 3) output += '=';
  }
  
  return output;
}
