#include <Arduino.h>
#include <WiFi.h>

// Import tất cả headers
#include "config.h"
#include "wifi_config.h"
#include "sensors.h"
#include "mqtt.h"
#include "storage.h"
#include "telegram.h"
#include "logic.h"
#include "webserver.h"

// Biến toàn cục để theo dõi thời gian relay được bật
unsigned long relay_on_time = 0;
unsigned long last_sensor_read = 0;
unsigned long last_mqtt_publish = 0;

String RUNTIME_SSID = "";
String RUNTIME_PASSWORD = "";

void setup() {
    Serial.begin(SERIAL_BAUD);
    delay(1000); // Đợi Serial khởi động

   Serial.println("\n[SETUP] KHOI DONG HE THONG...");

    Serial.println("[SETUP] cau hinh GPIO PINS ..");
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW); // tat relay ban dau
    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_GREEN_PIN, HIGH); // bat led xanh bao he thong san sang
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("[SETUP] DA CAU HINH XONG GPIO PINS.");

    sensors_init();
    storage_init();
    Serial.println("[SETUP] DANG KET NOI WIFI...");

    // Tải cấu hình WiFi từ SPIFFS
    loadWiFiConfig(RUNTIME_SSID, RUNTIME_PASSWORD);
    WiFi.mode(WIFI_STA);
    WiFi.begin(RUNTIME_SSID.c_str(), RUNTIME_PASSWORD.c_str());

    int wifi_attempts = 0;
    while (WiFi.status() != WL_CONNECTED && wifi_attempts < 20) {
        delay(500);
        Serial.print(".");
        wifi_attempts++;
    }
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n[SETUP] WIFI DA KET NOI THANH CONG.");
        Serial.print("[SETUP] DIA CHI IP: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\n[SETUP] LOI KET NOI WIFI. KIEM TRA LAI CAU HINH.");
    }

    mqtt_init();
    webserver_init();
    Serial.println("[SETUP] HE THONG DA SAN SANG HOAT DONG.");
    serial.println("[SETUP] ------------------------------");
}

void loop(){
    webserver_handle();
    mqtt_reconnect();

    unsigned long now = millis();

    // Doc cam bien moi SENSOR_READ_INTERVAL
    if (now - last_sensor_read >= SENSOR_READ_INTERVAL) {
        read_dht22();
        read_mq135();
        last_sensor_read = now;
    }

    // Gui du lieu len MQTT moi MQTT_PUBLISH_INTERVAL
    if (now - last_mqtt_publish >= MQTT_PUBLISH_INTERVAL) {
        if (mqtt_client.connected()) {
            StaticJsonDocument<256> doc;
            doc["temperature"] = current_readings.temperature;
            doc["humidity"] = current_readings.humidity;
            doc["gas_Level"] = current_readings.gas_Level;
            doc["light_lux"] = current_readings.light_lux;
            doc["motion_detected"] = current_readings.motion_detected;
            doc["relay_state"] = current_readings.relay_state;

            char buffer[256];
            size_t n = serializeJson(doc, buffer);
            mqtt_client.publish(MQTT_TOPIC_SENSORS, buffer, n);
            Serial.println("[MQTT] Du lieu cam bien da duoc gui len MQTT.");
        }
        last_mqtt_publish = now;
    }

    // Kiem tra thoi gian relay da bat
    if (current_readings.relay_state && (now - relay_on_time >= RELAY_MAX_ON_TIME)) {
        Serial.println("[RELAY] Thoi gian toi da da het, tat relay.");
        control_relay(false);
    }

    mqtt_client.loop();
// Doc cam bien moi SENSOR_READ_INTERVAL
    unsigned long now = millis();
    if (now - last_sensor_read >= SENSOR_READ_INTERVAL) {
        read_all_sensors();
        save_to_spiffs(current_readings);
        evaluate_rules();
        last_sensor_read = now;
    }
// Gui du lieu len MQTT moi MQTT_PUBLISH_INTERVAL
    if (now - last_mqtt_publish >= MQTT_PUBLISH_INTERVAL) { // thu ket noi lai moi 10 giay
        push_mqtt_data();
        last_mqtt_publish = now;
    }
// Kiem tra thoi gian relay da bat
    if (current_readings.relay_state && (now - relay_on_time >= RELAY_MAX_ON_TIME)) {
        Serial.println("[RELAY] Thoi gian toi da da het, tat relay.");
        control_relay(false);
    }

    delay(10); // tranh chiem dung CPU
}