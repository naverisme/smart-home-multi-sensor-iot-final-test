#ifndef WIFI_CONFIG_H
#define WIFI_CONFIG_H

#include <Arduino.h>
#include <SPIFFS.h>
#include "config.h"

void loadWiFiConfig(String &ssid, String &password){
    Serial.println("[WIFI_CONFIG] DOC CAU HINH WIFI TU SPIFFS...");
    File file = SPIFFS.open(WIFI_CONFIG_FILE, "r");
    if(file){
        ssid = file.readStringUntil('\n');
        ssid.trim();
        password = file.readStringUntil('\n');
        password.trim();
        file.close();
        Serial.println("[WIFI_CONFIG] DA DOC CAU HINH WIFI TU SPIFFS.");

        if (ssid.length() > 0 && password.length() > 0) {
            Serial.printf("[WIFI_CONFIG] da tai tu spiffs, SSID: %s\n", ssid.c_str());
            return
        } else {
            Serial.println("[WIFI_CONFIG] CAU HINH WIFI KHONG HOP LE, SU DUNG CAU HINH MAC DINH.");
            ssid = DEFAULT_SSID;
            password = DEFAULT_PASSWORD;
        }
}

#endif // WIFI_CONFIG_H