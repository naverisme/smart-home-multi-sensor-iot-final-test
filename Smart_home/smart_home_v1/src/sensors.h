#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
// Cau truc du lieu cam bien
struct SensorData
{
    float temperature;
    float humidity;
    int gas_Level;
    float light_lux;
    bool motion_detected;
    bool relay_state;
    unsigned long timestamp;
};
// Bien toan cuc luu tru du lieu cam bien hien tai
extern SensorData current_readings;
// Ham khoi tao cam bien
void sensors_init();
// Ham doc tat ca cam bien
void read_all_sensors();
// Ham doc tung cam bien
void read_dht22();
void read_mq135();
void read_ldr();
void read_pir();
void read_bh1750();

#endif // SENSORS_H

