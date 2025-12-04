#include "ota_handler.h"
#include "config.h"
#include "logger.h"
#include <ArduinoOTA.h>
#include "constants.h"
#include <LittleFS.h>  
#include <SPIFFS.h>
void initOTA() {
  Serial.println("[OTA] Initializing OTA...");
  
  ArduinoOTA.setHostname(DEVICE_ID);
  ArduinoOTA.setPassword("iot2025"); // OTA password
  
  ArduinoOTA.onStart([]() {
    String type;
    if (ArduinoOTA.getCommand() == U_FLASH) {
      type = "sketch";
    } else { // U_SPIFFS
      type = "filesystem";
      SPIFFS.end();
    }
    
    Serial.println("[OTA] Start updating " + type);
    addLog(LOG_LEVEL_INFO, "OTA update started: " + type);
  });
  
  ArduinoOTA.onEnd([]() {
    Serial.println("\n[OTA] Update complete!");
    addLog(LOG_LEVEL_INFO, "OTA update complete");
  });
  
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("[OTA] Progress: %u%%\r", (progress / (total / 100)));
  });
  
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("[OTA] Error[%u]: ", error);
    String errorMsg;
    
    if (error == OTA_AUTH_ERROR) errorMsg = "Auth Failed";
    else if (error == OTA_BEGIN_ERROR) errorMsg = "Begin Failed";
    else if (error == OTA_CONNECT_ERROR) errorMsg = "Connect Failed";
    else if (error == OTA_RECEIVE_ERROR) errorMsg = "Receive Failed";
    else if (error == OTA_END_ERROR) errorMsg = "End Failed";
    
    Serial.println(errorMsg);
    addLog(LOG_LEVEL_ERROR, "OTA error: " + errorMsg);
  });
  
  ArduinoOTA.begin();
  
  Serial.println("[OTA] OTA initialized");
  addLog(LOG_LEVEL_INFO, "OTA initialized");
}

void handleOTA() {
  ArduinoOTA.handle();
}
