/*
  File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/system_state.cpp

  Mo ta:
  - Tap tin chua cac bien toan cuc va ham lien quan den trang thai he thong va cau hinh mac dinh.
  - Duy tri cau hinh ket noi (WiFi, MQTT, Firebase, Telegram, HTTP), nguong cam bien, trang thai relay,
    thong ke va log, va trang thai ket noi.

  Cau truc tap tin:
  - Bien toan cuc:
      AppConfig gConfig        // Cau hinh ung dung: wifi, mqtt, firebase, telegram, http, nguong
      SystemState gState       // Trang thai he thong: gia tri cam bien hien tai, last valid, relay, log, thong ke
  - Ham:
      void initSystemState()   // Khoi tao gConfig va gState voi gia tri mac dinh

  Cong dung cua tung thanh phan (tat ca bang tieng Viet khong dau):
  - AppConfig:
      + Luu thong tin cau hinh: wifi_ssid, wifi_pass, mqtt_server, mqtt_port, mqtt_user, mqtt_pass, mqtt_client_id,
        firebase_url, firebase_auth, telegram_token, telegram_chat, http_user, http_pass
      + Luu cac nguong/mac dinh cho cam bien: temp_threshold_on/off, humidity_threshold, gas_threshold, light_threshold_off
  - SystemState:
      + current: luu gia tri cam bien hien tai (timestamp, temperature, humidity, gasLevel, light, motion, relayState)
      + tempValid, humidityValid, gasValid, lightValid: trang thai hop le cua cac cam bien
      + lastValidTemp, lastValidHumidity: gia tri cuoi hop le de su dung neu cam bien khong hop le
      + relayOn, relayOnTime: trang thai relay va thoi diem bat
      + lastTelegramTime, gasAlertSent, tempAlertSent: co che thong bao/ canh bao
      + wifiConnected, mqttConnected, firebaseReady: trang thai ket noi cua cac dich vu
      + bootTime: thoi diem khoi dong
      + logs[]: mang luu log he thong (timestamp, level, message)
      + thong ke: totalSensorReads, totalMQTTPublishes, totalFirebaseWrites, sensorErrors

  Ghi chu:
  - Tat ca nhung thong diep in ra Serial duoc viet bang tieng Viet khong dau.
  - Khong thay doi logic, chi them chu thich va dinh nghia tren dau tap tin.
*/

#include "system_state.h"
#include "config.h"

// Bien toan cuc
AppConfig gConfig;
SystemState gState;

// Ham khoi tao trang thai he thong va cau hinh mac dinh
void initSystemState() {
  // Cau hinh mac dinh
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
  
  // Nguong/threshold mac dinh
  gConfig.temp_threshold_on = TEMP_THRESHOLD_ON;
  gConfig.temp_threshold_off = TEMP_THRESHOLD_OFF;
  gConfig.humidity_threshold = HUMIDITY_THRESHOLD;
  gConfig.gas_threshold = GAS_THRESHOLD;
  gConfig.light_threshold_off = LIGHT_THRESHOLD_OFF;
  
  // Khoi tao trang thai hien tai
  gState.current.timestamp = 0;
  gState.current.temperature = 0;
  gState.current.humidity = 0;
  gState.current.gasLevel = 0;
  gState.current.light = 0;
  gState.current.motion = false;
  gState.current.relayState = false;
  
  // Trang thai hop le cua cac cam bien
  gState.current.tempValid = false;
  gState.current.humidityValid = false;
  gState.current.gasValid = false;
  gState.current.lightValid = false;
  
  // Gia tri cuoi hop le mac dinh
  gState.lastValidTemp = 25.0;
  gState.lastValidHumidity = 50.0;
  
  // Trang thai relay
  gState.relayOn = false;
  gState.relayOnTime = 0;
  
  // Thoi gian gui thong bao va co che canh bao
  gState.lastTelegramTime = 0;
  gState.gasAlertSent = false;
  gState.tempAlertSent = false;
  
  // Trang thai ket noi
  gState.wifiConnected = false;
  gState.mqttConnected = false;
  gState.firebaseReady = false;
  
  // Thoi diem khoi dong
  gState.bootTime = millis();
  
  // Log
  gState.logIndex = 0;
  for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
    gState.logs[i].timestamp = 0;
    gState.logs[i].level = "";
    gState.logs[i].message = "";
  }
  
  // Thong ke va loi
  gState.totalSensorReads = 0;
  gState.totalMQTTPublishes = 0;
  gState.totalFirebaseWrites = 0;
  gState.sensorErrors = 0;
  
  // In thong bao trang thai da khoi tao (tieng Viet khong dau)
  Serial.println("[State] He thong da duoc khoi tao");
}
