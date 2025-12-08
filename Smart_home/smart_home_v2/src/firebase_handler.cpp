/*
  File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/firebase_handler.cpp

  Cau truc file:
  - Includes: thu vien va tieu de can thiet
  - Bien toan cuc: firebaseInitialized
  - Ham khoi tao: initFirebase()
  - Ham ghi du lieu len Firebase: writeToFirebase()
  - Ham dong bo bo dem offline: syncOfflineBuffer()

  Giai thich cac thanh phan (khong dau):
  - HTTPClient, ArduinoJson: thu vien de gui yeu cau HTTP va xu ly JSON.
  - gConfig: cau hinh he thong (chua firebase_url, firebase_auth, ...).
  - gState: trang thai he thong (wifiConnected, current readings, relayOn, totalFirebaseWrites, firebaseReady).
  - DEVICE_ID: id thiet bi duoc gui kem du lieu.
  - firebaseInitialized: bieu thi da khoi tao REST API firebase hay chua.
  - initFirebase(): kiem tra cau hinh firebase, dat flag san sang de gui.
  - writeToFirebase(): tao payload JSON tu gState.current, gui PUT len endpoint readings/timestamp.json, xu ly loi va luu vao bo dem offline neu that bai.
  - syncOfflineBuffer(): doc cac dong JSON tu bo dem offline, gui tung dong len Firebase, neu tat ca thanh cong thi xoa bo dem.
  - formatSensorJSON(): (duoc dinh nghia o file khac) format trang thai cam bien thanh chuoi JSON de luu vao bo dem.
  - bufferOfflineData(): (file khac) them mot dong JSON vao bo dem offline.
  - hasOfflineBuffer(), getBufferSize(), readOfflineBuffer(), clearOfflineBuffer(): (file khac) cac ham quan ly bo dem offline.
*/

#include "firebase_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include "storage_handler.h"
#include "constants.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>

// cac thu vien va tieu de can thiet cho xu ly Firebase

// bien theo doi trang thai khoi tao Firebase
bool firebaseInitialized = false;

// ham khoi tao Firebase su dung REST API
void initFirebase() {
  Serial.println("[Firebase] Khoi tao Firebase REST API...");
  
  // kiem tra URL Firebase trong cau hinh
  if (gConfig.firebase_url.length() < 10) {
    Serial.println("[Firebase] URL chua cau hinh, bo qua");
    addLog(LOG_LEVEL_WARNING, "URL Firebase chua cau hinh");
    firebaseInitialized = false;
    gState.firebaseReady = false;
    return;
  }
  
  Serial.printf("[Firebase] URL: %s\n", gConfig.firebase_url.c_str());
  
  firebaseInitialized = true;
  gState.firebaseReady = true;
  
  addLog(LOG_LEVEL_INFO, "Firebase REST API da duoc khoi tao");
}

// ham ghi du lieu cam bien len Firebase
bool writeToFirebase() {
  // kiem tra tinh san sang cua Firebase va WiFi
  if (!firebaseInitialized) return false;
  if (!gState.wifiConnected) return false;
  
  HTTPClient http;
  
  // xay dung URL REST theo cau truc readings/timestamp.json
  String url = gConfig.firebase_url;
  if (!url.endsWith("/")) url += "/";
  url += "readings/";
  url += String(gState.current.timestamp);
  url += ".json";
  
  // them thong tin xac thuc neu co
  if (gConfig.firebase_auth.length() > 0) {
    url += "?auth=";
    url += gConfig.firebase_auth;
  }
  
  // tao payload JSON tu trang thai hien tai
  StaticJsonDocument<256> doc;
  doc["timestamp"] = gState.current.timestamp;
  doc["temperature"] = gState.current.temperature;
  doc["humidity"] = gState.current.humidity;
  doc["gasLevel"] = gState.current.gasLevel;
  doc["light"] = gState.current.light;
  doc["motion"] = gState.current.motion;
  doc["relay"] = gState.relayOn ? "ON" : "OFF";
  doc["device"] = DEVICE_ID;
  
  String payload;
  serializeJson(doc, payload);
  
  // thuc hien yeu cau HTTP PUT len Firebase
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);
  
  int httpCode = http.PUT(payload);
  
  bool success = false;
  
  // xu ly phan hoi tu Firebase
  if (httpCode == HTTP_CODE_OK || httpCode == 200) {
    gState.totalFirebaseWrites++;
    Serial.printf("[Firebase] ✅ Da ghi du lieu (code: %d)\n", httpCode);
    gState.firebaseReady = true;
    success = true;
  } else {
    Serial.printf("[Firebase] ❌ Ghi that bai: %d - %s\n", httpCode, http.errorToString(httpCode).c_str());
    addLog(LOG_LEVEL_ERROR, String("Ghi Firebase that bai: ") + String(httpCode));
    gState.firebaseReady = false;
    
    // luu du lieu vao bo dem offline khi that bai
    String jsonStr = formatSensorJSON(gState.current);
    bufferOfflineData(jsonStr);
  }
  
  http.end();
  return success;
}

// ham dong bo du lieu trong bo dem offline len Firebase
void syncOfflineBuffer() {
  // kiem tra dieu kien dong bo
  if (!hasOfflineBuffer()) return;
  if (!gState.wifiConnected) return;
  if (!firebaseInitialized) return;
  
  int bufferSize = getBufferSize();
  Serial.printf("[Firebase] Dong bo bo dem offline (%d bytes)...\n", bufferSize);
  
  // neu bo dem qua lon thi xoa de tranh tran
  if (bufferSize > MAX_BUFFER_SIZE) {
    Serial.println("[Firebase] Canh bao: Bo dem vuot gioi han, xoa");
    clearOfflineBuffer();
    addLog(LOG_LEVEL_WARNING, "Bo dem vuot gioi han, da xoa");
    return;
  }
  
  // doc du lieu tu bo dem
  String buffer = readOfflineBuffer();
  if (buffer.length() == 0) return;
  
  int startIdx = 0;
  int syncCount = 0;
  int failCount = 0;
  
  // lap qua tung dong JSON duoc luu
  while (startIdx < buffer.length()) {
    int endIdx = buffer.indexOf('\n', startIdx);
    if (endIdx == -1) endIdx = buffer.length();
    
    String line = buffer.substring(startIdx, endIdx);
    line.trim();
    
    if (line.length() > 0) {
      StaticJsonDocument<256> doc;
      DeserializationError error = deserializeJson(doc, line);
      
      if (!error) {
        unsigned long timestamp = doc["timestamp"];
        
        HTTPClient http;
        
        // tao URL cho ban ghi voi timestamp tuong ung
        String url = gConfig.firebase_url;
        if (!url.endsWith("/")) url += "/";
        url += "readings/";
        url += String(timestamp);
        url += ".json";
        
        if (gConfig.firebase_auth.length() > 0) {
          url += "?auth=";
          url += gConfig.firebase_auth;
        }
        
        http.begin(url);
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(3000);
        
        int httpCode = http.PUT(line);
        
        // dem so lan dong bo thanh cong hoac that bai
        if (httpCode == HTTP_CODE_OK || httpCode == 200) {
          syncCount++;
        } else {
          failCount++;
        }
        
        http.end();
        delay(100);
      }
    }
    
    startIdx = endIdx + 1;
  }
  
  Serial.printf("[Firebase] Dong bo xong: %d thanh cong, %d that bai\n", syncCount, failCount);
  
  // xoa bo dem khi dong bo thanh cong toan bo
  if (failCount == 0) {
    clearOfflineBuffer();
    addLog(LOG_LEVEL_INFO, "Bo dem da duoc dong bo thanh cong");
  }
}
