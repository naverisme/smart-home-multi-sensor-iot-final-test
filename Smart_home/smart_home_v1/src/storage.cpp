#include <Arduino.h>
#include <SPIFFS.h>
#include "config.h"
#include "sensors.h"
#include "storage.h"

// Ham khoi tao he thong luu tru
void storage_init()
{
    Serial.println("[STORAGE] KHOI TAO HE THONG SPIFFS...");
    if (!SPIFFS.begin(true)) {
        Serial.println("[STORAGE] Loi khi khoi tao SPIFFS!");
        return;
    }
    Serial.println("[STORAGE] SPIFFS KHOI TAO THANH CONG.");

    File file = SPIFFS.open(SENSOR_LOG_FILE, "r");
    if (file){
        size_t file_size = file.size();
        file.close();
        if(file_size >= SPIFFS_MAX_LOG_SIZE){
            Serial.println("[STORAGE] XOA FILE LOG CU DE GIAI PHONG BO NHO.");
            SPIFFS.remove(SENSOR_LOG_FILE);
        }
    }
}

void save_to_spiffs(SensorData data)
{
    File file = SPIFFS.open(SENSOR_LOG_FILE, "r");
    if (file) {
        size_t file_size = file.size();
        file.close();
    
    // Nếu vượt 1MB, xoá và tạo file mới
        if (file_size > SPIFFS_MAX_LOG_SIZE) {
        Serial.println("[STORAGE] ⚠️  File quá lớn - Xoá cũ!");
        SPIFFS.remove(SENSOR_LOG_FILE);
        }
    }
    if (!file) {
        Serial.println("[STORAGE] Tao file log moi.");
        file = SPIFFS.open(SENSOR_LOG_FILE, "w");
        file.println("Timestamp,Temperature,Humidity,GasLevel,LightLux,MotionDetected,RelayState");
        file.close();
    } else {
        file.close();
    }
    file = SPIFFS.open(SENSOR_LOG_FILE, "a");
    if (!file) {
        Serial.println("[STORAGE] Loi khi mo file log de ghi!");
        return;
    }
    String log_entry = String(data.timestamp) + "," +
                       String(data.temperature) + "," +
                       String(data.humidity) + "," +
                       String(data.gas_Level) + "," +
                       String(data.light_lux) + "," +
                       String(data.motion_detected ? 1 : 0) + "," +
                       String(data.relay_state ? 1 : 0);
    file.println(log_entry);
    file.close();
    Serial.println("[STORAGE] Da luu du lieu cam bien vao SPIFFS:");
    Serial.println(log_entry);

}