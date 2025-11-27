#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "sensors.h"
#include "mqtt.h"

WiFiClient espClient;
PubSubClient mqtt_client(espClient);
static unsigned long last_mqtt_reconnect = 0;

void mqtt_callback(char* topic, byte* payload, unsigned int length);

void mqtt_init()
{   Serial.println("[MQTT] KHOI TAO MQTT CLIENT...");
    mqtt_client.setServer(MQTT_SERVER, MQTT_PORT);
    mqtt_client.setCallback(mqtt_callback);

    Serial.println("[MQTT] DA KHOI TAO XONG MQTT CLIENT.");
}

void mqtt_reconnect()
{
    if (mqtt_client.connected()) {
        return;
    }

    unsigned long now = millis();
    if (now - last_mqtt_reconnect < 5000) {
        return; // chi thu ket noi moi sau 5 giay
    }
    if(!mqtt_client.connected()) {
        Serial.print("[MQTT] Ket noi den broker...");
    
        if (mqtt_client.connect(MQTT_CLIENT_ID)) {
        Serial.println(" ✓ Đã kết nối!");
        // Subscribe to control topic
        mqtt_client.subscribe(MQTT_TOPIC_RELAY);
        Serial.print("[MQTT] Đã subscribe: ");
        Serial.println(MQTT_TOPIC_RELAY);
        } else {
        Serial.print(" ✗ Kết nối thất bại, rc=");
        Serial.print(mqtt_client.state());
        Serial.println(" Thử lại sau 5 giây");
        }
    last_mqtt_reconnect = now;
    }
}

void loop(){
    if (!mqtt_client.connected()) {
        mqtt_reconnect();
    }
    mqtt_client.loop();
}

void mqtt_callback(char* topic, byte* payload, unsigned int length)
{
    char message[length + 1];
    memcpy(message, payload, length);
    message[length] = '\0';

    Serial.print("[MQTT] Tin nhan den topic: ");
    Serial.print(topic);
    Serial.print(", noi dung: ");
    Serial.println(message);

    if (strcmp(topic, MQTT_TOPIC_RELAY) == 0) {
        // Dieu khien relay
        if (strcmp(message, "ON") == 0) {
            control_relay(true);
            Serial.println("[MQTT] Nhận lệnh bật relay.");
            mqtt_client.publish("home/relay/status", "ON");
        } else if (strcmp(message, "OFF") == 0) {
            control_relay(false);
            Serial.println("[MQTT] Nhận lệnh tắt relay.");
            mqtt_client.publish("home/relay/status", "OFF");
        } else {
            Serial.println("[MQTT] Tin nhan dieu khien relay khong hop le.");
        }
    }
}

void push_mqtt_data()
{
    if (!mqtt_client.connected()) {
        Serial.println("[MQTT] Khong the gui du lieu, chua ket noi den broker.");
        return;
    }

    StaticJsonDocument<256> doc;
    doc["temperature"] = current_readings.temperature;
    doc["humidity"] = current_readings.humidity;
    doc["gas_Level"] = current_readings.gas_Level;
    doc["light_lux"] = current_readings.light_lux;
    doc["motion_detected"] = current_readings.motion_detected;
    doc["relay_state"] = current_readings.relay_state;
    doc["timestamp"] = current_readings.timestamp;

    char json_buffer[256];
    size_t n = serializeJson(doc, json_buffer);

    if (mqtt_client.publish(MQTT_TOPIC_SENSORS, json_buffer, n)) {
        Serial.println("[MQTT] Da gui du lieu cam bien len MQTT:");
        Serial.println(json_buffer);
    } else {
        Serial.println("[MQTT] Loi khi gui du lieu cam bien len MQTT.");
    }
}