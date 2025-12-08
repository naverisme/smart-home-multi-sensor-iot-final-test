#ifndef CONSTANTS_H
#define CONSTANTS_H

/*
 * File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/constants.h
 * Mo ta: Tap tin chua cac hang so toan cuc dung cho ung dung Smart Home.
 * Cau truc file o dau trang:
 *  - Guard bao ve nhieu lan include (#ifndef/#define/#endif)
 *  - Nhom hang so: MA TRANG THAI, PHAM VI GIA TRI CAM BIEN, CAU HINH KET NOI, DUONG DAN HTTP, MUC DO LOG
 *  - Moi hang so duoc comment de ghi ro cong dung
 *
 * Cong dung tung thanh phan (tom tat):
 *  - MA TRANG THAI: Ma tra ve chung cho ham va tac vu (OK, ERROR, TIMEOUT, NOT_FOUND)
 *  - PHAM VI GIA TRI HOP LE CAM BIEN: Gioi han tren/duoi cho cac cam bien (nhiet do, do am, khi, anh sang)
 *  - CAU HINH THU LAI: So lan doc lai cam bien, thoi gian cho ket noi MQTT/WIFI, so lan thu toi da
 *  - DUONG DAN HTTP: Duong dan API va trang web de yeu cau thong tin va cau hinh
 *  - MUC DO LOG: Ten muc do log de hien thi/loc thong diep log
 */

// ========== MA TRANG THAI ==========
// Ma trang thai tra ve cho cac ham va ham xu ly
#define STATUS_OK             0    // Ket qua thanh cong
#define STATUS_ERROR          -1   // Loi chung
#define STATUS_TIMEOUT        -2   // Het thoi gian cho
#define STATUS_NOT_FOUND      -3   // Khong tim thay

// ========== KHOANG GIA TRI HOP LE CAM BIEN ==========
// Gioi han gia tri hop le cho cac cam bien de kiem tra tinh hop le du lieu
#define TEMP_MIN              -40.0   // Nhiet do nho nhat hop le (do C)
#define TEMP_MAX              80.0    // Nhiet do lon nhat hop le (do C)
#define HUMIDITY_MIN          0.0     // Do am nho nhat (%)
#define HUMIDITY_MAX          100.0   // Do am lon nhat (%)
#define GAS_MIN               0       // Gia tri khi nho nhat (don vi cau hinh)
#define GAS_MAX               500     // Gia tri khi lon nhat (don vi cau hinh)
#define LIGHT_MIN             0.0     // Do sang nho nhat
#define LIGHT_MAX             65535.0 // Do sang lon nhat (16-bit sensor)

// ========== CAU HINH THU LAI ==========
// Cau hinh lien quan den thu lap lai va ket noi
#define SENSOR_READ_RETRIES   3      // So lan thu doc cam bien neu that bai
#define MQTT_RECONNECT_DELAY  5000   // Thoi gian doi (ms) truoc khi thu ket noi lai MQTT
#define WIFI_RECONNECT_DELAY  5000   // Thoi gian doi (ms) truoc khi thu ket noi lai WiFi
#define MAX_RECONNECT_ATTEMPTS 10    // So lan thu ket noi toi da truoc khi dung

// ========== DUONG DAN HTTP ==========
// Duong dan API va trang de tiep xuc voi giao dien web hoac client
#define HTTP_PATH_ROOT        "/"            // Trang goc
#define HTTP_PATH_API_LATEST  "/api/latest"  // API tra ve ban ghi moi nhat
#define HTTP_PATH_API_LOG     "/api/log"     // API de gui log moi
#define HTTP_PATH_API_RELAY   "/api/relay"   // API de dieu khien relay
#define HTTP_PATH_API_LOGS    "/api/logs"    // API tra ve danh sach log
#define HTTP_PATH_SETTINGS    "/settings"    // Trang cau hinh
#define HTTP_PATH_SAVE_CONFIG "/save_config" // API luu cau hinh
#define HTTP_PATH_OTA_UPDATE  "/update"      // Duong dan cap nhat OTA

// ========== MUC DO LOG ==========
// Ten muc do log su dung khi ghi log de phan loai thong diep
#define LOG_LEVEL_INFO        "INFO"    // Thong tin thong thuong
#define LOG_LEVEL_WARNING     "WARNING" // Canh bao khong nghiem trong
#define LOG_LEVEL_ERROR       "ERROR"   // Loi can xu ly
#define LOG_LEVEL_DEBUG       "DEBUG"   // Thong diep giai thich chi tiet cho debug

#endif // CONSTANTS_H
