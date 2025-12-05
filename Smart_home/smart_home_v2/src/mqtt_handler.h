#ifndef MQTT_HANDLER_H
#define MQTT_HANDLER_H

#include <Arduino.h>

// FILE: mqtt_handler.h
// Chua cac ham xu ly MQTT cho ung dung Smart Home.
// Tat ca comment va thong diep in ra Serial da duoc viet tieng Viet khong dau.

// ========== CHUC NANG MQTT ==========
// Khoi tao cac cau hinh va tai cac thu vien can thiet
void initMQTT();
// Thuc hien ket noi den may chu MQTT, tra ve true neu thanh cong
bool connectMQTT();
// Thu ket noi lai neu bi ngat
void reconnectMQTT();
// Goi trong vong lap de xu ly MQTT (duoc goi tu loop())
void mqttLoop();

// ========== PUBLISHING ==========
// Gui du lieu cam bien len topic phu hop
void publishSensorData();
// Gui trang thai relay len topic
void publishRelayStatus();
// Gui canh bao (type) kem gia tri
void publishAlert(const char* type, float value);

// ========== CALLBACK ==========
// Ham duoc goi khi co thong diep den tu broker
void mqttCallback(char* topic, byte* payload, unsigned int length);

#endif // MQTT_HANDLER_H
