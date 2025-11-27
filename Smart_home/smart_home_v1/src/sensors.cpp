#include <Arduino.h>
#include <DHT.h>
#include <BH1750.h>
#include <Wire.h>
#include "config.h"
#include "sensors.h"

// Dinh nghia cam bien DHT22
DHT dht(DHT_PIN, DHT_TYPE);
BH1750 lightMeter;
SensorData current_readings;

void sensors_init()
{
    Serial.println("[SENSORS] KHOI TAO CAM BIEN...");
    // Khoi tao cam bien BH1750
    Wire.begin(SDA_PIN, SCL_PIN);
    Serial.println("[SENSORS] CAM BIEN KHOI TAO XONG.");
    // Khoi tao cam bien DHT22
    dht.begin();
    Serial.println("[SENSORS] CAM BIEN DHT22 KHOI TAO XONG.");

    pinMode(PIR_PIN, INPUT);
    Serial.println("[SENSORS] CAM BIEN PIR KHOI TAO XONG.");

    Serial.println("[SENSORS] DA KHOI TAO TAT CA CAM BIEN.");
    // Khoi tao cac gia tri ban dau
}

void read_dht22(){
    float temp = dht.readTemperature();
    float humidity = dht.readHumidity();
    if (isnan(temp) || isnan(humidity)) {
        Serial.println("[DHT22] Loi khi doc du lieu tu cam bien DHT22!");
        current_readings.temperature = 0;
        current_readings.humidity = 0;
        return;
    }

    current_readings.temperature = temp;
    current_readings.humidity = humidity;
    Serial.printf("[DHT22] Nhiet do: %.2f C, Do am: %.2f %%\n", temp, humidity);
}

void read_mq135(){

    // lay 10 lan doc de lay gia tri trung binh
    int adc_sum = 0;
    for (int i = 0; i <10; i++){
        adc_sum += analogRead(MQ135_PIN);
        delay(SENSOR_READ_DELAY);
    }

    // tinh trung binh
    int adc_value = adc_sum / MQ135_SAMPLES;
    float gas_ppm = (adc_value / 4095.0) * 500.0; // Chuyen doi sang ppm (gia tri tuong doi)
    current_readings.gas_Level = (int)gas_ppm;

    Serial.printf("[MQ135] Muc do khi gas: %d ppm\n", current_readings.gas_Level);
}

void read_bh1750(){
    float lux = lightMeter.readLightLevel();
    if (lux < 0) {
        Serial.println("[BH1750] Loi khi doc du lieu tu cam bien BH1750!");
        current_readings.light_lux = 0;
        return;
    }
    current_readings.light_lux = lux;
    Serial.printf("[BH1750] Do sang: %.2f lux\n", lux);
}

void read_pir(){
    int pir_state = digitalRead(PIR_PIN);
    current_readings.motion_detected = (pir_state == HIGH);
    Serial.printf("[PIR] Phat hien chuyen dong: %s\n", current_readings.motion_detected ? "CO" : "KHONG");
}

void read_ldr(){
    int adc_value = analogRead(LDR_PIN);
    float lux = (adc_value / 4095.0) * 1000.0; // Chuyen doi sang lux (gia tri tuong doi)
    current_readings.light_lux = lux;   
    Serial.printf("[LDR] Do sang: %.2f lux\n", current_readings.light_lux);
}

void read_all_sensors(){
    Serial.println("[SENSORS] DOC TAT CA CAM BIEN...");
    read_dht22();
    read_mq135();
    read_bh1750();
    read_pir();
    read_ldr();
    current_readings.timestamp = millis();
    Serial.println("[SENSORS] DA DOC XONG TAT CA CAM BIEN.");
}