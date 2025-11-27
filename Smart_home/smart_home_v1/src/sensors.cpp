#include "sensor.h"
#include "config.h"

DHT dht(PIN_DHT22, DHT22);
BH1750 lightMeter;

float lastTemp = 25.0;
float lastHumidity = 60.0;
int lastGasLevel = 50;
unsigned long lastSensorReadTime = 0;

// khoi tao cb

void initSensors() {
    // khoi tao dht22
    dht.begin();
    delay(2000);
    // khoi tao bh1750
    Wire.begin(PIN_BH1750_SDA, PIN_BH1750_SCL);
    delay(100);
    if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
        Serial.println("[OK] BH1750 da khoi tao thanh cong");
    } else {
        Serial.println("[Error] loi khoi tao BH1750");
    }

    // khoi tao pin hc-sr501
    pinMode(PIN_HC_SR501, INPUT);
    delay(1000);
    Serial.println("[OK] hc-sr501 da khoi tao thanh cong");

    // ldr
    pinMode(PIN_LDR, INPUT);
    analogSetAttenuation(ADC_11db);
    serial.println("[OK] LDR da khoi tao thanh cong");

    //mq-135
    serial.println("[OK] MQ-135 da khoi tao thanh cong");
}


    // doc nhiet do do am
// -- nhiet do---
    float readDHT22Temp(){
        float temp = dht.readTemperature();
        if (isnan(temp)) {
            Serial.println("[Error] Doc nhiet do DHT22 that bai, su dung gia tri cu: " + String(lastTemp));
            return lastTemp;
        }
            lastTemp = temp;
            return temp;
    }
// -- do am---
    float readDHT22Humidity(){
        float humid = dht.readHumidity();
        if (isnan(humid)) {
            Serial.println("[Error] Doc do am DHT22 that bai, su dung gia tri cu: " + String(lastHumidity));
            return lastHumidity;
        }
            lastHumidity = humid;
            return humid;
    }

// doc mq-135
int readMQ135Gas() {
    int rawADC = analogRead(PIN_MQ135);
    // chia ap sang 3.3V
    float voltage = (rawADC / 4095.0) * 3.3;
    // chuyen vol sang ppm
    float ppm = 116.602 * pow(voltage / 3.3, -2.769);

// gioi han cua ppm
    if (ppm < 0) ppm = 0;
    if (ppm > 500) ppm = 500;

    lastGasLevel = (int)ppm;
    return (int) ppm;
}

// doc bh1750
int readBH1750Light() {
    uint16_t lux = lightMeter.readLightLevel();
    if (lux == 0){
        Serial.println("[Error] Doc muc sang BH1750 that bai, tra ve 0");
        return 0;
    }
    return lux;
}


// doc hc-sr501
bool readHCSR501Motion() {
    // high = co chuyen dong
    // low = khong co chuyen dong
    int state = digitalRead(PIN_HC_SR501);
    return (state == HIGH);
}

// doc ldr
int readLDRAnalog() {
    // lay trung binh 10 mau
    int sum = 0;
    for (int i = 0; i < 10; i++) {
        sum += analogRead(PIN_LDR);
        delayMicroseconds(100);
    }
    int average = sum / 10;
    return average;
}

// doc tat ca cam bien
void readALlSensors(sensorReadings &readings) {
 // kiem tra timer 
    unsigned long now = millis();
    if (now - lastSensorReadTime < SENSOR_READ_INTERVAL_MS) {
        return; // chua den thoi gian doc cam bien
    }
    lastSensorReadTime = now;
    
    serial.println("Doc tat ca cam bien...");

    // doc tung cam bien
    readings.temperature = readDHT22Temp();
    readings.humidity = readDHT22Humidity();
    readings.gasLevel = readMQ135Gas();
    readings.lightLevel = readBH1750Light();
    readings.motionDetected = readHCSR501Motion();
    readings.ldrValue = readLDRAnalog();
    readings.timestamp = now;

    // validate du lieu cam bien
    validataSensorData(readings);
    serial.println("Doc cam bien xong.");

    serial.println("Nhiet do: " + String(readings.temperature) + " C");
    serial.println("Do am: " + String(readings.humidity) + " %");
    serial.println("Muc gas: " + String(readings.gasLevel) + " ppm");
    serial.println("Muc sang: " + String(readings.lightLevel) + " lux");
    serial.println("Chuyen dong: " + String(readings.motionDetected ? "Co" : "Khong"));
    serial.println("Gia tri LDR: " + String(readings.ldrValue));
}
// validate du lieu cam bien
void validataSensorData(sensorReadings &readings) {
    // gioi han nhiet do
    if (readings.temperature < -40.0 || readings.temperature > 80.0) {
        Serial.println("[Warning] Gia tri nhiet do khong hop le: " + String(readings.temperature) + " C. Su dung gia tri cu: " + String(lastTemp));
        readings.temperature = lastTemp;
    } else {
        lastTemp = readings.temperature;
    }

    // gioi han do am
    if (readings.humidity < 0.0 || readings.humidity > 100.0) {
        Serial.println("[Warning] Gia tri do am khong hop le: " + String(readings.humidity) + " %. Su dung gia tri cu: " + String(lastHumidity));
        readings.humidity = lastHumidity;
    } else {
        lastHumidity = readings.humidity;
    }

    // gioi han muc gas
    if (readings.gasLevel < 0 || readings.gasLevel > 500) {
        Serial.println("[Warning] Gia tri muc gas khong hop le: " + String(readings.gasLevel) + " ppm. Su dung gia tri cu: " + String(lastGasLevel));
        readings.gasLevel = lastGasLevel;
    } else {
        lastGasLevel = readings.gasLevel;
    }
}