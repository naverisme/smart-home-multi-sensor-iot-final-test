#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <Arduino.h>

// ========== QUAN LY TOKEN ==========
// Ham khoi tao, tao va kiem tra token
void initTokens();                // khoi tao cau truc luu token
String generateToken();           // tao token moi
void storeToken(String token, String username); // luu token voi username
bool validateToken(String token); // kiem tra token hop le
String getAuthToken();            // lay token hien tai tu header/EEPROM
void removeToken(String token);   // xoa token

// ========== XAC THUC ==========
// Xac thuc Basic HTTP
bool authenticateBasic();         // kiem tra Basic Auth

// ========== XU LY REQUEST ==========
// Cac ham xu ly duong dan HTTP
void handleRoot();                // trang goc
void handleAPILogin();            // API dang nhap
void handleAPILogout();           // API dang xuat
void handleAPIStatus();           // API trang thai
void handleAPILatest();           // API du lieu moi nhat
void handleAPILog();              // API ghi log
void handleAPIRelay();            // API dieu khien relay
void handleAPILogs();             // API danh sach logs
void handleSettings();            // trang cau hinh
void handleSaveConfig();          // luu cau hinh
void handleCSS();                 // tra ve CSS
void handleJS();                  // tra ve JS
void handleNotFound();            // 404 - khong tim thay

// ========== CHUC NANG HTTP SERVER ==========
// Khoi tao va xu ly client
void initHTTPServer();            // khoi tao server
void handleHTTPClient();          // xu ly client moi

#endif // HTTP_SERVER_H
