#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include "config.h"
#include "constants.h"
#include "system_state.h"
#include "sensors.h"
#include "relay_control.h"
#include "utils.h"
#include "logger.h"
#include "storage_handler.h"
#include "wifi_manager.h"
#include "mqtt_handler.h"
#include "firebase_handler.h"
#include "telegram_handler.h"
#include "http_server.h"
#include "ota_handler.h"         // *** PHẢI CÓ DÒNG NÀY ***

// ... rest of code ...


// ========== TIMING VARIABLES ==========
unsigned long lastSensorRead = 0;
unsigned long lastMQTTPublish = 0;
unsigned long lastFirebaseWrite = 0;
unsigned long lastWiFiCheck = 0;
unsigned long lastBufferSync = 0;

// ========== SETUP (Run Once) ==========
void setup() {
  // Serial initialization
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n");
  Serial.println("╔════════════════════════════════════════╗");
  Serial.println("║   ESP32 SMART HOME IOT SYSTEM v1.0    ║");
  Serial.println("║        Final Test Project              ║");
  Serial.println("╚════════════════════════════════════════╝");
  Serial.println();
  
  // Initialize system state
  initSystemState();
  
  // Initialize logger
  initLogger();
  addLog(LOG_LEVEL_INFO, "=== SYSTEM BOOT ===");
  addLog(LOG_LEVEL_INFO, String("Firmware: ") + FIRMWARE_VERSION);
  
  // Initialize SPIFFS
  initStorage();
  
  // Load configuration
  if (!loadConfig()) {
    Serial.println("[Setup] No config found, starting config portal...");
    startConfigPortal();
    
    // Wait in config portal mode
    while (isConfigPortalActive()) {
      delay(100);
      // Config portal will reboot after save
    }
  }
  
  printConfig();
  
  // Initialize GPIO
  Serial.println("[Setup] Initializing GPIO...");
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH); // System starting
  
  // Initialize sensors
  initSensors();
  
  // Initialize relay
  initRelay();
  
  // Initialize WiFi
  initWiFi();
  if (!connectWiFi()) {
    Serial.println("[Setup] WiFi connection failed, entering config portal...");
    addLog(LOG_LEVEL_ERROR, "WiFi failed, entering config portal");
    startConfigPortal();
    
    while (isConfigPortalActive()) {
      delay(100);
    }
  }
  
  // *** FIX: Thêm NTP time sync ***
  configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
  Serial.println("[Time] Syncing with NTP...");
  
  int ntpRetry = 0;
  while (time(nullptr) < 100000 && ntpRetry < 10) {
    delay(500);
    Serial.print(".");
    ntpRetry++;
  }
  
  if (time(nullptr) > 100000) {
    Serial.println("\n[Time] ✅ NTP synced");
    addLog(LOG_LEVEL_INFO, "NTP time synchronized");
  } else {
    Serial.println("\n[Time] ⚠️ NTP sync failed");
    addLog(LOG_LEVEL_WARNING, "NTP sync failed");
  }
  
  // Initialize MQTT
  initMQTT();
  connectMQTT();
  
  // Initialize Firebase
  initFirebase();
  
  // Initialize Telegram
  initTelegram();
  
  // Initialize HTTP server
  initHTTPServer();
  
  // Initialize OTA
  initOTA();
  
  // Setup complete
  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║        SETUP COMPLETE ✅               ║");
  Serial.println("╚════════════════════════════════════════╝");
  Serial.printf("IP Address: %s\n", WiFi.localIP().toString().c_str());
  Serial.printf("Dashboard: http://%s\n", WiFi.localIP().toString().c_str());
  Serial.println();
  
  addLog(LOG_LEVEL_INFO, "Setup complete");
  
  // Blink green LED 3 times
  blinkLED(LED_GREEN, 3, 200);
  setStatusLED(true);
  
  // Send boot notification
  if (gState.wifiConnected) {
    String bootMsg = "🚀 <b>ESP32 Smart Home Started</b>\n";
    bootMsg += "IP: " + WiFi.localIP().toString() + "\n";
    bootMsg += "Firmware: " + String(FIRMWARE_VERSION);
    sendTelegramAlert(bootMsg);
  }
}

// ========== MAIN LOOP (Run Forever) ==========
void loop() {
  unsigned long now = millis();
  
  // ========== 1. WiFi Keep-Alive (every 30s) ==========
  if (now - lastWiFiCheck >= WIFI_CHECK_INTERVAL) {
    lastWiFiCheck = now;
    checkWiFiConnection();
  }
  
  // ========== 2. MQTT Loop (always) ==========
  mqttLoop();
  
  // ========== 3. Read Sensors (every 5s) ==========
  if (now - lastSensorRead >= SENSOR_READ_INTERVAL) {
    lastSensorRead = now;
    
    readAllSensors();
    evaluateRelayLogic();
    checkRelayTimeout();
    
    // Log to SPIFFS
    String json = formatSensorJSON(gState.current);
    appendSensorLog(json);
  }
  
  // ========== 4. MQTT Publish (every 5s) ==========
  if (now - lastMQTTPublish >= MQTT_PUBLISH_INTERVAL) {
    lastMQTTPublish = now;
    publishSensorData();
  }
  
  // ========== 5. Firebase Write (every 30s) ==========
  if (now - lastFirebaseWrite >= FIREBASE_WRITE_INTERVAL) {
    lastFirebaseWrite = now;
    writeToFirebase();
  }
  
  // ========== 6. Buffer Sync (every 60s) ==========
  if (now - lastBufferSync >= BUFFER_SYNC_INTERVAL) {
    lastBufferSync = now;
    if (hasOfflineBuffer() && gState.wifiConnected) {
      syncOfflineBuffer();
    }
  }
  
  // ========== 7. Telegram Alerts (on-demand) ==========
  if (gState.gasAlertSent && checkAlertCooldown()) {
    String alertMsg = "⚠️ <b>GAS ALERT!</b>\n";
    alertMsg += "Level: " + String(gState.current.gasLevel) + " ppm\n";
    alertMsg += "Threshold: " + String(gConfig.gas_threshold) + " ppm\n";
    alertMsg += "Time: " + getTimeString();
    
    sendTelegramAlert(alertMsg);
    publishAlert("gas", gState.current.gasLevel);
  }
  
  if (gState.tempAlertSent && checkAlertCooldown()) {
    String alertMsg = "🌡️ <b>HIGH TEMPERATURE!</b>\n";
    alertMsg += "Temp: " + String(gState.current.temperature, 1) + "°C\n";
    alertMsg += "Relay auto-OFF after 30 min\n";
    alertMsg += "Time: " + getTimeString();
    
    sendTelegramAlert(alertMsg);
  }
  
  // ========== 8. HTTP Server Handle ==========
  handleHTTPClient();
  
  // ========== 9. OTA Handle ==========
  handleOTA();
  
  // ========== 10. Watchdog Prevention ==========
  delay(10);
}
