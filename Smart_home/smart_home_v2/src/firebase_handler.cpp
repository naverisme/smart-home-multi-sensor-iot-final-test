#include "firebase_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include "storage_handler.h"
#include "constants.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>

// *** NO FIREBASE LIBRARY - USE REST API INSTEAD ***

bool firebaseInitialized = false;

void initFirebase() {
  Serial.println("[Firebase] Initializing Firebase REST API...");
  
  if (gConfig.firebase_url.length() < 10) {
    Serial.println("[Firebase] URL not configured, skipping");
    addLog(LOG_LEVEL_WARNING, "Firebase URL not configured");
    firebaseInitialized = false;
    gState.firebaseReady = false;
    return;
  }
  
  Serial.printf("[Firebase] URL: %s\n", gConfig.firebase_url.c_str());
  
  firebaseInitialized = true;
  gState.firebaseReady = true;
  
  addLog(LOG_LEVEL_INFO, "Firebase REST API initialized");
}

bool writeToFirebase() {
  if (!firebaseInitialized) return false;
  if (!gState.wifiConnected) return false;
  
  HTTPClient http;
  
  // Build URL: https://yourproject.firebaseio.com/readings/timestamp.json
  String url = gConfig.firebase_url;
  if (!url.endsWith("/")) url += "/";
  url += "readings/";
  url += String(gState.current.timestamp);
  url += ".json";
  
  // Add auth token if configured
  if (gConfig.firebase_auth.length() > 0) {
    url += "?auth=";
    url += gConfig.firebase_auth;
  }
  
  // Create JSON payload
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
  
  // Send HTTP PUT request
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);
  
  int httpCode = http.PUT(payload);
  
  bool success = false;
  
  if (httpCode == HTTP_CODE_OK || httpCode == 200) {
    gState.totalFirebaseWrites++;
    Serial.printf("[Firebase] ✅ Data written (code: %d)\n", httpCode);
    gState.firebaseReady = true;
    success = true;
  } else {
    Serial.printf("[Firebase] ❌ Write failed: %d - %s\n", httpCode, http.errorToString(httpCode).c_str());
    addLog(LOG_LEVEL_ERROR, String("Firebase write failed: ") + String(httpCode));
    gState.firebaseReady = false;
    
    // Buffer data for offline sync
    String jsonStr = formatSensorJSON(gState.current);
    bufferOfflineData(jsonStr);
  }
  
  http.end();
  return success;
}

void syncOfflineBuffer() {
  if (!hasOfflineBuffer()) return;
  if (!gState.wifiConnected) return;
  if (!firebaseInitialized) return;
  
  int bufferSize = getBufferSize();
  Serial.printf("[Firebase] Syncing offline buffer (%d bytes)...\n", bufferSize);
  
  if (bufferSize > MAX_BUFFER_SIZE) {
    Serial.println("[Firebase] ⚠️ Buffer exceeds limit, clearing");
    clearOfflineBuffer();
    addLog(LOG_LEVEL_WARNING, "Buffer exceeded, cleared");
    return;
  }
  
  String buffer = readOfflineBuffer();
  if (buffer.length() == 0) return;
  
  int startIdx = 0;
  int syncCount = 0;
  int failCount = 0;
  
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
  
  Serial.printf("[Firebase] Sync complete: %d success, %d failed\n", syncCount, failCount);
  
  if (failCount == 0) {
    clearOfflineBuffer();
    addLog(LOG_LEVEL_INFO, "Buffer synced successfully");
  }
}
