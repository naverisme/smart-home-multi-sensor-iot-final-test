#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

// ========== CHUC NANG WIFI ==========
// Khoi tao cac thanh phan lien quan den WiFi (goi 1 lan khi bat may)
void initWiFi();

// Thu ket noi WiFi, tra ve true neu ket noi thanh cong
bool connectWiFi();

// Thu ket noi lai neu mat ket noi
void reconnectWiFi();

// Kiem tra trang thai ket noi WiFi (goi thuong xuyen trong loop)
void checkWiFiConnection();

// ========== AP CONFIG PORTAL ==========
// Bat cong cu cau hinh (Access Point + web portal)
void startConfigPortal();

// Tra ve true neu config portal dang hoat dong
bool isConfigPortalActive();

// Vong lap xu ly cho config portal (goi tu loop khi portal hoat dong)
void handleConfigPortalLoop();

// ========== TIEN ICH XUAT SERIAL KHONG DAU ==========
// Ham loai bo dau tieng Viet (dau sac/hoi/nga/huyen/...(UTF-8)) -> chu thuong chuong ASCII de in len Serial
String removeDiacritics(const String &s);

// In len Serial sau khi da loai bo dau tieng Viet (su dung de hien thi thong diep khong dau)
void SerialPrintVN(const String &s);

#endif // WIFI_MANAGER_H
