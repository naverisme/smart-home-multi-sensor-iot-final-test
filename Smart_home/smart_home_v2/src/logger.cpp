/*
 File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/logger.cpp
 Mo ta: Logger he thong - ghi va quan ly log su kien, luu vao bo dem vong (circular buffer),
  tra ve JSON va in ra Serial.
 Cau truc tap tin va cong dung tung thanh phan:
  - Includes:
      * logger.h         : khai bao ham va kieu du lieu lien quan den logger
      * system_state.h   : chua gState (bien toan cuc) va cau truc LogEntry
      * utils.h          : ham tien ich khac (neu can)
      * ArduinoJson.h    : tao va serialize JSON
      * constants.h      : hang so toan cuc (VD: MAX_LOG_ENTRIES)
      * config.h         : cau hinh he thong
  - Bien toan cuc:
      * gState           : chua mang logs[] va logIndex (chi so vong)
      * MAX_LOG_ENTRIES  : kich thuoc bo dem vong
  - Cau truc du lieu log (trong system_state):
      * timestamp (unsigned long) : thoi diem log (millis)
      * level (String)            : muc do log (INFO/WARN/ERROR)
      * message (String)          : noi dung log
  - Ham:
      * initLogger() :
    - muc dich: khoi tao logger (in thong bao tren Serial)
      * addLog(const char* level, const char* message) :
    - muc dich: them mot ban ghi vao bo dem vong, cap nhat logIndex vong,
         va in ban ghi tren Serial
      * addLog(const char* level, const String& message) :
    - muc dich: overload cho String, chuyen ve C string va goi ham tren
      * getLogsJSON() :
    - muc dich: doc tat ca log tu bo dem vong (tu cu nhat den moi nhat),
         tao DynamicJsonDocument, tra ve String JSON dang {"logs":[...]}
      * printLogs() :
    - muc dich: in tat ca log ra Serial theo dinh dang [timestamp] [level] message
  Ghi chu: tat ca comment va mo ta dung tieng Viet khong dau
*/

 // logger.cpp - ghi log he thong
 // Tat ca comment dung tieng Viet khong dau

#include "logger.h"
#include "system_state.h"
#include "utils.h"
#include <ArduinoJson.h>
#include "constants.h"
#include "config.h"

// Khoi tao logger he thong
void initLogger() {
  Serial.println("[Logger] Da khoi tao logger he thong");
}

// Them mot ban ghi vao bo dem vong (circular buffer)
// level: muc do log (VD: INFO, WARN, ERROR)
// message: noi dung log
void addLog(const char* level, const char* message) {
  // Them vao bo dem vong
  gState.logs[gState.logIndex].timestamp = millis();
  gState.logs[gState.logIndex].level = String(level);
  gState.logs[gState.logIndex].message = String(message);
  
  // Tang chi so (vong)
  gState.logIndex = (gState.logIndex + 1) % MAX_LOG_ENTRIES;
  
  // In ra Serial (da chuyen sang tieng Viet khong dau)
  Serial.printf("[NHATKY] [%s] %s\n", level, message);
}

// Overload cho String
void addLog(const char* level, const String& message) {
  addLog(level, message.c_str());
}

// Tra ve cac log dang JSON
String getLogsJSON() {
  // Tai lieu JSON dong bo nho
  DynamicJsonDocument doc(4096);
  JsonArray arr = doc.createNestedArray("logs");
  
  // Doc tu bo dem vong (tu cu nhat den moi nhat)
  for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
    int idx = (gState.logIndex + i) % MAX_LOG_ENTRIES;
    
    if (gState.logs[idx].timestamp == 0) continue; // Bo qua phan tu trong
    
    JsonObject obj = arr.createNestedObject();
    obj["time"] = gState.logs[idx].timestamp;
    obj["level"] = gState.logs[idx].level;
    obj["msg"] = gState.logs[idx].message;
  }
  
  String json;
  serializeJson(doc, json);
  return json;
}

// In tat ca log ra Serial (tu cu nhat den moi nhat)
void printLogs() {
  Serial.println("\n========== NHAT KY HE THONG ==========");
  for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
    int idx = (gState.logIndex + i) % MAX_LOG_ENTRIES;
    
    if (gState.logs[idx].timestamp == 0) continue;
    
    // Dinh dang: [thoi_gian] [muc] noi_dung
    Serial.printf("[%lu] [%s] %s\n", 
      gState.logs[idx].timestamp,
      gState.logs[idx].level.c_str(),
      gState.logs[idx].message.c_str());
  }
  Serial.println("=================================\n");
}
