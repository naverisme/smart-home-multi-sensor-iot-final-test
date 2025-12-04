#include "mqtt_handler.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include "relay_control.h"
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "constants.h"

WiFiClientSecure espClient;
PubSubClient mqttClient(espClient);

unsigned long lastMQTTReconnectAttempt = 0;

void initMQTT() {
  Serial.println("[MQTT] Initializing MQTT...");
  
  // Use TLS but don't verify certificate (for simplicity)
  espClient.setInsecure();
  
  mqttClient.setServer(gConfig.mqtt_server.c_str(), gConfig.mqtt_port);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setKeepAlive(60);
  
  addLog(LOG_LEVEL_INFO, "MQTT initialized");
}

bool connectMQTT() {
  Serial.printf("[MQTT] Connecting to %s:%d...\n", 
                gConfig.mqtt_server.c_str(), gConfig.mqtt_port);
  
  bool connected = mqttClient.connect(
    gConfig.mqtt_client_id.c_str(),
    gConfig.mqtt_user.c_str(),
    gConfig.mqtt_pass.c_str()
  );
  
  if (connected) {
    Serial.println("[MQTT] Connected!");
    
    // Subscribe to control topics
    mqttClient.subscribe("home/relay/control");
    mqttClient.subscribe("home/config");
    
    Serial.println("[MQTT] Subscribed to control topics");
    
    gState.mqttConnected = true;
    addLog(LOG_LEVEL_INFO, "MQTT connected");
    
    // Publish initial relay status
    publishRelayStatus();
    
    return true;
  } else {
    Serial.printf("[MQTT] Connection failed, rc=%d\n", mqttClient.state());
    gState.mqttConnected = false;
    addLog(LOG_LEVEL_ERROR, String("MQTT connection failed: ") + String(mqttClient.state()));
    
    return false;
  }
}

void reconnectMQTT() {
  if (mqttClient.connected()) return;
  if (!gState.wifiConnected) return;
  
  unsigned long now = millis();
  if (now - lastMQTTReconnectAttempt < 5000) return;
  
  lastMQTTReconnectAttempt = now;
  
  Serial.println("[MQTT] Reconnecting...");
  connectMQTT();
}

void mqttLoop() {
  if (!mqttClient.connected()) {
    gState.mqttConnected = false;
    reconnectMQTT();
  }
  
  mqttClient.loop();
}

void publishSensorData() {
  if (!mqttClient.connected()) return;
  
  String json = formatSensorJSON(gState.current);
  
  if (mqttClient.publish("home/sensors/data", json.c_str())) {
    gState.totalMQTTPublishes++;
    Serial.println("[MQTT] Published sensor data");
  } else {
    Serial.println("[MQTT] Failed to publish sensor data");
  }
}

void publishRelayStatus() {
  if (!mqttClient.connected()) return;
  
  String status = gState.relayOn ? "ON" : "OFF";
  
  if (mqttClient.publish("home/relay/status", status.c_str(), true)) {
    Serial.printf("[MQTT] Published relay status: %s\n", status.c_str());
  }
}

void publishAlert(const char* type, float value) {
  if (!mqttClient.connected()) return;
  
  String json = formatAlertJSON(type, value);
  
  if (mqttClient.publish("home/alert", json.c_str())) {
    Serial.printf("[MQTT] Published alert: %s\n", type);
  }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String topicStr(topic);
  String payloadStr;
  for (unsigned int i = 0; i < length; i++) {
    payloadStr += (char)payload[i];
  }
  
  Serial.printf("[MQTT] 📩 %s = %s\n", topicStr.c_str(), payloadStr.c_str());
  addLog(LOG_LEVEL_INFO, String("MQTT: ") + topicStr + " = " + payloadStr);
  
  // RELAY CONTROL
  if (topicStr == "home/relay/control") {
    StaticJsonDocument<64> doc;
    DeserializationError error = deserializeJson(doc, payloadStr);
    
    if (!error) {
      String action = doc["action"];
      
      if (action == "ON") {
        setRelay(true);
        publishRelayStatus();
      } else if (action == "OFF") {
        setRelay(false);
        publishRelayStatus();
      }
    }
  }
  
  // CONFIG UPDATE
  else if (topicStr == "home/config") {
    float newThreshold = payloadStr.toFloat();
    
    if (newThreshold > 0 && newThreshold < 50) {
      gConfig.temp_threshold_on = newThreshold;
      addLog(LOG_LEVEL_INFO, String("Temp threshold updated: ") + String(newThreshold));
    }
  }
}
