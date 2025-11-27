#ifndef CONFIG_H
#define CONFIG_H

// CAU HINH PIN

#define SDA_PIN 21
#define SCL_PIN 22

#define DHT_PIN 2
#define DHT_TYPE DHT22

#define MQ135_PIN 4
#define LDR_PIN 34

#define PIR_PIN 19
#define RELAY_PIN 5

#define LED_RED_PIN 26
#define LED_GREEN_PIN 27
#define BUZZER_PIN 25

#define SERIAL_BAUD 115200
// CAU HINH WIFI (KHI CHUA CONFIG QUA WEB)
const char* DEFAULT_SSID = "YourSSID";
const char* DEFAULT_PASSWORD = "YourPassword";
// WIFI TU SPIFFS
extern String RUNTIME_SSID;
extern String RUNTIME_PASSWORD;

// CAU HINH MQTT
const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
const char* MQTT_CLIENT_ID = "ESP32_Client";

const char* MQTT_TOPIC_SENSORS = "home/sensors/data";
const char* MQTT_TOPIC_RELAY = "home/relay/control";
const char* MQTT_TOPIC_ALERTS_GAS = "home/alerts/gas";

// CAU HINH TELEGRAM
const char* TELEGRAM_TOKEN = "YourTelegramBotToken";
const char* TELEGRAM_CHAT_ID = "YourChatID";
const unsigned long TELEGRAM_RATE_LIMIT = 60000; // 1 phut


// WEB SERVER
#define WEB_SERVER_PORT 80
const char* WEB_USERNAME = "admin";
const char* WEB_PASSWORD = "admin123";

// TIMING
#define SENSOR_READ_INTERVAL 5000       // Doc cam bien moi 5 giay
#define MQTT_PUBLISH_INTERVAL 5000      // Gui du lieu len MQTT moi 5 giay
#define RELAY_MAX_ON_TIME 1800000 // Thoi gian toi da relay bat (30 phut)

// CAU HINH NGUONG CANH BAO
#define GAS_ALERT_THRESHOLD 100.0
#define LIGHT_DAY_THRESHOLD 500.0
#define TEMP_THRESHOLD 30.0
#define LIGHT_NIGHT_THRESHOLD 50.0


#define SPIFFS_MAX_LOG_SIZE 1048576 // 1MB
#define SENSOR_LOG_FILE "/sensor_log.CSV"
#define WIFI_CONFIG_FILE "/wifi_config.txt"


#define MQ135_SAMPLES 10
#define SENSOR_READ_DELAY 10 // ms giua cac lan doc cam bien

#endif // CONFIG_H
