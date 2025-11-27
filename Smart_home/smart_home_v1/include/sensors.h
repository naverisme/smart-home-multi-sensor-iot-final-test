#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <DHT.h>
#include <BH1750.h>

// cau truc luu tru du lieu cam bien
struct sensorReadings {
    float temperature;
    float humidity;
    int gasLevel;
    int lightLevel;
    bool motionDetected;
    int ldrValue;
    unsigned long timestamp;

};
// khai bao func
extern void initSensors();
extern void readALlSensors(SensorReadings &readings);
extern float readDHT22Temp();
extern float readDHT22Humidity();
extern int readMQ135Gas();
extern int readBH1750Light();
extern bool readHCSR501Motion();
extern int readLDRAnalog();
extern void validataSensorData(sensorReadings &readings);

#endif // SENSORS_H

