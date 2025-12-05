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

// Khai bao client TLS va MQTT client
WiFiClientSecure espClient;
PubSubClient mqttClient(espClient);

// Thoi diem thu ket noi lai MQTT
unsigned long lastMQTTReconnectAttempt = 0;

// Khoi tao MQTT (cau hinh server, callback, keepalive)
void initMQTT() {
  Serial.println("[MQTT] Khoi tao MQTT...");

  // Su dung TLS nhung khong xac thuc chung chi (de dang)
  espClient.setInsecure();

  mqttClient.setServer(gConfig.mqtt_server.c_str(), gConfig.mqtt_port);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setKeepAlive(60);

  addLog(LOG_LEVEL_INFO, "MQTT initialized");
}

// Thuc hien ket noi den broker MQTT
bool connectMQTT() {
  Serial.printf("[MQTT] Dang ket noi toi %s:%d...\n",
                gConfig.mqtt_server.c_str(), gConfig.mqtt_port);

  bool connected = mqttClient.connect(
    gConfig.mqtt_client_id.c_str(),
    gConfig.mqtt_user.c_str(),
    gConfig.mqtt_pass.c_str()
  );

  if (connected) {
    Serial.println("[MQTT] Da ket noi!");

    // Dang ky cac topic dieu khien
    mqttClient.subscribe("home/relay/control");
    mqttClient.subscribe("home/config");

    Serial.println("[MQTT] Da dang ky cac topic dieu khien");

    gState.mqttConnected = true;
    addLog(LOG_LEVEL_INFO, "MQTT connected");

    // Publish trang thai relay luc dau
    publishRelayStatus();

    return true;
  } else {
    Serial.printf("[MQTT] Ket noi that bai, rc=%d\n", mqttClient.state());
    gState.mqttConnected = false;
    addLog(LOG_LEVEL_ERROR, String("MQTT connection failed: ") + String(mqttClient.state()));

    return false;
  }
}

// Thuc hien thu ket noi lai neu can
void reconnectMQTT() {
  if (mqttClient.connected()) return;
  if (!gState.wifiConnected) return;

  unsigned long now = millis();
  if (now - lastMQTTReconnectAttempt < 5000) return;

  lastMQTTReconnectAttempt = now;

  Serial.println("[MQTT] Dang thu ket noi lai...");
  connectMQTT();
}

// Goi trong loop chinh de xu ly MQTT
void mqttLoop() {
  if (!mqttClient.connected()) {
    gState.mqttConnected = false;
    reconnectMQTT();
  }

  mqttClient.loop();
}

// Publish du lieu sensor dang duoc doc
void publishSensorData() {
  if (!mqttClient.connected()) return;

  String json = formatSensorJSON(gState.current);

  if (mqttClient.publish("home/sensors/data", json.c_str())) {
    gState.totalMQTTPublishes++;
    Serial.println("[MQTT] Da publish du lieu sensor");
  } else {
    Serial.println("[MQTT] Publish du lieu sensor that bai");
  }
}

// Publish trang thai relay (ON/OFF)
void publishRelayStatus() {
  if (!mqttClient.connected()) return;

  String status = gState.relayOn ? "ON" : "OFF";

  if (mqttClient.publish("home/relay/status", status.c_str(), true)) {
    Serial.printf("[MQTT] Da publish trang thai relay: %s\n", status.c_str());
  }
}

// Publish canh bao (loai, gia tri)
void publishAlert(const char* type, float value) {
  if (!mqttClient.connected()) return;

  String json = formatAlertJSON(type, value);

  if (mqttClient.publish("home/alert", json.c_str())) {
    Serial.printf("[MQTT] Da publish canh bao: %s\n", type);
  }
}

// Callback khi nhan tin nhan tu broker
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String topicStr(topic);
  String payloadStr;
  for (unsigned int i = 0; i < length; i++) {
    payloadStr += (char)payload[i];
  }

  Serial.printf("[MQTT] %s = %s\n", topicStr.c_str(), payloadStr.c_str());
  addLog(LOG_LEVEL_INFO, String("MQTT: ") + topicStr + " = " + payloadStr);

  // DIEU KHIEN RELAY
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

  // CAP NHAT CAU HINH (temp threshold)
  else if (topicStr == "home/config") {
    float newThreshold = payloadStr.toFloat();

    if (newThreshold > 0 && newThreshold < 50) {
      gConfig.temp_threshold_on = newThreshold;
      addLog(LOG_LEVEL_INFO, String("Temp threshold updated: ") + String(newThreshold));
    }
  }
}
