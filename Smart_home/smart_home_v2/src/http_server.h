#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <Arduino.h>

// ========== QUAN LY TOKEN ==========
// Ham khoi tao, tao va kiem tra token
void initTokens();                // khoi tao cau truc luu token
String generateToken();           // tao token moi
/**
 *
 * @brief Luu token xac thuc lien quan den mot username
 *
 * Mo ta:
 * - Ham nay luu mot token (chuoi) tuong ung voi mot username de su dung cho viec xac thuc/
 * - Token va username duoc truyen vao dang String (Arduino String) va duoc luu boi ham.
 * - Ham khong tra ve gia tri; thuc hien thao tac luu (co the la EEPROM, SPIFFS hoac bo nho tam).
 *
 * Tham so:
 * - token:    token xac thuc hoac khoa phien can duoc luu
 * - username: ten nguoi dung ma token duoc lien ket voi no
 *
 * Kieu tra ve:
 * - void: khong tra ve gia tri
 *
 * Luu y:
 * - Can xu ly an toan khi luu token (ma hoa, han che truy cap va thoi han hop le)
 */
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
