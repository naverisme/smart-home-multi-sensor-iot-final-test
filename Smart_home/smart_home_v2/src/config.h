#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ========== DEVICE INFO ==========
#define DEVICE_ID "ESP32_SmartHome_01"
#define FIRMWARE_VERSION "1.0.0"

// ========== PIN DEFINITIONS ==========
#define DHT22_PIN       2   // GPIO2 - DHT22 data pin
#define MQ135_PIN       4   // GPIO4 - ADC1_CH0 (ADC input)
#define RELAY_PIN       5   // GPIO5 - Relay control
#define PIR_PIN        19   // GPIO19 - PIR motion sensor
#define I2C_SDA        21   // GPIO21 - BH1750 SDA
#define I2C_SCL        22   // GPIO22 - BH1750 SCL
#define BUZZER_PIN     25   // GPIO25 - Buzzer PWM
#define LED_RED        26   // GPIO26 - Red LED
#define LED_GREEN      27   // GPIO27 - Green LED

// ========== DHT22 CONFIG ==========
#define DHTTYPE DHT22

// ========== TIMING INTERVALS (milliseconds) ==========
#define SENSOR_READ_INTERVAL      5000    // 5 seconds
#define MQTT_PUBLISH_INTERVAL     5000    // 5 seconds
#define FIREBASE_WRITE_INTERVAL   30000   // 30 seconds
#define WIFI_CHECK_INTERVAL       30000   // 30 seconds
#define BUFFER_SYNC_INTERVAL      60000   // 60 seconds
#define RELAY_TIMEOUT             1800000 // 30 minutes

// ========== THRESHOLD VALUES ==========
#define TEMP_THRESHOLD_ON    30.0    // °C - Turn ON relay
#define TEMP_THRESHOLD_OFF   25.0    // °C - Turn OFF relay
#define HUMIDITY_THRESHOLD   80.0    // % - Alert threshold
#define GAS_THRESHOLD        100     // ppm - Alert threshold
#define LIGHT_THRESHOLD_OFF  500     // lux - Turn OFF if bright enough

// ========== TELEGRAM CONFIG ==========
#define TELEGRAM_ALERT_COOLDOWN  300000  // 5 minutes between alerts

// ========== WIFI CONFIG (will be loaded from config.json) ==========
// These are fallback values if config.json doesn't exist
#define DEFAULT_WIFI_SSID     "9C456"
#define DEFAULT_WIFI_PASS     "0979628028"
#define DEFAULT_AP_SSID       "user_2"
#define DEFAULT_AP_PASS       "1"

// ========== MQTT CONFIG (will be loaded from config.json) ==========
#define DEFAULT_MQTT_SERVER   "d18c5dd25e7a4986abf418059d679cc2.s1.eu.hivemq.cloud"
#define DEFAULT_MQTT_PORT     8883  // TLS port
#define DEFAULT_MQTT_USER     "user_2"
#define DEFAULT_MQTT_PASS     "Nguyenanhvu22052005"
#define DEFAULT_MQTT_CLIENT_ID DEVICE_ID

// MQTT Topics
#define MQTT_TOPIC_SENSORS    "home/sensors/data"
#define MQTT_TOPIC_RELAY_STATUS "home/relay/status"
#define MQTT_TOPIC_RELAY_CTRL "home/relay/control"
#define MQTT_TOPIC_ALERT      "home/alert/gas"
#define MQTT_TOPIC_CONFIG     "home/config/threshold/temp"

// ========== FIREBASE CONFIG (will be loaded from config.json) ==========
#define DEFAULT_FIREBASE_URL  "https://smart-home-multi-sensor-v1-default-rtdb.asia-southeast1.firebasedatabase.app"
#define DEFAULT_FIREBASE_AUTH "jyAjPY4fxYMGVrY7sNuZCkmL7l97I4TnHQYw5xP1"

// ========== TELEGRAM CONFIG (will be loaded from config.json) ==========
#define DEFAULT_TELEGRAM_TOKEN "8528664750:AAHvYEafzZCpceXjdnVg_WTsGjntOH5JtCY"
#define DEFAULT_TELEGRAM_CHAT  "5951161141"

// ========== HTTP AUTH ==========
#define DEFAULT_HTTP_USER     "user_2"
#define DEFAULT_HTTP_PASS     "1"

// ========== BUFFER CONFIG ==========
#define BUFFER_FILE_PATH      "/buffer.jsonl"
#define MAX_BUFFER_SIZE       1048576  // 1MB

// ========== LOGGER CONFIG ==========
#define MAX_LOG_ENTRIES       50
#define LOG_FILE_PATH         "/system.log"

#endif // CONFIG_H
