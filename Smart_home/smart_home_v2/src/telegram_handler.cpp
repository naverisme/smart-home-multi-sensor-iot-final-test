#include "telegram_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "constants.h"

void initTelegram() {
  Serial.println("[Telegram] Telegram handler initialized");
  addLog(LOG_LEVEL_INFO, "Telegram initialized");
}

bool sendTelegramAlert(const String& message) {
  if (!gState.wifiConnected) return false;
  
  if (gConfig.telegram_token.length() < 10) {
    Serial.println("[Telegram] Token not configured");
    return false;
  }
  
  // Check cooldown
  unsigned long now = millis();
  if (now - gState.lastTelegramTime < TELEGRAM_ALERT_COOLDOWN) {
    Serial.println("[Telegram] Cooldown active, skipping alert");
    return false;
  }
  
  HTTPClient http;
  
  String url = "https://api.telegram.org/bot" + gConfig.telegram_token + "/sendMessage";
  
  // Create JSON payload
  StaticJsonDocument<512> doc;
  doc["chat_id"] = gConfig.telegram_chat;
  doc["text"] = message;
  doc["parse_mode"] = "HTML";
  
  String payload;
  serializeJson(doc, payload);
  
  // Send request
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);
  
  int httpCode = http.POST(payload);
  
  if (httpCode == 200) {
    Serial.println("[Telegram] ✅ Alert sent");
    addLog(LOG_LEVEL_INFO, "Telegram alert sent");
    
    gState.lastTelegramTime = now;
    http.end();
    return true;
  } else {
    Serial.printf("[Telegram] ❌ Failed, code: %d\n", httpCode);
    addLog(LOG_LEVEL_ERROR, String("Telegram failed: ") + String(httpCode));
    
    http.end();
    return false;
  }
}

bool checkAlertCooldown() {
  unsigned long now = millis();
  return (now - gState.lastTelegramTime >= TELEGRAM_ALERT_COOLDOWN);
}
