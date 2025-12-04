#include "system_state.h"
#include "config.h"

// Global instances
AppConfig gConfig;
SystemState gState;

void initSystemState() {
  // Initialize config with defaults
  gConfig.wifi_ssid = DEFAULT_WIFI_SSID;
  gConfig.wifi_pass = DEFAULT_WIFI_PASS;
  gConfig.mqtt_server = DEFAULT_MQTT_SERVER;
  gConfig.mqtt_port = DEFAULT_MQTT_PORT;
  gConfig.mqtt_user = DEFAULT_MQTT_USER;
  gConfig.mqtt_pass = DEFAULT_MQTT_PASS;
  gConfig.mqtt_client_id = DEFAULT_MQTT_CLIENT_ID;
  gConfig.firebase_url = DEFAULT_FIREBASE_URL;
  gConfig.firebase_auth = DEFAULT_FIREBASE_AUTH;
  gConfig.telegram_token = DEFAULT_TELEGRAM_TOKEN;
  gConfig.telegram_chat = DEFAULT_TELEGRAM_CHAT;
  gConfig.http_user = DEFAULT_HTTP_USER;
  gConfig.http_pass = DEFAULT_HTTP_PASS;
  
  // Thresholds
  gConfig.temp_threshold_on = TEMP_THRESHOLD_ON;
  gConfig.temp_threshold_off = TEMP_THRESHOLD_OFF;
  gConfig.humidity_threshold = HUMIDITY_THRESHOLD;
  gConfig.gas_threshold = GAS_THRESHOLD;
  gConfig.light_threshold_off = LIGHT_THRESHOLD_OFF;
  
  // Initialize state
  gState.current.timestamp = 0;
  gState.current.temperature = 0;
  gState.current.humidity = 0;
  gState.current.gasLevel = 0;
  gState.current.light = 0;
  gState.current.motion = false;
  gState.current.relayState = false;
  
  gState.current.tempValid = false;
  gState.current.humidityValid = false;
  gState.current.gasValid = false;
  gState.current.lightValid = false;
  
  gState.lastValidTemp = 25.0;
  gState.lastValidHumidity = 50.0;
  
  gState.relayOn = false;
  gState.relayOnTime = 0;
  
  gState.lastTelegramTime = 0;
  gState.gasAlertSent = false;
  gState.tempAlertSent = false;
  
  gState.wifiConnected = false;
  gState.mqttConnected = false;
  gState.firebaseReady = false;
  
  gState.bootTime = millis();
  
  gState.logIndex = 0;
  for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
    gState.logs[i].timestamp = 0;
    gState.logs[i].level = "";
    gState.logs[i].message = "";
  }
  
  gState.totalSensorReads = 0;
  gState.totalMQTTPublishes = 0;
  gState.totalFirebaseWrites = 0;
  gState.sensorErrors = 0;
  
  Serial.println("[State] System state initialized");
}
