#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include <Arduino.h>

/*
  File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/system_state.h
  Mo ta: Khai bao cau truc du lieu cho trang thai he thong Smart Home.
         Chua cau hinh, gia tri cam bien, log va toan bo trang thai he thong.
  Cong dung cua tung phan:
    - AppConfig: luu cac thong so cau hinh (WiFi, MQTT, Firebase, Telegram, HTTP va nguong)
    - SensorReadings: luu cac gia tri cam bien hien tai va cac flag hop le
    - LogEntry: luu mot dong log voi muc va thong diep
    - SystemState: tap hop tat ca trang thai he thong, thong ke va vong log
  Chu y: Tat ca chu thich va cac thong diep in ra Serial nen su dung tieng Viet khong dau.
*/

// ========== CAU HINH CHUNG ==========
// AppConfig chua cac thong so cau hinh cho he thong
struct AppConfig {
  // WiFi
  String wifi_ssid;    // ten Wifi
  String wifi_pass;    // mat khau Wifi
  
  // MQTT
  String mqtt_server;  // dia chi server MQTT
  int mqtt_port;       // cong MQTT
  String mqtt_user;    // user MQTT
  String mqtt_pass;    // pass MQTT
  String mqtt_client_id; // client id MQTT
  
  // Firebase
  String firebase_url;  // URL Firebase
  String firebase_auth; // key/auth Firebase
  
  // Telegram
  String telegram_token; // token bot Telegram
  String telegram_chat;  // id chat Telegram
  
  // HTTP Auth
  String http_user; // user cho HTTP auth
  String http_pass; // pass cho HTTP auth
  
  // Nguong (co the duoc cap nhat tu xa)
  float temp_threshold_on;   // nguong nhiet do bat relay
  float temp_threshold_off;  // nguong nhiet do tat relay
  float humidity_threshold;  // nguong do am
  int gas_threshold;         // nguong gas (ppm)
  float light_threshold_off; // nguong sang de tat den
};

// ========== DOC CAM BIEN ==========
// SensorReadings luu cac gia tri cam bien hien tai
struct SensorReadings {
  unsigned long timestamp;     // thoi diem (Unix timestamp)
  float temperature;           // nhiet do (C)
  float humidity;              // do am (%)
  int gasLevel;                // muc gas (ppm)
  float light;                 // do sang (lux)
  bool motion;                 // phat hien chuyen dong
  bool relayState;             // trang thai relay: true=ON, false=OFF
  
  // Cac co flag de biet du lieu hop le hay khong
  bool tempValid;
  bool humidityValid;
  bool gasValid;
  bool lightValid;
};

// ========== NHAT KY HE THONG ==========
// LogEntry luu cac dong log; truoc khi in ra Serial hoac gui, hay dung cac chuoi tieng viet khong dau
struct LogEntry {
  unsigned long timestamp; // thoi diem log
  String level;     // MUC: THONG_TIN, CANH_BAO, LOI, GHI_LOG
  String message;   // noi dung thong diep (nen la tieng viet khong dau neu in ra Serial)
};

// ========== TRANG THAI TOAN BO HE THONG ==========
// SystemState gom tat ca trang thai va thong ke cua he thong
struct SystemState {
  // Doc hien tai
  SensorReadings current;
  
  // Luu tru gia tri hop le cuoi cung de khoi phuc khi cam bien loi
  float lastValidTemp;
  float lastValidHumidity;
  
  // Theo doi relay
  bool relayOn;
  unsigned long relayOnTime;     // value tu millis() khi bat
  
  // Theo doi thong bao Telegram
  unsigned long lastTelegramTime = 0;
  bool gasAlertSent;
  bool tempAlertSent;
  
  // Trang thai ket noi
  bool wifiConnected = false;
  bool mqttConnected;
  bool firebaseReady;
  
  // Thoi gian khoi dong
  unsigned long bootTime;
  
  // Vong bo nho cho log
  LogEntry logs[50];  // so luong log toi da
  int logIndex;
  
  // Thong ke
  unsigned long totalSensorReads;
  unsigned long totalMQTTPublishes;
  unsigned long totalFirebaseWrites;
  unsigned long sensorErrors;
};

// ========== BIEN TOAN CUC ==========
// Khai bao bien toan cuc de su dung o cac file .cpp
extern AppConfig gConfig;
extern SystemState gState;

// ========== KHOI TAO ==========
// Ham khoi tao trang thai he thong (thuc hien o file .cpp)
void initSystemState();

#endif 