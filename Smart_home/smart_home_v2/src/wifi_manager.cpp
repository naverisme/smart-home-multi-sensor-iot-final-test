/*
  File: wifi_manager.cpp
  Mo ta: Xu ly cac chuc nang lien quan den WiFi va config portal tren ESP32.
         File bao gom:
           - Khoi tao va ket noi WiFi o che do STA
           - Co che reconnect neu mat ket noi
           - Tao mot Access Point (AP) voi mot web server de cau hinh (config portal)
           - Xu ly form luu cau hinh va reboot
  Thanh phan chinh (cong dung tung thanh phan):
    - configServer (WebServer): Web server cho config portal (lang nghe o cong 80)
    - configPortalActive (bool): Trang thai neu config portal dang hoat dong
    - initWiFi(): Khoi tao WiFi (che do STA, hostname)
    - connectWiFi(): Ket noi den WiFi su dung thong tin tu gConfig
    - reconnectWiFi(): Thu ket noi lai neu mat ket noi
    - checkWiFiConnection(): Kiem tra trang thai ket noi va goi reconnect neu can
    - startConfigPortal(): Bat AP va khoi dong web server cho config portal, dinh nghia routes
    - isConfigPortalActive(): Tra ve trang thai config portal
    - handleConfigPortalLoop(): Goi de xu ly cac request web khi config portal dang hoat dong

  Luu y: Toan bo ghi ra Serial da duoc viet bang tieng Viet khong dau.
*/

#include "wifi_manager.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "storage_handler.h"
#include <WiFi.h>
#include <WebServer.h>
#include "constants.h"

// Bien server cho config portal (AP)
WebServer configServer(80);
// Trang thai cua config portal (dang hoat dong hay khong)
bool configPortalActive = false;

// Ham khoi tao WiFi (che do STA, hostname)
// Cong dung: thiet lap che do WiFi la STA va dat hostname cho thiet bi
void initWiFi() {
  Serial.println("[WiFi] Dang khoi tao WiFi...");
  
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(DEVICE_ID);
  
  addLog(LOG_LEVEL_INFO, "WiFi initialized");
}

// Ham ket noi WiFi voi thong tin tu cau hinh (gConfig)
// Cong dung: bat ket noi den SSID/Password luu trong gConfig, tra ve true neu thanh cong
bool connectWiFi() {
  Serial.printf("[WiFi] Dang ket noi toi %s...\n", gConfig.wifi_ssid.c_str());
  
  WiFi.begin(gConfig.wifi_ssid.c_str(), gConfig.wifi_pass.c_str());
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WiFi] Da ket noi!");
    Serial.printf("[WiFi] Dia chi IP: %s\n", WiFi.localIP().toString().c_str());
    Serial.printf("[WiFi] Cuong do tin hieu: %d dBm\n", WiFi.RSSI());
    
    gState.wifiConnected = true;
    addLog(LOG_LEVEL_INFO, String("Da ket noi WiFi: ") + WiFi.localIP().toString());
    
    return true;
  } else {
    Serial.println("\n[WiFi] Ket noi that bai!");
    gState.wifiConnected = false;
    addLog(LOG_LEVEL_ERROR, "Ket noi WiFi that bai");
    
    return false;
  }
}

// Ham thu ket noi lai neu mat ket noi
// Cong dung: neu trang thai khong la WL_CONNECTED thi thu ket noi lai
void reconnectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  
  Serial.println("[WiFi] Dang ket noi lai...");
  addLog(LOG_LEVEL_WARNING, "Dang ket noi lai WiFi");
  
  WiFi.disconnect();
  delay(1000);
  connectWiFi();
}

// Ham kiem tra trang thai ket noi WiFi, goi reconnect neu can
// Cong dung: kiem tra tinh trang va cap nhat gState, goi reconnect neu mat ket noi
void checkWiFiConnection() {
  if (WiFi.status() != WL_CONNECTED) {
    gState.wifiConnected = false;
    Serial.println("[WiFi] Mat ket noi WiFi!");
    addLog(LOG_LEVEL_ERROR, "Mat ket noi WiFi");
    // Bao trang thai loi WiFi: LED do ON, LED xanh OFF
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
    reconnectWiFi();
  } else {
    gState.wifiConnected = true;
    // Bao trang thai WiFi OK: LED xanh ON, LED do OFF
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
  }
}

// Ham bat config portal (tao AP va web server de cau hinh)
// Cong dung: tao mot AP de nguoi dung ket noi va mo mot web server de nhap cau hinh
void startConfigPortal() {
  Serial.println("[Config Portal] Bat che do AP...");
  
  WiFi.mode(WIFI_AP);
  WiFi.softAP(DEFAULT_AP_SSID, DEFAULT_AP_PASS);
  
  Serial.printf("[Config Portal] SSID AP: %s\n", DEFAULT_AP_SSID);
  Serial.printf("[Config Portal] Mat khau AP: %s\n", DEFAULT_AP_PASS);
  Serial.printf("[Config Portal] IP AP: %s\n", WiFi.softAPIP().toString().c_str());
  Serial.println("[Config Portal] Ket noi voi AP va truy cap http://192.168.4.1");
  
  configPortalActive = true;
  addLog(LOG_LEVEL_INFO, "Config portal started");
  
  // Cau hinh cac route cho web server cau hinh
  configServer.on("/", HTTP_GET, []() {
    String html = "<!DOCTYPE html><html><head>";
    html += "<meta charset='UTF-8'>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
    html += "<title>ESP32 IoT Configuration</title>";
    html += "<style>";
    html += "body { font-family: Arial; margin: 20px; background: #f0f0f0; }";
    html += ".container { max-width: 600px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; }";
    html += "h1 { color: #333; }";
    html += "label { display: block; margin-top: 10px; font-weight: bold; }";
    html += "input { width: 100%; padding: 8px; margin-top: 5px; border: 1px solid #ddd; border-radius: 4px; }";
    html += "button { background: #4CAF50; color: white; padding: 10px 20px; border: none; border-radius: 4px; cursor: pointer; margin-top: 20px; }";
    html += "button:hover { background: #45a049; }";
    html += "</style></head><body>";
    html += "<div class='container'>";
    html += "<h1>🏠 ESP32 IoT Smart Home</h1>";
    html += "<h2>Configuration Portal</h2>";
    html += "<form action='/save' method='POST'>";
    
    html += "<h3>WiFi Settings</h3>";
    html += "<label>WiFi SSID:</label><input name='wifi_ssid' required>";
    html += "<label>WiFi Password:</label><input type='password' name='wifi_pass' required>";
    
    html += "<h3>MQTT Settings</h3>";
    html += "<label>MQTT Server:</label><input name='mqtt_server' value='broker.hivemq.com'>";
    html += "<label>MQTT Port:</label><input type='number' name='mqtt_port' value='8883'>";
    html += "<label>MQTT User:</label><input name='mqtt_user'>";
    html += "<label>MQTT Password:</label><input type='password' name='mqtt_pass'>";
    
    html += "<h3>Firebase Settings</h3>";
    html += "<label>Firebase URL:</label><input name='firebase_url' placeholder='https://xxx.firebaseio.com'>";
    html += "<label>Firebase Auth:</label><input name='firebase_auth' placeholder='Database Secret'>";
    
    html += "<h3>Telegram Settings</h3>";
    html += "<label>Bot Token:</label><input name='telegram_token' placeholder='123456789:ABCdef...'>";
    html += "<label>Chat ID:</label><input name='telegram_chat' placeholder='your_chat_id'>";
    
    html += "<button type='submit'>💾 Save & Reboot</button>";
    html += "</form>";
    html += "</div></body></html>";
    
    configServer.send(200, "text/html", html);
  });
  
  configServer.on("/save", HTTP_POST, []() {
    // Lay du lieu tu form va luu vao gConfig
    gConfig.wifi_ssid = configServer.arg("wifi_ssid");
    gConfig.wifi_pass = configServer.arg("wifi_pass");
    gConfig.mqtt_server = configServer.arg("mqtt_server");
    gConfig.mqtt_port = configServer.arg("mqtt_port").toInt();
    gConfig.mqtt_user = configServer.arg("mqtt_user");
    gConfig.mqtt_pass = configServer.arg("mqtt_pass");
    gConfig.firebase_url = configServer.arg("firebase_url");
    gConfig.firebase_auth = configServer.arg("firebase_auth");
    gConfig.telegram_token = configServer.arg("telegram_token");
    gConfig.telegram_chat = configServer.arg("telegram_chat");
    
    // Luu cau hinh vao bo nho (SPIFFS hoac EEPROM)
    if (saveConfig()) {
      String html = "<!DOCTYPE html><html><head>";
      html += "<meta charset='UTF-8'>";
      html += "<meta http-equiv='refresh' content='5;url=/'>";
      html += "</head><body style='font-family: Arial; text-align: center; padding: 50px;'>";
      html += "<h1>✅ Configuration Saved!</h1>";
      html += "<p>Device will reboot in 5 seconds...</p>";
      html += "</body></html>";
      
      configServer.send(200, "text/html", html);
      
      delay(3000);
      ESP.restart();
    } else {
      configServer.send(500, "text/html", "<h1>❌ Failed to save configuration</h1>");
    }
  });
  
  configServer.begin();
  Serial.println("[Config Portal] Web server da khoi dong");
}

// Tra ve trang thai config portal
bool isConfigPortalActive() {
  return configPortalActive;
}

// Vong lap xu ly request cho config portal
// Cong dung: phai duoc goi trong loop() de xu ly cac request den web server
void handleConfigPortalLoop() {
  if (configPortalActive) {
    static unsigned long lastBlink = 0;
    static bool ledState = false;

    // Nhen LED luan phien de bao dang o che do AP/config
    unsigned long now = millis();
    if (now - lastBlink >= 500) {
      lastBlink = now;
      ledState = !ledState;
      digitalWrite(LED_RED, ledState);
      digitalWrite(LED_GREEN, !ledState);
    }

    configServer.handleClient();  // *** PHAI CO DONG NAY ***
  }
}