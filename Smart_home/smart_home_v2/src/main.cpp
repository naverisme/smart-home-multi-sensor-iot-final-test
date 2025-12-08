/*
Project: final_test_iot_basic_2025/Smart_home/smart_home_v2
File: src/main.cpp

Cau truc tep (thu muc va tep chinh):
- src/
  - main.cpp                : Chuong trinh chinh, setup va loop
  - config.h                : Cau hinh he thong (SSID, tokens, thresholds)
  - constants.h             : Hang so phan cung va thong so mac dinh
  - system_state.h          : Cau truc va bien toan cuc luu trang thai he thong
  - sensors.h               : Doc va xu ly du lieu cam bien (DHT22, MQ135, PIR,...)
  - relay_control.h         : Dieu khien relay va co che tu dong
  - utils.h                 : Ham tien ich (format JSON, thoi gian, chuoi)
  - logger.h                : Ghi log vao Serial va SPIFFS
  - storage_handler.h       : Quan ly SPIFFS / luu cau hinh va log
  - wifi_manager.h          : Khoi tao, ket noi, va portal cau hinh Wifi
  - mqtt_handler.h          : Ket noi MQTT, publish/subscribe
  - firebase_handler.h      : Gui du lieu len Firebase
  - telegram_handler.h      : Gui thong bao den Telegram
  - http_server.h           : Web server noi bo cho giao dien va API
  - ota_handler.h           : Cap nhat OTA va xu ly firmware update

Cong dung tung thanh phan (tat ca bang tieng viet khong dau):
- main.cpp: Dieu phoi toan bo luong chuong trinh chay, goi cac ham khoi tao va vong lap chinh.
- config.h: Chua dinh nghia cau hinh mac dinh, ten file cau hinh, va ham luu/nap cau hinh.
- constants.h: Chua cac hang so chan GPIO, khoang thoi gian va cac hang so khac.
- system_state.h: Quan ly trang thai he thong (gia tri hien tai cua cam bien, co che canh bao, trang thai wifi).
- sensors.h: Khoi tao va doc cam bien, tinh toan gia tri trung binh, ham debug.
- relay_control.h: Dieu khien relay, luu trang thai relay, timeouts va co che tu dong tat/bat.
- utils.h: Ham ho tro (chuyen doi thoi gian, tao chuoi JSON, format du lieu).
- logger.h: Interface cho logging (muc do log, them log vao SPIFFS, in Serial).
- storage_handler.h: Khoi tao SPIFFS, doc/ghi file cau hinh va log.
- wifi_manager.h: Quan ly ket noi WiFi, che do config portal, reconnect va kiem tra tinh trang.
- mqtt_handler.h: Khoi tao MQTT client, ket noi, dang ky topic va publish du lieu.
- firebase_handler.h: Cau hinh va gui du lieu len Firebase thong qua API.
- telegram_handler.h: Gui thong bao/bao dong den Telegram, quan ly cooldown va bypass.
- http_server.h: Phuc vu giao dien web noi bo, API de doc/ghi cau hinh va thao tac relay.
- ota_handler.h: Khoi tao va xu ly cap nhat OTA (ArduinoOTA hoac update tu server).

Ghi chu: Khong thay doi phan code ben duoi. Phan tren chi la mo ta cau truc va cong dung cac tep.
*/

// Original file content (giu nguyen)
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
#include "ota_handler.h"         // *** PHAI CO DONG NAY ***

// ================= CHUONG TRINH CHINH =================
// Cac thanh phan chinh (chu y: khong dau)
// - system_state: quan ly trang thai toan he thong
// - sensors: doc cam bien (nhiet do, khi gas, ...)
// - relay_control: dieu khien relay/thiet bi
// - wifi_manager: cap va quan ly ket noi WiFi
// - mqtt_handler: ket noi va truyen du lieu MQTT
// - firebase_handler: ghi du lieu len Firebase
// - telegram_handler: gui thong bao qua Telegram
// - http_server: giao dien web noi bo
// - ota_handler: cap nhat phan mem qua OTA

// ========== TIMING VARIABLES ==========
unsigned long lastSensorRead = 0;
unsigned long lastMQTTPublish = 0;
unsigned long lastFirebaseWrite = 0;
unsigned long lastWiFiCheck = 0;
unsigned long lastBufferSync = 0;

// ========== SETUP (Run Once) ==========

void setup() {
  // Serial khoi tao
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n");
  Serial.println("╔════════════════════════════════════════╗");
  Serial.println("║   HE THONG NHA THONG MINH ESP32 v1.0   ║");
  Serial.println("║        DU AN KIEM THU CUOI             ║");
  Serial.println("╚════════════════════════════════════════╝");
  Serial.println();
  
  // Khoi tao trang thai he thong
  // Chuc nang: thiet lap bien toan cuc, trang thai ban dau
  initSystemState();
  
  // Khoi tao logger
  // Chuc nang: luu nhat ky, ghi log ra SPIFFS/Serial
  initLogger();
  addLog(LOG_LEVEL_INFO, "=== SYSTEM BOOT ===");
  addLog(LOG_LEVEL_INFO, String("Firmware: ") + FIRMWARE_VERSION);
  
  // Khoi tao SPIFFS / luu tru
  // Chuc nang: quan ly cau hinh va log tren bo nho noi
  initStorage();
  
  // Tai cau hinh
  // Chuc nang: nap cau hinh tu bo nho, neu khong co thi bat config portal
  if (!loadConfig()) {
    Serial.println("[Setup] Khong tim thay cau hinh, bat che do cau hinh...");
    startConfigPortal();
    
    // Dung o che do cau hinh cho den khi luu -> reboot
    while (isConfigPortalActive()) {
      handleConfigPortalLoop();
      delay(10);
      // Config portal se reboot sau khi luu
    }
  }
  
  printConfig();
  
  // Khoi tao GPIO
  Serial.println("[Setup] Khoi tao GPIO...");
  // Chuc nang: cau hinh cac chan vao/ra
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);


  pinMode(I2C_SDA, INPUT);  // GPIO21 - I2C SDA
  pinMode(I2C_SCL, INPUT);  // GPIO22 - I2C SCL
  pinMode(DHT22_PIN, INPUT);
  pinMode(MQ135_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);


  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RELAY_PIN, LOW); // He thong khoi dong
  
  Serial.println("[Setup] Khoi tao GPIO hoan tat");
  delay(100);
  
  // Khoi tao cam bien
  // Chuc nang: cau hinh va khoi tao thu thap du lieu tu cam bien
  initSensors();
  Serial.println("\n[DEBUG] Dang chay kiem tra MQ135 ADC...");
  delay(2000);
  debugMQ135ADC();
  // Khoi tao relay
  // Chuc nang: khoi tao trang thai relay va cac co che dieu khien
  initRelay();
  
  // Khoi tao WiFi
  // Chuc nang: cau hinh va ket noi WiFi
// Khoi tao WiFi
initWiFi();
if (!connectWiFi()) {
  Serial.println("[Setup] Ket noi WiFi that bai, vao che do cau hinh...");
  addLog(LOG_LEVEL_ERROR, "WiFi failed, entering config portal");
  // Bao trang thai WiFi loi: LED do ON, LED xanh OFF
  digitalWrite(LED_RED, HIGH);
  digitalWrite(LED_GREEN, LOW);
  startConfigPortal();
  
  while (isConfigPortalActive()) {
    handleConfigPortalLoop();
    delay(10);
  }
} else {
  // ← THÊM ĐOẠN NÀY
  gState.wifiConnected = true;  // ★★★ QUAN TRỌNG ★★★
  Serial.println("[Setup] ✅ WiFi ket noi thanh cong");
  Serial.printf("[Setup] IP: %s\n", WiFi.localIP().toString().c_str());
  Serial.printf("[Setup] RSSI: %d dBm\n", WiFi.RSSI());
}

  
  // *** FIX: Them dong bo thoi gian NTP ***
  configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
  Serial.println("[Time] Dong bo NTP...");
  
  int ntpRetry = 0;
  while (time(nullptr) < 100000 && ntpRetry < 10) {
    delay(500);
    Serial.print(".");
    ntpRetry++;
  }
  
  if (time(nullptr) > 100000) {
    Serial.println("\n[Time] ✅ Dong bo NTP thanh cong");
    addLog(LOG_LEVEL_INFO, "NTP time synchronized");
  } else {
    Serial.println("\n[Time] ⚠️ Dong bo NTP that bai");
    addLog(LOG_LEVEL_WARNING, "NTP sync failed");
  }
  
  // Khoi tao MQTT
  // Chuc nang: ket noi den broker, dang ky topic
  initMQTT();
  connectMQTT();
  
  // Khoi tao Firebase
  // Chuc nang: cau hinh ket noi Firebase
  initFirebase();
  
  // Khoi tao Telegram
  // Chuc nang: cau hinh thong bao Telegram
  initTelegram();
  
  // Khoi tao HTTP server
  // Chuc nang: phuc vu giao dien web noi bo
  initHTTPServer();
  
  // Khoi tao OTA
  // Chuc nang: nap lai phan mem tu xa
  initOTA();
  
  // Hoan tat setup
  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║        CAI DAT HOAN TAT ✅              ║");
  Serial.println("╚════════════════════════════════════════╝");
  Serial.printf("Dia chi IP: %s\n", WiFi.localIP().toString().c_str());
  Serial.printf("Giao dien: http://%s\n", WiFi.localIP().toString().c_str());
  Serial.println();
  
  addLog(LOG_LEVEL_INFO, "Setup complete");
  
  // Nhan den xanh 3 lan
  blinkLED(LED_GREEN, 3, 200);
  setStatusLED(true);
  
  // Gui thong bao khoi dong neu co WiFi
// Send boot notification
if (gState.wifiConnected) {
  Serial.println("[Setup] 📤 Attempting to send boot notification...");
  
  delay(2000);  // Đợi WiFi ổn định
  
  String bootMsg = "🚀 <b>ESP32 Smart Home Started</b>\n";
  bootMsg += "IP: " + WiFi.localIP().toString() + "\n";
  bootMsg += "Firmware: " + String(FIRMWARE_VERSION);
  
  // ← THÊM THAM SỐ `true` ĐỂ BYPASS COOLDOWN
  sendTelegramAlert(bootMsg, true);  // ★★★ QUAN TRỌNG ★★★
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
