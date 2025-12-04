#ifndef MQTT_HANDLER_H
#define MQTT_HANDLER_H

#include <Arduino.h>

// ========== MQTT FUNCTIONS ==========
void initMQTT();
bool connectMQTT();
void reconnectMQTT();
void mqttLoop();

// ========== PUBLISHING ==========
void publishSensorData();
void publishRelayStatus();
void publishAlert(const char* type, float value);

// ========== CALLBACK ==========
void mqttCallback(char* topic, byte* payload, unsigned int length);

#endif // MQTT_HANDLER_H
