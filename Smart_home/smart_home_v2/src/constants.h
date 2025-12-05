#ifndef CONSTANTS_H
#define CONSTANTS_H

// ========== MA TRANG THAI ==========
#define STATUS_OK             0
#define STATUS_ERROR          -1
#define STATUS_TIMEOUT        -2
#define STATUS_NOT_FOUND      -3

// ========== KHOANG GIA TRI HOP LE CAM BIEN ==========
#define TEMP_MIN              -40.0
#define TEMP_MAX              80.0
#define HUMIDITY_MIN          0.0
#define HUMIDITY_MAX          100.0
#define GAS_MIN               0
#define GAS_MAX               500
#define LIGHT_MIN             0.0
#define LIGHT_MAX             65535.0

// ========== CAU HINH THU LAI ==========
#define SENSOR_READ_RETRIES   3
#define MQTT_RECONNECT_DELAY  5000
#define WIFI_RECONNECT_DELAY  5000
#define MAX_RECONNECT_ATTEMPTS 10

// ========== DUONG DAN HTTP ==========
#define HTTP_PATH_ROOT        "/"
#define HTTP_PATH_API_LATEST  "/api/latest"
#define HTTP_PATH_API_LOG     "/api/log"
#define HTTP_PATH_API_RELAY   "/api/relay"
#define HTTP_PATH_API_LOGS    "/api/logs"
#define HTTP_PATH_SETTINGS    "/settings"
#define HTTP_PATH_SAVE_CONFIG "/save_config"
#define HTTP_PATH_OTA_UPDATE  "/update"

// ========== MUC DO LOG ==========
#define LOG_LEVEL_INFO        "INFO"
#define LOG_LEVEL_WARNING     "WARNING"
#define LOG_LEVEL_ERROR       "ERROR"
#define LOG_LEVEL_DEBUG       "DEBUG"

#endif // CONSTANTS_H
