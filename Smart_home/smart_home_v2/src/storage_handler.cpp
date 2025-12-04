#include "storage_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "constants.h"
#include <vector>

void initStorage() {
  Serial.println("[Storage] Initializing SPIFFS...");
  
  if (!SPIFFS.begin(true)) {
    Serial.println("[Storage] ERROR: SPIFFS mount failed!");
    addLog(LOG_LEVEL_ERROR, "SPIFFS mount failed");
    return;
  }
  
  Serial.println("[Storage] SPIFFS mounted successfully");
  
  // in ra kich thuoc bo nho
  size_t totalBytes = SPIFFS.totalBytes();
  size_t usedBytes = SPIFFS.usedBytes();
  Serial.printf("[Storage] Total: %d bytes, Used: %d bytes (%.1f%%)\n", 
                totalBytes, usedBytes, (float)usedBytes / totalBytes * 100);
  
  addLog(LOG_LEVEL_INFO, "SPIFFS initialized");
}

bool loadConfig() {
  Serial.println("[Config] Loading configuration...");
  
  if (!SPIFFS.exists("/config.json")) {
    Serial.println("[Config] config.json not found, using defaults");
    addLog(LOG_LEVEL_WARNING, "Config file not found, using defaults");
    return false;
  }
  
  File file = SPIFFS.open("/config.json", "r");
  if (!file) {
    Serial.println("[Config] Failed to open config.json");
    addLog(LOG_LEVEL_ERROR, "Failed to open config.json");
    return false;
  }
  
  // Parse JSON
  DynamicJsonDocument doc(1024);
  DeserializationError error = deserializeJson(doc, file);
  file.close();
  
  if (error) {
    Serial.printf("[Config] JSON parse error: %s\n", error.c_str());
    addLog(LOG_LEVEL_ERROR, String("JSON parse error: ") + error.c_str());
    return false;
  }
  
  // Load WiFi config
  gConfig.wifi_ssid = doc["wifi_ssid"] | DEFAULT_WIFI_SSID;
  gConfig.wifi_pass = doc["wifi_pass"] | DEFAULT_WIFI_PASS;
  
  // Load MQTT config
  gConfig.mqtt_server = doc["mqtt_server"] | DEFAULT_MQTT_SERVER;
  gConfig.mqtt_port = doc["mqtt_port"] | DEFAULT_MQTT_PORT;
  gConfig.mqtt_user = doc["mqtt_user"] | DEFAULT_MQTT_USER;
  gConfig.mqtt_pass = doc["mqtt_pass"] | DEFAULT_MQTT_PASS;
  gConfig.mqtt_client_id = doc["mqtt_client_id"] | DEFAULT_MQTT_CLIENT_ID;
  
  // Load Firebase config
  gConfig.firebase_url = doc["firebase_url"] | DEFAULT_FIREBASE_URL;
  gConfig.firebase_auth = doc["firebase_auth"] | DEFAULT_FIREBASE_AUTH;
  
  // Load Telegram config
  gConfig.telegram_token = doc["telegram_token"] | DEFAULT_TELEGRAM_TOKEN;
  gConfig.telegram_chat = doc["telegram_chat"] | DEFAULT_TELEGRAM_CHAT;
  
  // Load HTTP auth
  gConfig.http_user = doc["http_user"] | DEFAULT_HTTP_USER;
  gConfig.http_pass = doc["http_pass"] | DEFAULT_HTTP_PASS;
  
  // Load thresholds
  gConfig.temp_threshold_on = doc["temp_threshold_on"] | TEMP_THRESHOLD_ON;
  gConfig.temp_threshold_off = doc["temp_threshold_off"] | TEMP_THRESHOLD_OFF;
  gConfig.humidity_threshold = doc["humidity_threshold"] | HUMIDITY_THRESHOLD;
  gConfig.gas_threshold = doc["gas_threshold"] | GAS_THRESHOLD;
  gConfig.light_threshold_off = doc["light_threshold_off"] | LIGHT_THRESHOLD_OFF;
  
  Serial.println("[Config] Configuration loaded successfully");
  addLog(LOG_LEVEL_INFO, "Configuration loaded from SPIFFS");
  
  return true;
}

bool saveConfig() {
  Serial.println("[Config] Saving configuration...");
  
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
  
  // Write to file
  File file = SPIFFS.open("/config.json", "w");
  if (!file) {
    Serial.println("[Config] Failed to create config.json");
    addLog(LOG_LEVEL_ERROR, "Failed to create config.json");
    return false;
  }
  
  serializeJson(doc, file);
  file.close();
  
  Serial.println("[Config] Configuration saved successfully");
  addLog(LOG_LEVEL_INFO, "Configuration saved to SPIFFS");
  
  return true;
}

void printConfig() {
  Serial.println("\n========== CONFIGURATION ==========");
  Serial.printf("WiFi SSID: %s\n", gConfig.wifi_ssid.c_str());
  Serial.printf("MQTT Server: %s:%d\n", gConfig.mqtt_server.c_str(), gConfig.mqtt_port);
  Serial.printf("Firebase URL: %s\n", gConfig.firebase_url.c_str());
  Serial.printf("Telegram Chat: %s\n", gConfig.telegram_chat.c_str());
  Serial.printf("Temp ON: %.1f°C, OFF: %.1f°C\n", 
                gConfig.temp_threshold_on, gConfig.temp_threshold_off);
  Serial.printf("Gas Threshold: %d ppm\n", gConfig.gas_threshold);
  Serial.println("===================================\n");
}

void appendSensorLog(const String& jsonData) {
  File file = SPIFFS.open("/sensor.log", FILE_APPEND);
  if (!file) {
    Serial.println("[Storage] Failed to open sensor.log");
    return;
  }
  
  file.println(jsonData);
  file.close();
}

String readLastLogs(int count) {
  if (!SPIFFS.exists("/sensor.log")) {
    return "[]";
  }
  
  File file = SPIFFS.open("/sensor.log", "r");
  if (!file) {
    return "[]";
  }
  
  // Read all lines
  std::vector<String> lines;
  while (file.available()) {
    String line = file.readStringUntil('\n');
    if (line.length() > 0) {
      lines.push_back(line);
    }
  }
  file.close();
  
  // Get last N lines
  int start = max(0, (int)lines.size() - count);
  
  String result = "[";
  for (int i = start; i < lines.size(); i++) {
    result += lines[i];
    if (i < lines.size() - 1) result += ",";
  }
  result += "]";
  
  return result;
}

void bufferOfflineData(const String& jsonData) {
  File file = SPIFFS.open(BUFFER_FILE_PATH, FILE_APPEND);
  if (!file) {
    Serial.println("[Buffer] Failed to open buffer file");
    addLog(LOG_LEVEL_ERROR, "Failed to open buffer file");
    return;
  }
  
  file.println(jsonData);
  file.close();
  
  Serial.println("[Buffer] Data buffered to SPIFFS");
}

bool hasOfflineBuffer() {
  return SPIFFS.exists(BUFFER_FILE_PATH);
}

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

void clearOfflineBuffer() {
  if (hasOfflineBuffer()) {
    SPIFFS.remove(BUFFER_FILE_PATH);
    Serial.println("[Buffer] Offline buffer cleared");
    addLog(LOG_LEVEL_INFO, "Offline buffer cleared");
  }
}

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
