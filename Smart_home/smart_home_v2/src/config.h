#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ========== THONG TIN THIET BI ==========
#define DEVICE_ID "ESP32_SmartHome_01"
#define FIRMWARE_VERSION "1.0.0"

// ========== DINH NGHIA CHAN ==========
#define DHT22_PIN       2   // GPIO2 - chan data DHT22
#define MQ135_PIN       4   // GPIO4 - kenh ADC1_CH0 (nguon ADC)
#define RELAY_PIN       5   // GPIO5 - dieu khien relay
#define PIR_PIN        19   // GPIO19 - cam bien chuyen dong PIR
#define I2C_SDA        21   // GPIO21 - BH1750 SDA chan analog
#define I2C_SCL        22   // GPIO22 - BH1750 SCL chan clock
#define BUZZER_PIN     25   // GPIO25 - buzzer PWM
#define LED_RED        26   // GPIO26 - LED do
#define LED_GREEN      27   // GPIO27 - LED xanh

#define DHTTYPE DHT22

// ========== CAU HINH DHT22 ==========
#define DHTTYPE DHT22

// ========== KHOANG THOI GIAN (ms) ==========
#define SENSOR_READ_INTERVAL      5000    // 5 giay
#define MQTT_PUBLISH_INTERVAL     5000    // 5 giay
#define FIREBASE_WRITE_INTERVAL   30000   // 30 giay
#define WIFI_CHECK_INTERVAL       30000   // 30 giay
#define BUFFER_SYNC_INTERVAL      60000   // 60 giay
#define RELAY_TIMEOUT             1800000 // 30 phut

// ========== NGUONG ==========
#define TEMP_THRESHOLD_ON    30.0    // do C - bat relay
#define TEMP_THRESHOLD_OFF   25.0    // do C - tat relay
#define HUMIDITY_THRESHOLD   80.0    // phan tram - nguong canh bao
#define GAS_THRESHOLD        100     // ppm - nguong canh bao
#define LIGHT_THRESHOLD_OFF  500     // lux - tat neu du sang

// ========== CAU HINH TELEGRAM ==========
#define TELEGRAM_ALERT_COOLDOWN  300000  // 5 phut giua cac canh bao

// ========== CAU HINH WIFI (doc tu config.json) ==========
// Gia tri du phong neu khong co config.json
#define DEFAULT_WIFI_SSID     "9C456"
#define DEFAULT_WIFI_PASS     "0979628028"
#define DEFAULT_AP_SSID       "user_2"
#define DEFAULT_AP_PASS       "nguyenanhvu"

// ========== CAU HINH MQTT (doc tu config.json) ==========
#define DEFAULT_MQTT_SERVER   "d18c5dd25e7a4986abf418059d679cc2.s1.eu.hivemq.cloud"
#define DEFAULT_MQTT_PORT     8883  // cong TLS
#define DEFAULT_MQTT_USER     "user_2"
#define DEFAULT_MQTT_PASS     "Nguyenanhvu22052005"
#define DEFAULT_MQTT_CLIENT_ID DEVICE_ID

// Chu de MQTT
#define MQTT_TOPIC_SENSORS    "home/sensors/data"
#define MQTT_TOPIC_RELAY_STATUS "home/relay/status"
#define MQTT_TOPIC_RELAY_CTRL "home/relay/control"
#define MQTT_TOPIC_ALERT      "home/alert/gas"
#define MQTT_TOPIC_CONFIG     "home/config/threshold/temp"

// ========== CAU HINH FIREBASE (doc tu config.json) ==========
#define DEFAULT_FIREBASE_URL  "https://smart-home-multi-sensor-v1-default-rtdb.asia-southeast1.firebasedatabase.app"
#define DEFAULT_FIREBASE_AUTH "jyAjPY4fxYMGVrY7sNuZCkmL7l97I4TnHQYw5xP1"

// ========== CAU HINH TELEGRAM (doc tu config.json) ==========
#define DEFAULT_TELEGRAM_TOKEN "8528664750:AAHvYEafzZCpceXjdnVg_WTsGjntOH5JtCY"
#define DEFAULT_TELEGRAM_CHAT  "5951161141"

// ========== XAC THUC HTTP ==========
#define DEFAULT_HTTP_USER     "user_2"
#define DEFAULT_HTTP_PASS     "nguyenanhvu"

// ========== CAU HINH BO NHO DEM ==========
#define BUFFER_FILE_PATH      "/buffer.jsonl"
#define MAX_BUFFER_SIZE       1048576  // 1MB

// ========== CAU HINH LOGGER ==========
#define MAX_LOG_ENTRIES       50
#define LOG_FILE_PATH         "/system.log"

#endif // CONFIG_H
