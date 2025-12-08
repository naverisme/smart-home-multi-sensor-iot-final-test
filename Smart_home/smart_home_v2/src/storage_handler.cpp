/*
  File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/storage_handler.cpp

  Mo ta: Xu ly luu tru tren SPIFFS cho he thong Smart Home.
         Chuc nang chinh: khoi tao SPIFFS, tai/luu cau hinh (config.json),
         ghi/doc log cam bien (sensor.log), va luu/quan ly buffer du lieu offline.

  Cau truc file:
    - Include: cac thu vien va header can thiet (SPIFFS, ArduinoJson, config, logger, ...)
    - Ham initStorage(): Khoi tao va mount SPIFFS, in thong tin bo nho
    - Ham loadConfig(): Doc file config.json tu SPIFFS va gan vao cau hinh toan cuc (gConfig)
    - Ham saveConfig(): Xuat cau hinh hien tai ra config.json tren SPIFFS
    - Ham printConfig(): In cau hinh len Serial de kiem tra
    - Ham appendSensorLog(): Them mot dong log cam bien vao sensor.log
    - Ham readLastLogs(): Doc cac dong log cuoi cung tu sensor.log (tra ve JSON array)
    - Ham bufferOfflineData(): Luu tam du lieu offline vao file buffer
    - Ham hasOfflineBuffer(): Kiem tra xem file buffer co ton tai hay khong
    - Ham readOfflineBuffer(): Doc noi dung cua file buffer
    - Ham clearOfflineBuffer(): Xoa file buffer offline neu ton tai
    - Ham getBufferSize(): Tra ve kich thuoc file buffer (byte)

  Ghi chu: Tat ca comment va thong diep in ra tren Serial duoc viet bang tieng Viet khong dau.
*/

#include "storage_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "constants.h"
#include <vector>

// File: storage_handler.cpp
// Chuc nang: xu ly luu tru tren SPIFFS, tai/luu cau hinh, ghi/doc log cau hinh va du lieu cam bien
// Ghi chu: tat ca comment va thong diep Serial da duoc chuyen sang tieng Viet khong dau

// Khoi tao SPIFFS
void initStorage() {
  Serial.println("[Storage] Khoi tao SPIFFS...");
  
  if (!SPIFFS.begin(true)) {
    Serial.println("[Storage] LOI: Mount SPIFFS that bai!");
    addLog(LOG_LEVEL_ERROR, "SPIFFS mount failed");
    return;
  }
  
  Serial.println("[Storage] SPIFFS da mount thanh cong");
  
  // in ra kich thuoc bo nho
  size_t totalBytes = SPIFFS.totalBytes();
  size_t usedBytes = SPIFFS.usedBytes();
  Serial.printf("[Storage] Tong: %d bytes, Da su dung: %d bytes (%.1f%%)\n", 
                totalBytes, usedBytes, (float)usedBytes / totalBytes * 100);
  
  addLog(LOG_LEVEL_INFO, "SPIFFS initialized");
}

// Tai cau hinh tu file config.json tren SPIFFS
bool loadConfig() {
  Serial.println("[Config] Dang tai cau hinh...");
  
  if (!SPIFFS.exists("/config.json")) {
    Serial.println("[Config] config.json khong tim thay, dung mac dinh");
    addLog(LOG_LEVEL_WARNING, "Config file not found, using defaults");
    return false;
  }
  
  File file = SPIFFS.open("/config.json", "r");
  if (!file) {
    Serial.println("[Config] Mo config.json that bai");
    addLog(LOG_LEVEL_ERROR, "Failed to open config.json");
    return false;
  }
  
  // Phan tich JSON
  DynamicJsonDocument doc(1024);
  DeserializationError error = deserializeJson(doc, file);
  file.close();
  
  if (error) {
    Serial.printf("[Config] Loi phien dich JSON: %s\n", error.c_str());
    addLog(LOG_LEVEL_ERROR, String("JSON parse error: ") + error.c_str());
    return false;
  }
  
  // Tai cau hinh WiFi
  gConfig.wifi_ssid = doc["wifi_ssid"] | DEFAULT_WIFI_SSID;
  gConfig.wifi_pass = doc["wifi_pass"] | DEFAULT_WIFI_PASS;
  
  // Tai cau hinh MQTT
  gConfig.mqtt_server = doc["mqtt_server"] | DEFAULT_MQTT_SERVER;
  gConfig.mqtt_port = doc["mqtt_port"] | DEFAULT_MQTT_PORT;
  gConfig.mqtt_user = doc["mqtt_user"] | DEFAULT_MQTT_USER;
  gConfig.mqtt_pass = doc["mqtt_pass"] | DEFAULT_MQTT_PASS;
  gConfig.mqtt_client_id = doc["mqtt_client_id"] | DEFAULT_MQTT_CLIENT_ID;
  
  // Tai cau hinh Firebase
  gConfig.firebase_url = doc["firebase_url"] | DEFAULT_FIREBASE_URL;
  gConfig.firebase_auth = doc["firebase_auth"] | DEFAULT_FIREBASE_AUTH;
  
  // Tai cau hinh Telegram
  gConfig.telegram_token = doc["telegram_token"] | DEFAULT_TELEGRAM_TOKEN;
  gConfig.telegram_chat = doc["telegram_chat"] | DEFAULT_TELEGRAM_CHAT;
  
  // Tai cau hinh HTTP auth
  gConfig.http_user = doc["http_user"] | DEFAULT_HTTP_USER;
  gConfig.http_pass = doc["http_pass"] | DEFAULT_HTTP_PASS;
  
  // Tai cac nguong
  gConfig.temp_threshold_on = doc["temp_threshold_on"] | TEMP_THRESHOLD_ON;
  gConfig.temp_threshold_off = doc["temp_threshold_off"] | TEMP_THRESHOLD_OFF;
  gConfig.humidity_threshold = doc["humidity_threshold"] | HUMIDITY_THRESHOLD;
  gConfig.gas_threshold = doc["gas_threshold"] | GAS_THRESHOLD;
  gConfig.light_threshold_off = doc["light_threshold_off"] | LIGHT_THRESHOLD_OFF;
  
  Serial.println("[Config] Tai cau hinh thanh cong");
  addLog(LOG_LEVEL_INFO, "Configuration loaded from SPIFFS");
  
  return true;
}

// Luu cau hinh ra SPIFFS
bool saveConfig() {
  Serial.println("[Config] Dang luu cau hinh...");
  
  DynamicJsonDocument doc(1024);
  
  // WiFi
  doc["wifi_ssid"] = gConfig.wifi_ssid;
  doc["wifi_pass"] = gConfig.wifi_pass;
  
  // MQTT
  doc["mqtt_server"] = gConfig.mqtt_server;
  doc["mqtt_port"] = gConfig.mqtt_port;
  doc["mqtt_user"] = gConfig.mqtt_user;
  doc["mqtt_pass"] = gConfig.mqtt_pass;
  doc["mqtt_client_id"] = gConfig.mqtt_client_id;
  
  // Firebase
  doc["firebase_url"] = gConfig.firebase_url;
  doc["firebase_auth"] = gConfig.firebase_auth;
  
  // Telegram
  doc["telegram_token"] = gConfig.telegram_token;
  doc["telegram_chat"] = gConfig.telegram_chat;
  
  // HTTP Auth
  doc["http_user"] = gConfig.http_user;
  doc["http_pass"] = gConfig.http_pass;
  
  // Thresholds
  doc["temp_threshold_on"] = gConfig.temp_threshold_on;
  doc["temp_threshold_off"] = gConfig.temp_threshold_off;
  doc["humidity_threshold"] = gConfig.humidity_threshold;
  doc["gas_threshold"] = gConfig.gas_threshold;
  doc["light_threshold_off"] = gConfig.light_threshold_off;
  
  // Ghi vao file
  File file = SPIFFS.open("/config.json", "w");
  if (!file) {
    Serial.println("[Config] Tao config.json that bai");
    addLog(LOG_LEVEL_ERROR, "Failed to create config.json");
    return false;
  }
  
  serializeJson(doc, file);
  file.close();
  
  Serial.println("[Config] Luu cau hinh thanh cong");
  addLog(LOG_LEVEL_INFO, "Configuration saved to SPIFFS");
  
  return true;
}

// In cau hinh len Serial de kiem tra
void printConfig() {
  Serial.println("\n========== CAU HINH ==========");
  Serial.printf("WiFi SSID: %s\n", gConfig.wifi_ssid.c_str());
  Serial.printf("May chu MQTT: %s:%d\n", gConfig.mqtt_server.c_str(), gConfig.mqtt_port);
  Serial.printf("Firebase URL: %s\n", gConfig.firebase_url.c_str());
  Serial.printf("Telegram Chat: %s\n", gConfig.telegram_chat.c_str());
  Serial.printf("Nhiet do ON: %.1fC, OFF: %.1fC\n", 
                gConfig.temp_threshold_on, gConfig.temp_threshold_off);
  Serial.printf("Nguong gas: %d ppm\n", gConfig.gas_threshold);
  Serial.println("===================================\n");
}

// Them mot dong log cam bien vao sensor.log
void appendSensorLog(const String& jsonData) {
  File file = SPIFFS.open("/sensor.log", FILE_APPEND);
  if (!file) {
    Serial.println("[Storage] Mo sensor.log that bai");
    return;
  }
  
  file.println(jsonData);
  file.close();
}

// Doc cac dong log cuoi cung tu sensor.log
String readLastLogs(int count) {
  if (!SPIFFS.exists("/sensor.log")) {
    return "[]";
  }
  
  File file = SPIFFS.open("/sensor.log", "r");
  if (!file) {
    return "[]";
  }
  
  // Doc tung dong
  std::vector<String> lines;
  while (file.available()) {
    String line = file.readStringUntil('\n');
    if (line.length() > 0) {
      lines.push_back(line);
    }
  }
  file.close();
  
  // Lay count dong cuoi
  int start = max(0, (int)lines.size() - count);
  
  String result = "[";
  for (int i = start; i < lines.size(); i++) {
    result += lines[i];
    if (i < lines.size() - 1) result += ",";
  }
  result += "]";
  
  return result;
}

// Luu tam du lieu offline vao file buffer
void bufferOfflineData(const String& jsonData) {
  File file = SPIFFS.open(BUFFER_FILE_PATH, FILE_APPEND);
  if (!file) {
    Serial.println("[Buffer] Mo file buffer that bai");
    addLog(LOG_LEVEL_ERROR, "Failed to open buffer file");
    return;
  }
  
  file.println(jsonData);
  file.close();
  
  Serial.println("[Buffer] Du lieu luu tam tren SPIFFS");
}

// Kiem tra co buffer offline hay khong
bool hasOfflineBuffer() {
  return SPIFFS.exists(BUFFER_FILE_PATH);
}

// Doc noi dung buffer offline
String readOfflineBuffer() {
  if (!hasOfflineBuffer()) {
    return "";
  }
  
  File file = SPIFFS.open(BUFFER_FILE_PATH, "r");
  if (!file) {
    return "";
  }
  
  String content = file.readString();
  file.close();
  
  return content;
}

// Xoa buffer offline
void clearOfflineBuffer() {
  if (hasOfflineBuffer()) {
    SPIFFS.remove(BUFFER_FILE_PATH);
    Serial.println("[Buffer] Da xoa buffer offline");
    addLog(LOG_LEVEL_INFO, "Offline buffer cleared");
  }
}

// Tra ve kich thuoc file buffer (byte)
int getBufferSize() {
  if (!hasOfflineBuffer()) {
    return 0;
  }
  
  File file = SPIFFS.open(BUFFER_FILE_PATH, "r");
  if (!file) {
    return 0;
  }
  
  int size = file.size();
  file.close();
  
  return size;
}
