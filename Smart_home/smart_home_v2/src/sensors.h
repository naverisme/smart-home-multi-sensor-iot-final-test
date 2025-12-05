#ifndef SENSORS_H
#define SENSORS_H


#include <Arduino.h>
#include <DHT.h>
#include <BH1750.h>
#include <Wire.h>


// Luu y: cac noi dung in len Serial hay viet bang tieng Viet khong dau


// ========== KHOI TAO CAM BIEN ==========
// Ham khoi tao cac cam bien va giao tiep
void initSensors();


// ========== DOC CAM BIEN ==========
// Ham doc tat ca cam bien
void readAllSensors();
// Doc nhiet do tu DHT22 (don vi: do C)
float readDHT22Temperature();
// Doc do am tu DHT22 (don vi: %)
float readDHT22Humidity();
// Doc gia tri MQ135 (ADC/tuong ung)
int readMQ135Gas();
// Doc do sang tu BH1750 (don vi: lux)
float readBH1750Light();
// Doc PIR - phat hien chuyen dong (true neu co chuyen dong)
bool readPIRMotion();


// ========== KIEM TRA DU LIEU CAM BIEN ==========
// Kiem tra tinh hop le cua cac gia tri cam bien
bool validateSensorReadings();


// ========== DEBUG FUNCTIONS (NEW) ============
// Test MQ135 ADC - doc 50 lan va in diagnostic
void debugMQ135ADC();
// In trang thai hien tai cua tat ca cam bien
void printSensorStatus();


// ========== DOI TUONG CAM BIEN TOAN CUC ==========
// Doi tuong DHT (DHT22)
extern DHT dht;
// Doi tuong BH1750 (light sensor)
extern BH1750 lightMeter;


// ========== HAM TIEN ICH VOI SERIAL ==========
// Ham loai bo dau tieng Viet (tra ve chuoi khong dau)
String stripDiacritics(const String &input);
// Ham in len Serial sau khi loai bo dau tieng Viet
void printVN(const String &msg);


#endif // SENSORS_H
