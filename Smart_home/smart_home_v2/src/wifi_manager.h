/*
    File: d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/wifi_manager.h
    Project: Smart_home_v2
    Muc dich:
        Quan ly ket noi WiFi, AP config portal va tien ich de in thong diep tieng Viet khong dau ra Serial.
    Cach su dung:
        - Include file nay trong sketch Arduino.
        - Khai bao cac ham o day; dinh nghia chi tiet o wifi_manager.cpp.
    Ghi chu:
        - Tat ca chu thich va thong diep in ra Serial trong du an da duoc chuyen sang tieng Viet khong dau.
*/

#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

// ========== CHUC NANG WIFI ==========
// Khoi tao cac thanh phan lien quan den WiFi.
// Cong dung: thiet lap ban dau cho cac thu vien va bien lien quan, goi 1 lan khi bat may
void initWiFi();

// Thu ket noi WiFi lan dau hoac theo yeu cau.
// Cong dung: thu ket noi toi SSID/Password da cau hinh, tra ve true neu ket noi thanh cong
bool connectWiFi();

// Thu ket noi lai neu mat ket noi.
// Cong dung: su dung khi phat hien mat ket noi de thu lap lai viec ket noi
void reconnectWiFi();

// Kiem tra trang thai ket noi WiFi (goi thuong xuyen trong loop).
// Cong dung: kiem tra va xu ly trang thai (neu can chuyen sang config portal hoac reconnect)
void checkWiFiConnection();

// ========== AP CONFIG PORTAL ==========
// Bat cong cu cau hinh (Access Point + web portal).
// Cong dung: mo mot Access Point tam thoi va web portal cho phep cau hinh WiFi/caidat
void startConfigPortal();

// Tra ve true neu config portal dang hoat dong.
// Cong dung: kiem tra xem dang o che do cau hinh de ung dung co the dieu khien UI
bool isConfigPortalActive();

// Vong lap xu ly cho config portal (goi tu loop khi portal hoat dong).
// Cong dung: xu ly yeu cau HTTP, timeout va cac su kien lien quan den portal
void handleConfigPortalLoop();

// ========== TIEN ICH XUAT SERIAL KHONG DAU ==========
// Ham loai bo dau tieng Viet (dau sac/hoi/nga/huyen/... UTF-8)
// Tra ve: chuoi ASCII khong dau tu chuoi dau vao
String removeDiacritics(const String &s);

// In len Serial sau khi da loai bo dau tieng Viet (su dung de hien thi thong diep khong dau)
// Cong dung: goi ham nay thay cho Serial.println de dam bao tat ca thong diep duoc in la tieng Viet khong dau
void SerialPrintVN(const String &s);

#endif // WIFI_MANAGER_H
