/*
    FILE: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/mqtt_handler.h
    MO TA: Cau truc va chuc nang cac ham xu ly MQTT cho ung dung Smart Home.
    MUC DICH: Dinh nghia prototype cac ham khoi tao, ket noi, publish va callback MQTT.
    CACH SU DUNG: Include file nay trong file .cpp thuc thi de truyen prototype va thong tin callback.
    CHI TIET CAC THANH PHAN:
        - initMQTT(): khoi tao cau hinh, doi tuong MQTT va thu vien lien quan.
        - connectMQTT(): ket noi den broker MQTT, tra ve true neu thanh cong.
        - reconnectMQTT(): thu ket noi lai neu ngat ket noi; goi trong loop de on dinh ket noi.
        - mqttLoop(): xu ly phien lam viec MQTT, goi tu loop() de duy tri ket noi va su kien.
        - publishSensorData(): gui du lieu cam bien len topic thich hop.
        - publishRelayStatus(): gui trang thai relay len topic de theo doi.
        - publishAlert(type, value): gui canh bao kem gia tri (vi du: nhiet do vuot nguong).
        - mqttCallback(topic, payload, length): ham callback duoc goi khi co thong diep tu broker.
    GHI CHU: Giữ nguyen code ben duoi; chi them header mo ta o tren.
*/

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
