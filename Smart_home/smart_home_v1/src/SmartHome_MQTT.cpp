#include "config.h"
#include "mqtt_handler.h"
#include "sensors.h"
#include "relay_control.h"
#include <WiFi.h>

unsigned long lastSensorReadTime = 0;
unsigned long lastMqttPublishTime = 0;
unsigned long lastWifiCheckTime = 0;
unsigned long lastSaferyCheckTime = 0;

SensorReadings currentReadings;

void setup() {
    Serial.begin(115200);
    delay(100);
// banner
    Serial.println("\n\n");
    Serial.println("╔═══════════════════════════════════════╗");
    Serial.println("║  Smart Home MQTT System Starting      ║");
    Serial.println("║  ESP32-WROOM-32 → HiveMQ              ║");
    Serial.println("╚═══════════════════════════════════════╝");

// chon che do pin
    pinMode(PIN_LED_RED, OUTPUT);
    pinMode(PIN_LED_GREEN, OUTPUT);
    pinMode(PIN_BUZZER, OUTPUT);
// bao tri trang thai khoi dong
    digitalWrite(PIN_LED_RED, HIGH);
    digitalWrite(PIN_LED_GREEN, LOW);
// khoi tao sensors
    initSensors();
    delay(1000);

//khoi tao relay
    relayControl.begin();
    delay(500);

// ket noi wifi
connectWiFi();

// khoi tao mqtt
    initMQTT();

digitalWrite(PIN_LED_RED, LOW);
digitalWrite(PIN_LED_GREEN, HIGH);
Serial.println("[Setup] He thong khoi dong thanh cong.");
}


// ham loop chinh

void loop(){
    unsigned long now = millis();

    // task1: keep alive wifi
    if (now - lastWifiCheckTime >= WIFI_CHECK_INTERVAL_MS) {
        lastWifiCheckTime = now;
        if (WiFi.status() != WL_CONNECTED) {
            Serial.println("[WiFi] Mat ket noi WiFi, dang ket noi lai...");
            WiFi.reconnect();
        }else{
            Serial.println("[WiFi] Ket noi WiFi on dinh.");
        }
    }

    // task2: mqtt loop
    mqttLoop();

    // task3: doc cam bien
    if (now - lastSensorReadTime >= SENSOR_READ_INTERVAL_MS) {
        lastSensorReadTime = now;
        readALlSensors(currentReadings);
    }

    // task4: gui du lieu mqtt
    if (now - lastMqttPublishTime >= MQTT_PUBLISH_INTERVAL_MS) {
        lastMqttPublishTime = now;
        if (isMQTTConnected()) {
            publishSensorData(currentReadings);
        } else {
            Serial.println("[MQTT] Khong the gui du lieu, chua ket noi.");
        }
    }

    // task5: kiem tra timeout relay
    if (now - lastSaferyCheckTime >= SAFETY_CHECK_INTERVAL_MS) {
        lastSaferyCheckTime = now;
        relayControl.checkTimeout();
        // kiem tra muc do gas
        if (currentReadings.gasLevel >= GAS_LEVEL_THRESHOLD) {
            Serial.println("[Safety] Muc do khi gas nguy hiem, tat relay!");
            digitalWrite(PIN_LED_RED, HIGH);
            tone(PIN_BUZZER, 1000, 500);  // Phat tin hieu am thanh
            // tat relay neu dang bat
            if (relayControl.getState()) {
                relayControl.turnOFF();
            }
            if (isMQTTConnected()){
                mqttClient.publish(MQTT_TOPIC_ALERT, "Gas high.", true);
            }
            else {
                digitalWrite(PIN_LED_RED, LOW);
            }
        }
    }
    delay(10); // tranh loop chay qua nhanh
}


// ket noi wifi
void connectWiFi(){
    Serial.printf("[WiFi] Dang ket noi WiFi SSID: %s\n", WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    Serial.println();
    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.printf("[WiFi] Da ket noi WiFi. IP: %s\n", WiFi.localIP().toString().c_str());
    }
    else {
        Serial.println("[WiFi] Ket noi WiFi that bai.");
    }    
}