#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "config.h"
#include "sensors.h"
#include "storage.h"
#include "logic.h"
#include "webserver.h"

WebServer server(WEB_SERVER_PORT);
String session_token = "";
unsigned long session_expiry = 0;

// Ham khoi tao web server
void webserver_init()
{
    Serial.println("[WEBSERVER] KHOI TAO WEB SERVER...");
    if (!SPIFFS.begin(true)) {
        Serial.println("[WEBSERVER] Loi khi khoi tao SPIFFS!");
        return;
    }
    Serial.println("[WEBSERVER] SPIFFS KHOI TAO THANH CONG.");

    server.on("/", handle_Root);
    server.on("/api/latest", handleGetLatest);
    server.on("/api/log", handleGetLog);
    server.on("/api/relay", handleRelayControl);
    server.on("/login", HTTP_GET, handleLogin);
    server.on("/login", HTTP_POST, handleLoginPost);
    server.on("/config",HTTP_GET, handleConfigWiFi);
    server.on("/config", HTTP_POST, handleConfigSave);
    server.on("/settings", handleSettings);
    server.onNotFound(handleNotFound);

    server.begin();
    Serial.println("[WEBSERVER] DA KHOI TAO XONG WEB SERVER.");
    Serial.printf("[WEBSERVER] TRUY CAP QUA DIA CHI: http://%s/\n", WiFi.localIP().toString().c_str());
}
// Xu ly cac yeu cau den web server
void webserver_handle()
{
    server.handleClient();
}

bool isAuthenticated(){
    String token = server.arg("token");
    if(token.length() == 0){
        token = server.arg("t");
    }
    if (token == session_token && millis() < session_expiry){
        // cap nhat thoi gian het han
        session_expiry = millis() + 15 * 60 * 1000; // gia han 15 phut
        return true;
    }
    return false;
}

void handleGetLatest()
{
    if(!isAuthenticated()){
        server.send(401, "application/json", "{\"error\":\"Unauthorized\"}");
        return;
    }

    DynamicJsonDocument doc(256);
    doc["temp"] = current_readings.temperature;
    doc["humidity"] = current_readings.humidity;
    doc["gas"] = current_readings.gas_Level;
    doc["light"] = current_readings.light_lux;
    doc["motion"] = current_readings.motion_detected;
    doc["relay"] = current_readings.relay_state;


    String response;
    serializeJson(doc, response);
    server.send(200, "application/json", response);
}

void handleConfigSave(){
    if(!isAuthenticated()){
        server.send(401, "text/plain", "Unauthorized");
        return;
    }

    String ssid = server.arg("ssid");
    String password = server.arg("password");
    if(ssid.length() == 0 || ssid.length() > 32 || password.length() > 64){
        server.send(400, "text/plain", "SSID hoac mat khau khong hop le");
        return;
    }
    if password.length() < 8 || password.length() > 64 {
        server.send(400, "text/plain", "mat khau phai tu 8 den 64 ky tu");
        return;
    }

    FILE file = SPIFFS.open(WIFI_CONFIG_FILE, "w");
    if(file){
        file.println(ssid);
        file.println(password);
        file.close();

        Serial.println("[WEBSERVER] LUU CAU HINH WIFI MOI THANH CONG.");
    }
        server.send(200, "text/plain", "Cau hinh wifi moi da duoc luu. Thiet bi se khoi dong lai de ap dung cau hinh.");
        
        delay(2000);
        ESP.restart();
}
