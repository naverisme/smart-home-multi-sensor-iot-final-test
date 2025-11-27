#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "config.h"
#include "telegram.h"

// limit toc do gui tin nhan Telegram
static unsigned long last_telegram_time = 0;

// Ham gui tin nhan canh bao qua Telegram
void send_telegram_alert(String message){
    if(WiFi.status() != WL_CONNECTED){
        Serial.println("[TELEGRAM] Khong the gui tin nhan, WiFi chua ket noi.");
        return;
    }

    unsigned long now = millis();
    if(now - last_telegram_time < TELEGRAM_RATE_LIMIT){
        Serial.println("[TELEGRAM] Da gui tin nhan gan day");
        return;
    }

    last_telegram_time = now;

    HTTPClient http;
    String url = "https://api.telegram.org/bot";
    url += TELEGRAM_TOKEN;
    url += "/sendMessage?chat_id=";
    url += TELEGRAM_CHAT_ID;
    url += "&text=";
    url += message;

    http.setConnectTimeout(5000); // 5 giay
    http.begin(url);
    int httpCode = http.GET();
    if(httpCode == 200){
        Serial.println("[TELEGRAM] Tin nhan canh bao da duoc gui thanh cong.");
    }else{
        Serial.printf("[TELEGRAM] Loi khi gui tin nhan: %d\n", httpCode);
    }
    http.end();

}
