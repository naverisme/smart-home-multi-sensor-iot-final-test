#include "mqtt_handler.h"
#include "config.h"
#include "relay_control.h"
#include <PubSubClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>


WiFiClient wificlient;
PubSubClient mqttClient(wificlient);

unsigned long lastMqttReconnectAttempt = 0;
const unsigned long MQTT_RECONNECT_INTERVAL = 5000; // 5 seconds
// khoi tao
void initMQTT(){
    mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
    mqttClient.setCallback(onMQTTMessage);
    mqttClient.setBufferSize(1024);
    Serial.printf("[MQTT] ket noi server %s:%d\n", MQTT_BROKER, MQTT_PORT);

}
// connect
bool connectMQTT(){
    if (mqttClient.connected()) {
        return true;
    }

    unsigned long now = millis();
    if (now - lastMqttReconnectAttempt < MQTT_RECONNECT_INTERVAL) {
        return false;
    }

    lastMqttReconnectAttempt = now;
    Serial.println("[MQTT] Dang ket noi...");

    if (mqttClient.connect(DEVICE_ID, MQTT_USER, MQTT_PASSWORD)) {
        Serial.println("[MQTT] Ket noi thanh cong!");

        // dang ki topics
        String relayTopic = String(MQTT_TOPIC_PREFIX) + "/relay/#";
        mqttClient.subscribe(relayTopic.c_str());
        Serial.printf("[MQTT] Da dang ky topic: %s\n", relayTopic.c_str());

        return true;
    } else {
        Serial.print("[MQTT] Ket noi that bai, ma loi = ");
        Serial.print(mqttClient.state());
        Serial.println(". Thu lai sau 5 giay.");
        return false;
    }
}

void mqttLoop(){
    if (!mqttClient.connected()) {
        connectMQTT();
    }
    mqttClient.loop();
}

void publishSensorData(SensorReadings readings) {
    if (!mqttClient.connected()) {
        Serial.println("[MQTT] Khong the gui du lieu, chua ket noi.");
        return;
    }

    // tao json
    StaticJsonDocument<512> doc;
    doc["temp"] = round(readings.temperature * 10) / 10.0; // Lam tron den 1 chu so thap phan
    doc["humi"] = (int)readings.humidity;
    doc["light"] = readings.lightLevel;
    doc["gas"]  = readings.gasLevel;
    doc["motion"] = readings.motionDetected
    doc["ldr"] = readings.ldrValue;
    doc["ts"] = readings.timestamp;

    char buffer[512];
    serializeJson(doc, buffer);
    
    bool success = mqttClient.publish(MQTT_SENSOR_TEMP, buffer, true);
    if (success) {
        Serial.println("[MQTT] Du lieu cam bien da duoc gui.");
    } else {
        Serial.println("[MQTT] Gui du lieu cam bien that bai.");
    }
}  
// xu ly tin nhan den
void onMQTTMessage(char* topic, byte* payload, unsigned int length) {
    String message[length + 1];
    memcpy(message, payload, length);
    message[length] = '\0';
    for (unsigned int i = 0; i < length; i++) {
        message += (char)payload[i];
    }
    Serial.printf("[MQTT] Tin nhan den. Topic: %s, Message: %s\n", topic, message.c_str());

    Static.JsonDocument<256> doc;
    DeserlizationError error = deserializeJson(doc, message);
    if (error) {
        Serial.println("[MQTT] Loi phan tich JSON.");
        return;
    }
// xu ly lenh relay
    if (strcmp(topic, MQTT_TOPIC_RELAY) == 0) {
        String action = doc["action"];
        
        if(action == "ON") {
            relayControl.turnON();
            Serial.println("[MQTT] Relay bat.");
        } else if (action == "OFF") {
            relayControl.turnOFF();
            Serial.println("[MQTT] Relay tat.");
        } else {
            Serial.println("[MQTT] Lenh khong hop le cho relay.");
        }
    }
}

// kiem tra ket noi
bool isMQTTConnected() {
    return mqttClient.connected();
}