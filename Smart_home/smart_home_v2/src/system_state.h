#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include <Arduino.h>

// ========== CONFIGURATION STRUCT ==========
struct AppConfig {
  // WiFi
  String wifi_ssid;
  String wifi_pass;
  
  // MQTT
  String mqtt_server;
  int mqtt_port;
  String mqtt_user;
  String mqtt_pass;
  String mqtt_client_id;
  
  // Firebase
  String firebase_url;
  String firebase_auth;
  
  // Telegram
  String telegram_token;
  String telegram_chat;
  
  // HTTP Auth
  String http_user;
  String http_pass;
  
  // Thresholds (can be updated remotely)
  float temp_threshold_on;
  float temp_threshold_off;
  float humidity_threshold;
  int gas_threshold;
  float light_threshold_off;
};

// ========== SENSOR READINGS STRUCT ==========
struct SensorReadings {
  unsigned long timestamp;     // Unix timestamp
  float temperature;           // °C
  float humidity;              // %
  int gasLevel;                // ppm
  float light;                 // lux
  bool motion;                 // true/false
  bool relayState;             // true=ON, false=OFF
  
  // Validity flags
  bool tempValid;
  bool humidityValid;
  bool gasValid;
  bool lightValid;
};

// ========== SYSTEM LOG ENTRY ==========
struct LogEntry {
  unsigned long timestamp;
  String level;     // INFO, WARNING, ERROR, DEBUG
  String message;
};

// ========== GLOBAL STATE STRUCT ==========
struct SystemState {
  // Current readings
  SensorReadings current;
  
  // Cached last valid readings (for sensor error recovery)
  float lastValidTemp;
  float lastValidHumidity;
  
  // Relay state tracking
  bool relayOn;
  unsigned long relayOnTime;     // millis() when turned ON
  
  // Telegram alert tracking
  unsigned long lastTelegramTime;
  bool gasAlertSent;
  bool tempAlertSent;
  
  // WiFi/MQTT status
  bool wifiConnected;
  bool mqttConnected;
  bool firebaseReady;
  
  // System uptime
  unsigned long bootTime;
  
  // Circular log buffer
  LogEntry logs[50];  // MAX_LOG_ENTRIES from config.h
  int logIndex;
  
  // Statistics
  unsigned long totalSensorReads;
  unsigned long totalMQTTPublishes;
  unsigned long totalFirebaseWrites;
  unsigned long sensorErrors;
};

// ========== GLOBAL VARIABLES ==========
extern AppConfig gConfig;
extern SystemState gState;

// ========== INITIALIZATION ==========
void initSystemState();

#endif // SYSTEM_STATE_H
