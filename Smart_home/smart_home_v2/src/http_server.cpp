#include "http_server.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include "relay_control.h"
#include "storage_handler.h"
#include <WebServer.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>  // *** FIX: Thêm dòng này ***
#include "constants.h"

WebServer server(80);

// ========== AUTHENTICATION ==========
bool authenticate() {
  if (!server.authenticate(gConfig.http_user.c_str(), gConfig.http_pass.c_str())) {
    server.requestAuthentication();
    return false;
  }
  return true;
}

// ========== HANDLER: ROOT ==========
void handleRoot() {
  if (!SPIFFS.exists("/index.html")) {
    server.send(404, "text/html", "<h1>404: index.html not found</h1><p>Upload SPIFFS files</p>");
    return;
  }
  
  File file = SPIFFS.open("/index.html", "r");
  server.streamFile(file, "text/html");
  file.close();
}

// ========== HANDLER: API LATEST ==========
void handleAPILatest() {
  String json = formatSensorJSON(gState.current);
  server.send(200, "application/json", json);
}

// ========== HANDLER: API LOG ==========
void handleAPILog() {
  String json = readLastLogs(100);
  server.send(200, "application/json", json);
}

// ========== HANDLER: API RELAY (Protected) ==========
void handleAPIRelay() {
  if (!authenticate()) return;
  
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
  
  String action = doc["action"];
  
  if (action == "ON") {
    setRelay(true);
    server.send(200, "application/json", "{\"status\":\"OK\",\"relay\":\"ON\"}");
  } else if (action == "OFF") {
    setRelay(false);
    server.send(200, "application/json", "{\"status\":\"OK\",\"relay\":\"OFF\"}");
  } else {
    server.send(400, "application/json", "{\"error\":\"Invalid action\"}");
  }
}

// ========== HANDLER: API LOGS ==========
void handleAPILogs() {
  String json = getLogsJSON();
  server.send(200, "application/json", json);
}

// ========== HANDLER: SETTINGS ==========
void handleSettings() {
  if (!authenticate()) return;
  
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<title>Settings</title>";
  html += "<style>body{font-family:Arial;margin:20px;background:#f0f0f0;}";
  html += ".container{max-width:600px;margin:0 auto;background:white;padding:20px;border-radius:10px;}";
  html += "label{display:block;margin-top:10px;font-weight:bold;}";
  html += "input{width:100%;padding:8px;margin-top:5px;border:1px solid #ddd;border-radius:4px;}";
  html += "button{background:#4CAF50;color:white;padding:10px 20px;border:none;border-radius:4px;cursor:pointer;margin-top:20px;}";
  html += "</style></head><body>";
  html += "<div class='container'>";
  html += "<h1>⚙️ Settings</h1>";
  html += "<form action='/save_config' method='POST'>";
  
  html += "<h3>Thresholds</h3>";
  html += "<label>Temp ON (°C):</label><input name='temp_on' value='" + String(gConfig.temp_threshold_on) + "'>";
  html += "<label>Temp OFF (°C):</label><input name='temp_off' value='" + String(gConfig.temp_threshold_off) + "'>";
  html += "<label>Gas Threshold (ppm):</label><input name='gas' value='" + String(gConfig.gas_threshold) + "'>";
  html += "<label>Light OFF (lux):</label><input name='light' value='" + String(gConfig.light_threshold_off) + "'>";
  
  html += "<button type='submit'>💾 Save</button>";
  html += "</form>";
  html += "<p><a href='/'>← Back to Dashboard</a></p>";
  html += "</div></body></html>";
  
  server.send(200, "text/html", html);
}

// ========== HANDLER: SAVE CONFIG ==========
void handleSaveConfig() {
  if (!authenticate()) return;
  
  gConfig.temp_threshold_on = server.arg("temp_on").toFloat();
  gConfig.temp_threshold_off = server.arg("temp_off").toFloat();
  gConfig.gas_threshold = server.arg("gas").toInt();
  gConfig.light_threshold_off = server.arg("light").toFloat();
  
  saveConfig();
  
  server.send(200, "text/html", "<h1>✅ Settings saved!</h1><p><a href='/settings'>Back</a></p>");
  addLog(LOG_LEVEL_INFO, "Settings updated via web");
}

// ========== HANDLER: CSS ==========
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
void handleJS() {
  if (!SPIFFS.exists("/app.js")) {
    server.send(404, "text/plain", "app.js not found");
    return;
  }
  
  File file = SPIFFS.open("/app.js", "r");
  server.streamFile(file, "application/javascript");
  file.close();
}

// ========== INIT HTTP SERVER ==========
void initHTTPServer() {
  Serial.println("[HTTP] Initializing web server...");
  
  server.on("/", HTTP_GET, handleRoot);
  server.on("/style.css", HTTP_GET, handleCSS);
  server.on("/app.js", HTTP_GET, handleJS);
  server.on("/api/latest", HTTP_GET, handleAPILatest);
  server.on("/api/log", HTTP_GET, handleAPILog);
  server.on("/api/relay", HTTP_POST, handleAPIRelay);
  server.on("/api/logs", HTTP_GET, handleAPILogs);
  server.on("/settings", HTTP_GET, handleSettings);
  server.on("/save_config", HTTP_POST, handleSaveConfig);
  
  server.begin();
  
  Serial.println("[HTTP] Web server started on port 80");
  addLog(LOG_LEVEL_INFO, "HTTP server started");
}

void handleHTTPClient() {
  server.handleClient();
}
