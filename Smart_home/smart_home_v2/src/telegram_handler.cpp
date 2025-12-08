/*
  File: telegram_handler.cpp
  Duong dan: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/telegram_handler.cpp

  Cau truc file (cac phan chinh):
  - Includes: cac thu vien va header can thiet cho xu ly Telegram
  - initTelegram(): khoi tao xu ly vien Telegram va dat lai thoi gian cooldown khi khoi dong
  - sendTelegramAlert(): gui thong bao qua Telegram (kiem tra Wifi, token, cooldown, va gui HTTP POST)
  - checkAlertCooldown(): tra ve true neu da het thoi gian cooldown
  - Comment/Serial: cac thong diep debug duoc in ra Serial (tieng viet khong dau)

  Cong dung cua tung thanh phan (tieng viet khong dau):
  - gState: bien toan cuc chua trang thai he thong (wifiConnected, lastTelegramTime, ...)
  - gConfig: cau hinh ung dung (telegram_token, telegram_chat, ...)
  - TELEGRAM_ALERT_COOLDOWN: hang so dinh nghia thoi gian cooldown giua cac thong bao
  - initTelegram(): thuc hien viec khoi tao khi thiet bi khoi dong va dat lai lastTelegramTime de tranh nham lan cooldown
  - sendTelegramAlert(message, bypassCooldown): thu cong gui thong bao den Telegram thong qua API
      - kiem tra wifiConnected va WiFi.status()
      - kiem tra do dai token
      - kiem tra cooldown (co the bo qua neu bypassCooldown = true)
      - tao payload JSON va gui POST den api.telegram.org
      - cap nhat gState.lastTelegramTime neu gui thanh cong
  - checkAlertCooldown(): ham ho tro de biet co the gui thong bao hay chua

  Luu y:
  - Giữ nguyen logic cua code. Chi thay doi comment va cac thong diep in ra Serial sang tieng viet khong dau.
*/

#include "telegram_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "constants.h"

/*
  Cau truc file (cac phan chinh):
  - Includes: cac thu vien va header can thiet cho xu ly Telegram
  - initTelegram(): khoi tao xu ly vien Telegram va dat lai thoi gian cooldown khi khoi dong
  - sendTelegramAlert(): gui thong bao qua Telegram (kiem tra Wifi, token, cooldown, va gui HTTP POST)
  - checkAlertCooldown(): tra ve true neu da het thoi gian cooldown

  Cong dung cua tung thanh phan (tieng viet khong dau):
  - gState: bien toan cuc chua trang thai he thong (wifiConnected, lastTelegramTime, ...)
  - gConfig: cau hinh ung dung (telegram_token, telegram_chat, ...)
  - TELEGRAM_ALERT_COOLDOWN: hang so dinh nghia thoi gian cooldown giua cac thong bao
  - initTelegram(): thuc hien viec khoi tao khi thiet bi khoi dong va dat lai lastTelegramTime de tranh nham lan cooldown
  - sendTelegramAlert(message, bypassCooldown): thu cong gui thong bao den Telegram thong qua API
      - kiem tra wifiConnected va WiFi.status()
      - kiem tra do dai token
      - kiem tra cooldown (co the bo qua neu bypassCooldown = true)
      - tao payload JSON va gui POST den api.telegram.org
      - cap nhat gState.lastTelegramTime neu gui thanh cong
  - checkAlertCooldown(): ham ho tro de biet co the gui thong bao hay chua
*/

// Ham khoi tao xu ly vien Telegram
void initTelegram() {
  Serial.println("[Telegram] Khoi tao xu ly vien Telegram");
  
  // Dat lai thoi gian cooldown khi khoi dong
  gState.lastTelegramTime = 0;
  
  Serial.printf("[Telegram] Token bot: %s (do dai: %d)\n", 
                gConfig.telegram_token.substring(0, 10).c_str(),
                gConfig.telegram_token.length());
  Serial.printf("[Telegram] ID chat: %s\n", gConfig.telegram_chat.c_str());
  
  addLog(LOG_LEVEL_INFO, "Telegram initialized");
}

// Ham gui thong bao qua Telegram
bool sendTelegramAlert(const String& message, bool bypassCooldown) {
  Serial.println("\n========== BAT DAU DEBUG TELEGRAM ==========");
  Serial.println("Tin nhan: " + message);
  Serial.printf("Bo qua cooldown: %d\n", bypassCooldown);
  
  // KIEM TRA 1: Ket noi WiFi
  Serial.printf("gState.wifiConnected = %d\n", gState.wifiConnected);
  Serial.printf("WiFi.status() = %d (3=da ket noi)\n", WiFi.status());
  
  if (!gState.wifiConnected) {
    Serial.println("❌ THAT BAI: gState.wifiConnected = false");
    Serial.println("========== KET THUC DEBUG TELEGRAM ==========\n");
    return false;
  }
  Serial.println("✅ KIEM TRA 1: WiFi OK");
  
  // KIEM TRA 2: Token
  Serial.printf("Do dai token: %d\n", gConfig.telegram_token.length());
  Serial.printf("Token (10 ky tu dau): %s\n", gConfig.telegram_token.substring(0, 10).c_str());
  
  if (gConfig.telegram_token.length() < 10) {
    Serial.println("❌ THAT BAI: Token qua ngan");
    Serial.println("========== KET THUC DEBUG TELEGRAM ==========\n");
    return false;
  }
  Serial.println("✅ KIEM TRA 2: Token OK");
  
  // KIEM TRA 3: Thoi gian cooldown (bo qua neu bypassCooldown = true)
  if (!bypassCooldown) {
    unsigned long now = millis();
    unsigned long lastTime = gState.lastTelegramTime;
    unsigned long elapsed = now - lastTime;
    
    Serial.printf("millis() = %lu\n", now);
    Serial.printf("lastTelegramTime = %lu\n", lastTime);
    Serial.printf("Da troi qua = %lu ms\n", elapsed);
    Serial.printf("Cooldown = %lu ms\n", TELEGRAM_ALERT_COOLDOWN);
    
    if (elapsed < TELEGRAM_ALERT_COOLDOWN) {
      Serial.printf("❌ THAT BAI: Dang trong cooldown (%lu ms con lai)\n", TELEGRAM_ALERT_COOLDOWN - elapsed);
      Serial.println("========== KET THUC DEBUG TELEGRAM ==========\n");
      return false;
    }
    Serial.println("✅ KIEM TRA 3: Cooldown OK");
  } else {
    Serial.println("⚡ KIEM TRA 3: DA BO QUA (tin nhan khoi dong)");
  }
  
  // Phan con lai giu nguyen
  unsigned long now = millis();  // Lay thoi gian hien tai de cap nhat lastTelegramTime
  
  HTTPClient http;
  String url = "https://api.telegram.org/bot" + gConfig.telegram_token + "/sendMessage";
  
  StaticJsonDocument<512> doc;
  doc["chat_id"] = gConfig.telegram_chat;
  doc["text"] = message;
  doc["parse_mode"] = "HTML";
  
  String payload;
  serializeJson(doc, payload);
  
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(10000);
  
  int httpCode = http.POST(payload);
  
  Serial.printf("Ma tra ve HTTP: %d\n", httpCode);
  String response = http.getString();
  Serial.println("Phan hoi: " + response);
  
  if (httpCode == 200) {
    Serial.println("✅ THANH CONG: Da gui tin nhan");
    gState.lastTelegramTime = now;
    http.end();
    Serial.println("========== KET THUC DEBUG TELEGRAM ==========\n");
    return true;
  }
  
  Serial.printf("❌ THAT BAI: HTTP %d\n", httpCode);
  http.end();
  Serial.println("========== KET THUC DEBUG TELEGRAM ==========\n");
  return false;
}

// Ham kiem tra xem co the gui thong bao (khong trong thoi gian cooldown)
bool checkAlertCooldown() {
  unsigned long now = millis();
  return (now - gState.lastTelegramTime >= TELEGRAM_ALERT_COOLDOWN);
}
