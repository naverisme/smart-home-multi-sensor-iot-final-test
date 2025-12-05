#include "telegram_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "constants.h"

// Cac header:
// - telegram_handler.h : dinh nghia ham xu ly Telegram
// - system_state.h     : trang thai he thong (wifi, lastTelegramTime,...)
// - config.h           : cau hinh (telegram_token, telegram_chat,...)
// - logger.h           : ham de luu log
// - HTTPClient.h       : gui yeu cau HTTP
// - ArduinoJson.h      : tao payload JSON
// - constants.h        : cac hang so (TELEGRAM_ALERT_COOLDOWN,...)

void initTelegram() {
  // Khoi tao Telegram handler
  Serial.println("[Telegram] Khoi tao handler Telegram");
  addLog(LOG_LEVEL_INFO, "Telegram initialized");
}

// Gui thong bao qua Telegram
bool sendTelegramAlert(const String& message) {
  if (!gState.wifiConnected) return false;
  
  if (gConfig.telegram_token.length() < 10) {
    Serial.println("[Telegram] Token khong duoc cau hinh");
    return false;
  }
  
  // Kiem tra cooldown
  unsigned long now = millis();
  if (now - gState.lastTelegramTime < TELEGRAM_ALERT_COOLDOWN) {
    Serial.println("[Telegram] Cooldown hoat dong, bo qua canh bao");
    return false;
  }
  
  HTTPClient http;
  
  String url = "https://api.telegram.org/bot" + gConfig.telegram_token + "/sendMessage";
  
  // Tao payload JSON
  StaticJsonDocument<512> doc;
  doc["chat_id"] = gConfig.telegram_chat;
  doc["text"] = message;
  doc["parse_mode"] = "HTML";
  
  String payload;
  serializeJson(doc, payload);
  
  // Gui yeu cau
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);
  
  int httpCode = http.POST(payload);
  
  if (httpCode == 200) {
    Serial.println("[Telegram] ✅ Da gui canh bao");
    addLog(LOG_LEVEL_INFO, "Telegram alert sent");
    
    gState.lastTelegramTime = now;
    http.end();
    return true;
  } else {
    Serial.printf("[Telegram] ❌ That bai, ma loi: %d\n", httpCode);
    addLog(LOG_LEVEL_ERROR, String("Telegram failed: ") + String(httpCode));
    
    http.end();
    return false;
  }
}

// Kiem tra xem co the gui thong bao (khong trong cooldown)
bool checkAlertCooldown() {
  unsigned long now = millis();
  return (now - gState.lastTelegramTime >= TELEGRAM_ALERT_COOLDOWN);
}
