#include "firebase_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include "storage_handler.h"
#include "constants.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>

// Cac thu vien va tieu de can thiet cho xu ly Firebase

// Bien theo doi trang thai khoi tao Firebase
bool firebaseInitialized = false;

// Ham khoi tao Firebase su dung REST API
void initFirebase() {
  Serial.println("[Firebase] Khoi tao Firebase REST API...");
  
  // Kiem tra URL Firebase trong cau hinh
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

// Ham ghi du lieu cam bien len Firebase
bool writeToFirebase() {
  // Kiem tra tinh san sang cua Firebase va WiFi
  if (!firebaseInitialized) return false;
  if (!gState.wifiConnected) return false;
  
  HTTPClient http;
  
  // Xay dung URL REST theo cau truc readings/timestamp.json
  String url = gConfig.firebase_url;
  if (!url.endsWith("/")) url += "/";
  url += "readings/";
  url += String(gState.current.timestamp);
  url += ".json";
  
  // Them thong tin xac thuc neu co
  if (gConfig.firebase_auth.length() > 0) {
    url += "?auth=";
    url += gConfig.firebase_auth;
  }
  
  // Tao payload JSON tu trang thai hien tai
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
  
  // Thuc hien yeu cau HTTP PUT len Firebase
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);
  
  int httpCode = http.PUT(payload);
  
  bool success = false;
  
  // Xu ly phan hoi tu Firebase
  if (httpCode == HTTP_CODE_OK || httpCode == 200) {
    gState.totalFirebaseWrites++;
    Serial.printf("[Firebase] ✅ Da ghi du lieu (code: %d)\n", httpCode);
    gState.firebaseReady = true;
    success = true;
  } else {
    Serial.printf("[Firebase] ❌ Ghi that bai: %d - %s\n", httpCode, http.errorToString(httpCode).c_str());
    addLog(LOG_LEVEL_ERROR, String("Ghi Firebase that bai: ") + String(httpCode));
    gState.firebaseReady = false;
    
    // Luu du lieu vao bo dem offline khi that bai
    String jsonStr = formatSensorJSON(gState.current);
    bufferOfflineData(jsonStr);
  }
  
  http.end();
  return success;
}

// Ham dong bo du lieu trong bo dem offline len Firebase
void syncOfflineBuffer() {
  // Kiem tra dieu kien dong bo
  if (!hasOfflineBuffer()) return;
  if (!gState.wifiConnected) return;
  if (!firebaseInitialized) return;
  
  int bufferSize = getBufferSize();
  Serial.printf("[Firebase] Dong bo bo dem offline (%d bytes)...\n", bufferSize);
  
  // Neu bo dem qua lon thi xoa de tranh tran
  if (bufferSize > MAX_BUFFER_SIZE) {
    Serial.println("[Firebase] Canh bao: Bo dem vuot gioi han, xoa");
    clearOfflineBuffer();
    addLog(LOG_LEVEL_WARNING, "Bo dem vuot gioi han, da xoa");
    return;
  }
  
  // Doc du lieu tu bo dem
  String buffer = readOfflineBuffer();
  if (buffer.length() == 0) return;
  
  int startIdx = 0;
  int syncCount = 0;
  int failCount = 0;
  
  // Lap qua tung dong JSON duoc luu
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
        
        // Tao URL cho ban ghi voi timestamp tuong ung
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
        
        // Dem so lan dong bo thanh cong hoac that bai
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
  
  // Xoa bo dem khi dong bo thanh cong toan bo
  if (failCount == 0) {
    clearOfflineBuffer();
    addLog(LOG_LEVEL_INFO, "Bo dem da duoc dong bo thanh cong");
  }
}
