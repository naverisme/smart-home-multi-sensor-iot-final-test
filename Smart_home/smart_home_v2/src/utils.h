/*
    File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/utils.h

    Cau truc file:
    - Header guard de tranh include nhieu lan
    - Include thu vien: Arduino va system_state (chua dinh nghia SensorReadings)
    - Khai bao prototype cac ham:
            * Ham lay thoi gian (unix, chuoi, uptime)
            * Ham tao chuoi JSON (sensor, relay, alert)
            * Ham kiem tra hop le cho cac gia tri cam bien
            * Ham dieu khien LED (blink, set status)
            * Ham xu ly chuoi (url encode, base64)
    - Luu y: Giữ nguyen cac prototype; neu cac ham in thong tin tren Serial thi noi dung in phai la tieng Viet khong dau

    Cong dung tung thanh phan (tat ca bang tieng Viet khong dau):
    - getUnixTime: tra ve thoi gian Unix (giay tu epoch)
    - getTimeString: tra ve chuoi thoi gian dang "YYYY-MM-DD HH:MM:SS" (khong dau)
    - getUptimeString: tra ve thoi gian hoat dong dang "Xh Ym Zs" (khong dau)
    - formatSensorJSON: tao chuoi JSON cho du lieu cam bien; khoa va gia tri tra ve khong dau
    - formatRelayJSON: tao chuoi JSON cho trang thai relay
    - formatAlertJSON: tao chuoi JSON thong bao canh bao (type, value)
    - isValidTemperature: kiem tra neu gia tri nhiet do hop le
    - isValidHumidity: kiem tra neu gia tri do am hop le
    - isValidGasLevel: kiem tra neu gia tri khi gas hop le
    - isValidLightLevel: kiem tra neu gia tri sang hop le
    - blinkLED: nhap nhay LED tren chan 'pin' voi so lan 'times' va do tre 'delayMs'
    - setStatusLED: dat trang thai den: true = ok, false = loi (neu in tren Serial thi phai la tieng Viet khong dau)
    - urlEncode: ma hoa URL, tra ve chuoi ASCII (khong dau)
    - base64Encode: ma hoa Base64, tra ve chuoi ASCII (khong dau)
*/

#ifndef UTILS_H
#define UTILS_H

#include <Arduino.h>
#include "system_state.h"

// ========== HAM THOI GIAN ==========
// Lay thoi gian Unix (giay tu epoch)
// Tra ve chuoi thoi gian dang "YYYY-MM-DD HH:MM:SS" (khong dau)
// Tra ve thoi gian hoat dong (uptime) dang "Xh Ym Zs" (khong dau)
unsigned long getUnixTime();
String getTimeString();
String getUptimeString();

// ========== DINH DANG JSON ==========
// Tao chuoi JSON cho doc lieu cam bien. Khoa va gia tri duoc tra ve khong dau.
// Chu thong bao va khoa JSON trong cac ham nay nen la tieng Viet khong dau.
String formatSensorJSON(const SensorReadings& readings);
String formatRelayJSON(bool state);
String formatAlertJSON(const char* type, float value);

// ========== KIEM TRA HOP LE ==========
// Kiem tra neu gia tri hop le theo gioi han mong muon
bool isValidTemperature(float temp);
bool isValidHumidity(float humidity);
bool isValidGasLevel(int gas);
bool isValidLightLevel(float lux);

// ========== DIEU KHIEN LED ==========
// Blink LED tren chan 'pin' voi 'times' lan, do tre mac dinh la 200 ms
void blinkLED(int pin, int times, int delayMs = 200);
// Dat den trang thai: true = ok, false = loi
// Neu in thong tin tren Serial, su dung tieng Viet khong dau
void setStatusLED(bool ok);

// ========== HAM HO TRO CHUOI ==========
// Ham ma hoa URL va Base64. Ket qua tra ve la chuoi ASCIIs (khong dau)
String urlEncode(const String& str);
String base64Encode(const String& str);

#endif // UTILS_H
