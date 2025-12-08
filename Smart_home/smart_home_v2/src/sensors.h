/*
    File: d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/sensors.h

    Cau truc file (dau trang):
    - Phan thong tin file va mo ta
    - Khai bao thu vien
    - Khai bao ham khoi tao va ham doc cam bien
    - Khai bao ham kiem tra va debug
    - Khai bao doi tuong/ bien toan cuc
    - Ham tien ich lien quan den Serial (khong dau)

    Mo ta: Header khai bao giao dien cac ham va doi tuong lien quan den cac cam bien
    (DHT22, BH1750, MQ135, PIR). Comment va thong diep in ra Serial phai la tieng Viet
    khong dau. Giua nguyen cac khai bao ham va cau truc code.
*/

#ifndef SENSORS_H
#define SENSORS_H


#include <Arduino.h>
#include <DHT.h>
#include <BH1750.h>
#include <Wire.h>


// Luu y: cac noi dung in len Serial phai la tieng Viet khong dau


// ========== KHOI TAO CAM BIEN ==========
// Ham khoi tao cac cam bien va giao tiep
// Cong dung: cau hinh chan, khoi tao cac doi tuong thu vien va bat dau giao tiep voi cam bien
void initSensors();


// ========== DOC CAM BIEN ==========
// Ham doc tat ca cam bien
// Cong dung: goi cac ham doc rieng de cap nhat gia tri cam bien hien tai
void readAllSensors();
// Doc nhiet do tu DHT22 (don vi: do C)
// Cong dung: tra ve nhiet do dang float (C)
float readDHT22Temperature();
// Doc do am tu DHT22 (don vi: %)
// Cong dung: tra ve do am tuong ung (percent)
float readDHT22Humidity();
// Doc gia tri MQ135 (ADC/tuong ung)
// Cong dung: tra ve gia tri ADC hoac gia tri tuong ung cua MQ135
int readMQ135Gas();
// Doc do sang tu BH1750 (don vi: lux)
// Cong dung: tra ve do sang (lux)
float readBH1750Light();
// Doc PIR - phat hien chuyen dong (true neu co chuyen dong)
// Cong dung: tra ve true neu PIR phat hien chuyen dong, nguoc lai tra ve false
bool readPIRMotion();


// ========== KIEM TRA DU LIEU CAM BIEN ==========
// Kiem tra tinh hop le cua cac gia tri cam bien
// Cong dung: danh gia tinh hop le/phan biet loi cua cac doc cam bien
bool validateSensorReadings();


// ========== DEBUG FUNCTIONS (NEW) ============
// Test MQ135 ADC - doc 50 lan va in diagnostic
// Cong dung: chay thu MQ135 de kiem tra do lech ADC va in ket qua phan tich
void debugMQ135ADC();
// In trang thai hien tai cua tat ca cam bien
// Cong dung: in ra Serial cac gia tri hien tai cua cac cam bien de debug
void printSensorStatus();


// ========== DOI TUONG CAM BIEN TOAN CUC ==========
// Doi tuong DHT (DHT22)
// Cong dung: doi tuong thu vien DHT de su dung trong file .cpp
extern DHT dht;
// Doi tuong BH1750 (light sensor)
// Cong dung: doi tuong thu vien BH1750 de do do sang
extern BH1750 lightMeter;


// ========== HAM TIEN ICH VOI SERIAL ==========
// Ham loai bo dau tieng Viet (tra ve chuoi khong dau)
// Cong dung: chuyen chuoi co dau sang chuoi khong dau de in len Serial
String stripDiacritics(const String &input);
// Ham in len Serial sau khi loai bo dau tieng Viet
// Cong dung: in thong diep da duoc stripDiacritics xu ly
void printVN(const String &msg);


#endif // SENSORS_H
