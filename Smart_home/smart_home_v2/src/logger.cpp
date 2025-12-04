#include "logger.h"
#include "system_state.h"
#include "utils.h"
#include <ArduinoJson.h>
#include "constants.h"
#include "config.h"

void initLogger() {
  Serial.println("[Logger] System logger initialized");
}

void addLog(const char* level, const char* message) {
  // Add to circular buffer
  gState.logs[gState.logIndex].timestamp = millis();
  gState.logs[gState.logIndex].level = String(level);
  gState.logs[gState.logIndex].message = String(message);
  
  // Increment index (circular)
  gState.logIndex = (gState.logIndex + 1) % MAX_LOG_ENTRIES;
  
  // Print to Serial
  Serial.printf("[%s] %s\n", level, message);
}

void addLog(const char* level, const String& message) {
  addLog(level, message.c_str());
}

String getLogsJSON() {
  DynamicJsonDocument doc(4096);
  JsonArray arr = doc.createNestedArray("logs");
  
  // Read from circular buffer (oldest to newest)
  for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
    int idx = (gState.logIndex + i) % MAX_LOG_ENTRIES;
    
    if (gState.logs[idx].timestamp == 0) continue; // Skip empty entries
    
    JsonObject obj = arr.createNestedObject();
    obj["time"] = gState.logs[idx].timestamp;
    obj["level"] = gState.logs[idx].level;
    obj["msg"] = gState.logs[idx].message;
  }
  
  String json;
  serializeJson(doc, json);
  return json;
}

void printLogs() {
  Serial.println("\n========== SYSTEM LOGS ==========");
  for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
    int idx = (gState.logIndex + i) % MAX_LOG_ENTRIES;
    
    if (gState.logs[idx].timestamp == 0) continue;
    
    Serial.printf("[%lu] [%s] %s\n", 
                  gState.logs[idx].timestamp,
                  gState.logs[idx].level.c_str(),
                  gState.logs[idx].message.c_str());
  }
  Serial.println("=================================\n");
}
