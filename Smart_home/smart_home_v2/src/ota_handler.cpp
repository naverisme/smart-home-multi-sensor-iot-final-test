/*
 File: ota_handler.cpp
 Duong dan: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/ota_handler.cpp

 Cau truc file:
 - Includes: thu vien va header can thiet
 - Mo ta file: xu ly OTA (over-the-air) cap nhat cho thiet bi
 - Ham initOTA(): khoi tao ArduinoOTA, dat hostname, mat khau, dang ky callback, bat dau OTA
 - Ham handleOTA(): goi trong loop de xu ly OTA
 - Callback onStart: xu ly truoc khi cap nhat (dong filesystem neu can)
 - Callback onEnd: thong bao ket thuc
 - Callback onProgress: hien thi tien do cap nhat
 - Callback onError: xu ly va log loi
 - Ghi log: su dung ham addLog tu logger.h de luu thong tin

 Cong dung tung thanh phan:
 - #include "ota_handler.h": header cho cac dinh nghia ham o day
 - #include "config.h": chua DEVICE_ID va cau hinh khac
 - #include "logger.h": chua ham addLog va muc log
 - #include <ArduinoOTA.h>: thu vien OTA cho ESP
 - #include "constants.h": cac hang so dung chung
 - #include <LittleFS.h> / <SPIFFS.h>: filesystem neu can dieu khien truoc va sau cap nhat
 - initOTA(): dat cau hinh OTA va dang ky cac ham callback, goi ArduinoOTA.begin()
 - handleOTA(): phai goi thuong xuyen trong loop de xu ly OTA

 Luu y:
 - Giua cac chuoi thong bao khong su dung dau tieng Viet (khong dau)
 - De bao mat, thay mat khau mac dinh khi ra san pham
*/

#include "ota_handler.h"
#include "config.h"
#include "logger.h"
#include <ArduinoOTA.h>
#include "constants.h"
#include <LittleFS.h>  
#include <SPIFFS.h>

// File: ota_handler.cpp
// Mo ta: Xu ly OTA (over-the-air) cap nhat cho thiet bi
// Chua cac ham khoi tao va xu ly OTA

// Khoi tao OTA va cai dat cac ham callback
void initOTA() {
  Serial.println("[OTA] Khoi tao OTA..."); // thong bao tren Serial
  
  ArduinoOTA.setHostname(DEVICE_ID);
  ArduinoOTA.setPassword("iot2025"); // mat khau OTA
  
  // Callback khi bat dau cap nhat
  ArduinoOTA.onStart([]() {
    String type;
    if (ArduinoOTA.getCommand() == U_FLASH) {
      type = "sketch";
    } else { // U_SPIFFS
      type = "filesystem";
      SPIFFS.end(); // dong SPIFFS truoc khi cap nhat filesystem
    }
    
    Serial.println("[OTA] Bat dau cap nhat " + type);
    addLog(LOG_LEVEL_INFO, "OTA bat dau cap nhat: " + type);
  });
  
  // Callback khi ket thuc cap nhat
  ArduinoOTA.onEnd([]() {
    Serial.println("\n[OTA] Cap nhat hoan tat!");
    addLog(LOG_LEVEL_INFO, "OTA cap nhat hoan tat");
  });
  
  // Callback hien thi tien do
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("[OTA] Tien do: %u%%\r", (progress / (total / 100)));
  });
  
  // Callback xu ly loi
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("[OTA] Loi[%u]: ", error);
    String errorMsg;
    
    if (error == OTA_AUTH_ERROR) errorMsg = "Xac thuc that bai";
    else if (error == OTA_BEGIN_ERROR) errorMsg = "Bat dau that bai";
    else if (error == OTA_CONNECT_ERROR) errorMsg = "Ket noi that bai";
    else if (error == OTA_RECEIVE_ERROR) errorMsg = "Nhan du lieu that bai";
    else if (error == OTA_END_ERROR) errorMsg = "Ket thuc that bai";
    
    Serial.println(errorMsg);
    addLog(LOG_LEVEL_ERROR, "Loi OTA: " + errorMsg);
  });
  
  ArduinoOTA.begin();
  
  Serial.println("[OTA] OTA da khoi tao");
  addLog(LOG_LEVEL_INFO, "OTA da khoi tao");
}

// Goi trong vong loop de xu ly OTA
void handleOTA() {
  ArduinoOTA.handle();
}
