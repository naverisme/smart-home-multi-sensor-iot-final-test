/*
  File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/http_server.cpp

  Cau truc file (muc luc nhanh):
  - Includes: cac header va thu vien ngoai
  - Bien toan cuc: WebServer server(80)
  - Quan ly token: struct AuthToken, mang activeTokens, ham khoi tao/generate/store/validate/remove token
  - Xac thuc: authenticateBasic (Basic Auth cho trang settings)
  - Handlers HTTP:
      * handleRoot: phuc vu index.html tu SPIFFS
      * handleAPILogin: API dang nhap tra ve Bearer token
      * handleAPILogout: API dang xuat xoa token
      * handleAPIStatus: API tra trang thai duoc bao ve bang token
      * handleAPILatest: API cong khai tra ve du lieu moi nhat (backward compat)
      * handleAPILog: API cong khai tra ve log gan nhat
      * handleAPIRelay: API dieu khien relay (protected)
      * handleAPILogs: tra ve tat ca logs dang JSON
      * handleSettings: trang cau hinh (Basic Auth)
      * handleSaveConfig: luu cau hinh vao SPIFFS
      * handleCSS / handleJS: phuc vu file static style va script
      * handleNotFound: trang 404 tuong minh
  - Khoi tao server: initHTTPServer, handleHTTPClient

  Cong dung tung thanh phan (mo ta nhanh, tieng Viet khong dau):
  - Includes: import cac module va header can thiet cho web server, SPIFFS, JSON va cac module project (system_state, config, logger,...)
  - WebServer server(80): doi tuong web server lang nghe tren port 80
  - AuthToken / activeTokens: luu cac token truy cap hien tai, thoi gian tao va trang thai hop le
  - initTokens(): khoi tao mang token (dat cac slot la khong hop le)
  - generateToken(): tao chuoi token ngau nhien 32 ky tu
  - storeToken(token, username): luu token moi vao slot (hoac thay the slot cu nhat)
  - validateToken(token): kiem tra token co hop le va chua het han
  - getAuthToken(): lay token tu header Authorization (Bearer ...)
  - removeToken(token): vo hieu hoa token (logout)
  - authenticateBasic(): kiem tra Basic Auth cho trang settings
  - handleRoot(): phuc vu index.html tu SPIFFS (tra 404 neu khong tim thay)
  - handleAPILogin(): nhan username/password (JSON), cap token neu dung, luu log
  - handleAPILogout(): xoa token hien tai neu co
  - handleAPIStatus(): tra thong tin sensor + relay + he thong (pham vi nay duoc bao ve Bearer token)
  - handleAPILatest(): tra ve du lieu sensor moi nhat (public)
  - handleAPILog(): tra ve mot phan log (public)
  - handleAPIRelay(): nhan yeu cau ON/OFF (POST JSON) de dieu khien relay (yeu cau token)
  - handleAPILogs(): tra ve toan bo logs dang JSON
  - handleSettings(): hien thi form cau hinh tren web (yeu cau Basic Auth)
  - handleSaveConfig(): luu cac tham so tu form vao gConfig va ghi vao SPIFFS
  - handleCSS(), handleJS(): phuc vu file static style va frontend script tu SPIFFS
  - handleNotFound(): inch ra trang 404 tuong minh
  - initHTTPServer(): dang ky cac route, khoi tao token system, bat server va log thong tin
  - handleHTTPClient(): phai goi lien tuc trong loop de xu ly cac request

  Ghi chu: tat ca chu thich va mo ta o tren dung tieng Viet khong dau (khong dau phu am).
*/

#include "http_server.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include "relay_control.h"
#include "storage_handler.h"
#include <WebServer.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "constants.h"

WebServer server(80);

// ========== QUAN LY TOKEN ==========
// Luu tru va kiem soat token truy cap
#define MAX_TOKENS 5
#define TOKEN_EXPIRY 86400000 // 24 gio (milliseconds)

struct AuthToken {
  String token;
  String username;
  unsigned long createdAt;
  bool isValid;
};

AuthToken activeTokens[MAX_TOKENS];

// Khoi tao mang token (dat tat ca slot la khong hop le)
void initTokens() {
  for (int i = 0; i < MAX_TOKENS; i++) {
    activeTokens[i].isValid = false;
  }
}

// Tao token ngau nhien 32 ky tu
String generateToken() {
  String token = "";
  const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
  
  for (int i = 0; i < 32; i++) {
    token += chars[random(0, 62)];
  }
  
  return token;
}

// Luu token moi vao slot (neu day thi thay the slot cu nhat)
void storeToken(String token, String username) {
  // Tim slot trong hoac slot cu nhat
  int oldestIndex = 0;
  unsigned long oldestTime = activeTokens[0].createdAt;
  
  for (int i = 0; i < MAX_TOKENS; i++) {
    if (!activeTokens[i].isValid) {
      oldestIndex = i;
      break;
    }
    if (activeTokens[i].createdAt < oldestTime) {
      oldestTime = activeTokens[i].createdAt;
      oldestIndex = i;
    }
  }
  
  activeTokens[oldestIndex].token = token;
  activeTokens[oldestIndex].username = username;
  activeTokens[oldestIndex].createdAt = millis();
  activeTokens[oldestIndex].isValid = true;
}

// Kiem tra token hop le va het han
bool validateToken(String token) {
  if (token.length() == 0) return false;
  
  unsigned long now = millis();
  
  for (int i = 0; i < MAX_TOKENS; i++) {
    if (activeTokens[i].isValid && activeTokens[i].token == token) {
      // Kiem tra het han
      if (now - activeTokens[i].createdAt > TOKEN_EXPIRY) {
        activeTokens[i].isValid = false;
        return false;
      }
      return true;
    }
  }
  
  return false;
}

// Lay token tu header Authorization (Bearer ...)
String getAuthToken() {
  if (server.hasHeader("Authorization")) {
    String auth = server.header("Authorization");
    if (auth.startsWith("Bearer ")) {
      return auth.substring(7); // Bo "Bearer "
    }
  }
  return "";
}

// Xoa token (logout)
void removeToken(String token) {
  for (int i = 0; i < MAX_TOKENS; i++) {
    if (activeTokens[i].token == token) {
      activeTokens[i].isValid = false;
      break;
    }
  }
}

// ========== XAC THUC (Basic Auth cho /settings) ==========
// Su dung basic auth de vao trang settings
bool authenticateBasic() {
  if (!server.authenticate(gConfig.http_user.c_str(), gConfig.http_pass.c_str())) {
    server.requestAuthentication();
    return false;
  }
  return true;
}

// ========== HANDLER: ROOT ==========
// Phuc vu index.html tu SPIFFS
void handleRoot() {
  if (!SPIFFS.exists("/index.html")) {
    server.send(404, "text/html", 
      "<h1>404: index.html not found</h1>"
      "<p>Upload SPIFFS files using:</p>"
      "<pre>pio run --target uploadfs</pre>"
    );
    return;
  }
  
  File file = SPIFFS.open("/index.html", "r");
  server.streamFile(file, "text/html");
  file.close();
}

// ========== HANDLER: API LOGIN (Bearer Token) ==========
// Nhan username/password va tra ve token neu hop le
void handleAPILogin() {
  if (server.method() != HTTP_POST) {
    server.send(405, "application/json", "{\"success\":false,\"message\":\"Method not allowed\"}");
    return;
  }
  
  String body = server.arg("plain");
  
  StaticJsonDocument<128> doc;
  DeserializationError error = deserializeJson(doc, body);
  
  if (error) {
    server.send(400, "application/json", "{\"success\":false,\"message\":\"Invalid JSON\"}");
    return;
  }
  
  String username = doc["username"] | "";
  String password = doc["password"] | "";
  
  // Kiem tra credentials
  if (username == gConfig.http_user && password == gConfig.http_pass) {
    String token = generateToken();
    storeToken(token, username);
    
    String response = "{\"success\":true,\"token\":\"" + token + "\",\"username\":\"" + username + "\"}";
    server.send(200, "application/json", response);
    
    addLog(LOG_LEVEL_INFO, "Login successful: " + username);
    Serial.println("[HTTP] Dang nhap thanh cong: " + username);
  } else {
    server.send(401, "application/json", "{\"success\":false,\"message\":\"Invalid credentials\"}");
    
    addLog(LOG_LEVEL_WARNING, "Login failed: " + username);
    Serial.println("[HTTP] Dang nhap that bai: " + username);
  }
}

// ========== HANDLER: API LOGOUT ==========
// Xoa token hien tai
void handleAPILogout() {
  String token = getAuthToken();
  if (token.length() > 0) {
    removeToken(token);
    server.send(200, "application/json", "{\"success\":true}");
    Serial.println("[HTTP] Dang xuat thanh cong");
  } else {
    server.send(400, "application/json", "{\"success\":false}");
  }
}

// ========== HANDLER: API STATUS ==========
// Tra thong tin hien tai (protected)
void handleAPIStatus() {
  // Kiem tra token
  String token = getAuthToken();
  if (!validateToken(token)) {
    server.send(401, "application/json", "{\"error\":\"Unauthorized\",\"message\":\"Invalid or expired token\"}");
    return;
  }
  
  // Tra du lieu sensor + relay + system info
  StaticJsonDocument<512> doc;
  
  doc["temperature"] = gState.current.temperature;
  doc["humidity"] = gState.current.humidity;
  doc["gasLevel"] = gState.current.gasLevel;
  doc["light"] = gState.current.light;
  doc["motion"] = gState.current.motion;
  doc["relay"] = gState.relayOn;
  doc["uptime"] = (millis() - gState.bootTime) / 1000;
  doc["timestamp"] = gState.current.timestamp;
  
  // WiFi info
  doc["wifi_rssi"] = WiFi.RSSI();
  doc["ip"] = WiFi.localIP().toString();
  
  String json;
  serializeJson(doc, json);
  server.send(200, "application/json", json);
}

// ========== HANDLER: API LATEST (Public) ==========
// Giu lai cho backward compatibility
void handleAPILatest() {
  // Khong can token cho endpoint nay (public read)
  String json = formatSensorJSON(gState.current);
  server.send(200, "application/json", json);
}

// ========== HANDLER: API LOG (Public) ==========
// Tra mot phan log gan nhat
void handleAPILog() {
  // Khong can token (public)
  String json = readLastLogs(100);
  server.send(200, "application/json", json);
}

// ========== HANDLER: API RELAY (Protected) ==========
// Dieu khien relay qua API
void handleAPIRelay() {
  // Kiem tra token
  String token = getAuthToken();
  if (!validateToken(token)) {
    server.send(401, "application/json", "{\"error\":\"Unauthorized\"}");
    return;
  }
  
  if (server.method() != HTTP_POST) {
    server.send(405, "application/json", "{\"error\":\"Method not allowed\"}");
    return;
  }
  
  String body = server.arg("plain");
  
  StaticJsonDocument<64> doc;
  DeserializationError error = deserializeJson(doc, body);
  
  if (error) {
    server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
    return;
  }
  
  String action = doc["action"] | "";
  
  if (action == "ON") {
    setRelay(true);
    server.send(200, "application/json", "{\"status\":\"OK\",\"relay\":\"ON\"}");
    addLog(LOG_LEVEL_INFO, "Relay turned ON via web");
    Serial.println("[HTTP] Relay -> BAT");
  } else if (action == "OFF") {
    setRelay(false);
    server.send(200, "application/json", "{\"status\":\"OK\",\"relay\":\"OFF\"}");
    addLog(LOG_LEVEL_INFO, "Relay turned OFF via web");
    Serial.println("[HTTP] Relay -> TAT");
  } else {
    server.send(400, "application/json", "{\"error\":\"Invalid action. Use ON or OFF\"}");
  }
}

// ========== HANDLER: API LOGS ==========
// Tra tat ca logs dang JSON
void handleAPILogs() {
  String json = getLogsJSON();
  server.send(200, "application/json", json);
}

// ========== HANDLER: SETTINGS (Basic Auth) ==========
// Trang cau hinh, su dung basic auth
void handleSettings() {
  if (!authenticateBasic()) return;
  
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>Settings - ESP32 Smart Home</title>";
  html += "<style>";
  html += "* { margin: 0; padding: 0; box-sizing: border-box; }";
  html += "body { font-family: 'Segoe UI', Arial, sans-serif; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); min-height: 100vh; padding: 20px; }";
  html += ".container { max-width: 600px; margin: 0 auto; background: white; padding: 30px; border-radius: 15px; box-shadow: 0 10px 40px rgba(0,0,0,0.2); }";
  html += "h1 { color: #667eea; margin-bottom: 20px; font-size: 28px; }";
  html += "h3 { color: #333; margin-top: 25px; margin-bottom: 15px; font-size: 18px; border-bottom: 2px solid #667eea; padding-bottom: 8px; }";
  html += "label { display: block; margin-top: 12px; font-weight: 600; color: #555; font-size: 14px; }";
  html += "input { width: 100%; padding: 10px; margin-top: 5px; border: 1px solid #ddd; border-radius: 6px; font-size: 14px; }";
  html += "input:focus { outline: none; border-color: #667eea; box-shadow: 0 0 0 3px rgba(102,126,234,0.1); }";
  html += "button { background: linear-gradient(135deg, #28a745, #20c997); color: white; padding: 12px 25px; border: none; border-radius: 8px; cursor: pointer; margin-top: 25px; font-size: 14px; font-weight: 600; text-transform: uppercase; width: 100%; }";
  html += "button:hover { transform: translateY(-2px); box-shadow: 0 5px 15px rgba(40,167,69,0.3); }";
  html += ".back-link { display: inline-block; margin-top: 20px; color: #667eea; text-decoration: none; font-weight: 600; }";
  html += ".back-link:hover { text-decoration: underline; }";
  html += ".info { background: #e7f3ff; border-left: 4px solid #2196F3; padding: 12px; margin-top: 20px; border-radius: 6px; font-size: 13px; color: #0d47a1; }";
  html += "</style></head><body>";
  html += "<div class='container'>";
  html += "<h1>⚙️ System Settings</h1>";
  
  html += "<div class='info'>🔒 Changes will be saved to SPIFFS config.json</div>";
  
  html += "<form action='/save_config' method='POST'>";
  
  html += "<h3>🌡️ Temperature Thresholds</h3>";
  html += "<label>Turn Relay ON when temp ≥ (°C):</label>";
  html += "<input type='number' step='0.1' name='temp_on' value='" + String(gConfig.temp_threshold_on) + "' required>";
  html += "<label>Turn Relay OFF when temp ≤ (°C):</label>";
  html += "<input type='number' step='0.1' name='temp_off' value='" + String(gConfig.temp_threshold_off) + "' required>";
  
  html += "<h3>☁️ Gas Alert Threshold</h3>";
  html += "<label>Alert when gas level ≥ (ppm):</label>";
  html += "<input type='number' name='gas' value='" + String(gConfig.gas_threshold) + "' required>";
  
  html += "<h3>☀️ Light Threshold</h3>";
  html += "<label>Turn Relay OFF when light ≥ (lux):</label>";
  html += "<input type='number' step='0.1' name='light' value='" + String(gConfig.light_threshold_off) + "' required>";
  
  html += "<button type='submit'>💾 Save Settings</button>";
  html += "</form>";
  
  html += "<a href='/' class='back-link'>← Back to Dashboard</a>";
  html += "</div></body></html>";
  
  server.send(200, "text/html", html);
}

// ========== HANDLER: SAVE CONFIG ==========
// Luu cau hinh vao SPIFFS
void handleSaveConfig() {
  if (!authenticateBasic()) return;
  
  gConfig.temp_threshold_on = server.arg("temp_on").toFloat();
  gConfig.temp_threshold_off = server.arg("temp_off").toFloat();
  gConfig.gas_threshold = server.arg("gas").toInt();
  gConfig.light_threshold_off = server.arg("light").toFloat();
  
  saveConfig();
  
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta http-equiv='refresh' content='3;url=/'>";
  html += "<style>body{font-family:Arial;text-align:center;padding:50px;background:linear-gradient(135deg,#667eea,#764ba2);color:white;}</style>";
  html += "</head><body>";
  html += "<h1>✅ Settings Saved Successfully!</h1>";
  html += "<p>Redirecting to dashboard in 3 seconds...</p>";
  html += "<p><a href='/' style='color:white;'>Click here if not redirected</a></p>";
  html += "</body></html>";
  
  server.send(200, "text/html", html);
  addLog(LOG_LEVEL_INFO, "Settings updated via web");
  Serial.println("[HTTP] Cau hinh da luu");
}

// ========== HANDLER: CSS ==========
// Phuc vu file style.css tu SPIFFS
void handleCSS() {
  if (!SPIFFS.exists("/style.css")) {
    server.send(404, "text/plain", "style.css not found");
    return;
  }
  
  File file = SPIFFS.open("/style.css", "r");
  server.streamFile(file, "text/css");
  file.close();
}

// ========== HANDLER: JS ==========
// Phuc vu file app.js tu SPIFFS
void handleJS() {
  if (!SPIFFS.exists("/app.js")) {
    server.send(404, "text/plain", "app.js not found");
    return;
  }
  
  File file = SPIFFS.open("/app.js", "r");
  server.streamFile(file, "application/javascript");
  file.close();
}

// ========== HANDLER: 404 ==========
// Trang loi 404 don gian
void handleNotFound() {
  String message = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
  message += "<style>body{font-family:Arial;text-align:center;padding:50px;background:#f0f0f0;}";
  message += "h1{color:#dc3545;}</style></head><body>";
  message += "<h1>404 - Not Found</h1>";
  message += "<p>URI: " + server.uri() + "</p>";
  message += "<p><a href='/'>← Back to Home</a></p>";
  message += "</body></html>";
  
  server.send(404, "text/html", message);
}

// ========== KHOI TA HTTP SERVER ==========
// Dang ky cac route va bat server
void initHTTPServer() {
  Serial.println("[HTTP] Khoi tao web server...");
  
  // Khoi tao token system
  initTokens();
  randomSeed(analogRead(0)); // Seed cho random token
  
  // Public endpoints
  server.on("/", HTTP_GET, handleRoot);
  server.on("/style.css", HTTP_GET, handleCSS);
  server.on("/app.js", HTTP_GET, handleJS);
  server.on("/api/latest", HTTP_GET, handleAPILatest); // Public (backward compatibility)
  server.on("/api/log", HTTP_GET, handleAPILog);       // Public
  server.on("/api/logs", HTTP_GET, handleAPILogs);     // Public
  
  // Authentication endpoints
  server.on("/api/login", HTTP_POST, handleAPILogin);
  server.on("/api/logout", HTTP_POST, handleAPILogout);
  
  // Protected endpoints (Bearer Token)
  server.on("/api/status", HTTP_GET, handleAPIStatus);
  server.on("/api/relay", HTTP_POST, handleAPIRelay);
  
  // Settings (Basic Auth)
  server.on("/settings", HTTP_GET, handleSettings);
  server.on("/save_config", HTTP_POST, handleSaveConfig);
  
  // 404 handler
  server.onNotFound(handleNotFound);
  
  server.begin();
  
  Serial.println("[HTTP] Web server da khoi dong tren port 80");
  Serial.print("[HTTP] Truy cap tai: http://");
  Serial.println(WiFi.localIP());
  
  addLog(LOG_LEVEL_INFO, "HTTP server started on " + WiFi.localIP().toString());
}

void handleHTTPClient() {
  server.handleClient();
}
