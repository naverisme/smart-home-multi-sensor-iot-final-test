/*
    File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/ota_handler.h
    Mo ta: Xu ly OTA (Over-The-Air) cho ung dung Smart Home tren nen tang Arduino/ESP.
    Cau truc file:
        - include guard: OTA_HANDLER_H
        - include Arduino.h: thu vien can thiet cho Arduino/ESP
        - khai bao ham: setupOTA, initOTA, handleOTA

    Cong dung tung thanh phan:
        - OTA_HANDLER_H: chan khong cho file duoc include nhieu lan (include guard)
        - Arduino.h: cung cap kieu du lieu va ham co ban cua Arduino/ESP
        - setupOTA(): ham duoc goi tu setup() de khoi tao va bat dau cau hinh OTA ban dau
        - initOTA(): dang ky cac callback OTA va bat dau dich vu OTA
        - handleOTA(): duoc goi thuong xuyen tu loop() de xu ly su kien OTA

    Ghi chu: Giu nguyen toan bo code ben duoi.
*/

#ifndef OTA_HANDLER_H
#define OTA_HANDLER_H

#include <Arduino.h>

// Thiet lap cac ham lien quan den OTA
// setupOTA(): goi tu setup() de khoi tao va bat dau OTA
// initOTA(): dang ky cac callback OTA va bat dau dich vu OTA
// handleOTA(): goi thuong xuyen tu loop() de xu ly OTA
void setupOTA();

void initOTA();
void handleOTA();

#endif
