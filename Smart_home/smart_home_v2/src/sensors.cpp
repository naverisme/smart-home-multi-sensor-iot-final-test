/*
  File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/sensors.cpp

  Mo ta va cau truc file (tat ca chu thich viet tieng viet khong dau):
  - Muc dich:
      Chua cac ham khoi tao va doc du lieu tu cac cam bien: DHT22, BH1750, MQ135, PIR.
      Cung nhu cac ham kiem tra, debug va in trang thai cam bien.
  - Cau truc chinh:
      1) INCLUDE HEADERS
         - Import cac file header su dung chung: sensors.h, system_state.h, config.h, constants.h, utils.h, logger.h
      2) CAU HINH MQ135
         - Dinh nghia cac macro lien quan den MQ135: attenuation, ADC calibrated max, ppm range
      3) DOI TUONG CAM BIEN TOAN CUC
         - DHT dht(DHT22_PIN, DHTTYPE);
         - BH1750 lightMeter;
      4) HAM KHOI TAO CAM BIEN: initSensors()
         - Khoi tao DHT22, I2C cho BH1750, PIR pinMode, cau hinh ADC cho MQ135,
           warm-up cho MQ135 va ghi log ket qua.
      5) HAM DOC TAT CA CAM BIEN: readAllSensors()
         - Goi cac ham doc rieng de cap nhat gState.current: temperature, humidity, gasLevel, light, motion, relayState
         - Kiem tra hop le va in debug
      6) HAM DOC DHT22 TEMPERATURE: readDHT22Temperature()
      7) HAM DOC DHT22 HUMIDITY: readDHT22Humidity()
      8) HAM DOC MQ135 GAS: readMQ135Gas()
      9) HAM DOC BH1750 LIGHT: readBH1750Light()
     10) HAM DOC PIR MOTION: readPIRMotion()
     11) HAM KIEM TRA TAT CA CAM BIEN: validateSensorReadings()
     12) HAM DEBUG MQ135 ADC: debugMQ135ADC()
     13) HAM IN TRANG THAI CAM BIEN: printSensorStatus()

  Cach su dung ngan:
  - Goi initSensors() trong setup() de khoi tao tat ca cam bien
  - Goi readAllSensors() theo lich de cap nhat gState
  - Su dung debugMQ135ADC() de kiem tra phan cung neu can
  - Khong thay doi cau hinh ADC neu su dung voltage divider nhu thong so
*/

#include "sensors.h"
#include "system_state.h"
#include "config.h"
#include "constants.h"
#include "utils.h"
#include "logger.h"


// ============ CAU HINH MQ135 ============
#define MQ135_ATTENUATION ADC_11db      // 0-3.3V range
#define MQ135_ADC_CALIBRATED_MAX 1550   // After voltage divider: ~0-2.5V = 0-3100 ADC
#define MQ135_PPM_RANGE 500             // Max ppm to display


// Doi tuong cam bien toan cuc
DHT dht(DHT22_PIN, DHTTYPE);
BH1750 lightMeter;


 // ============ KHOI TAO CAM BIEN ============
void initSensors() {
  Serial.println("[Cam bien] Dang khoi tao cac cam bien...");
  
  // DHT22 - cam bien nhiet do va do am
  dht.begin();
  Serial.println("[Cam bien] DHT22 da duoc khoi tao");
  
  // I2C cho BH1750 - cam bien anh sang
  Wire.begin(I2C_SDA, I2C_SCL);
  
  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
    Serial.println("[Cam bien] BH1750 da duoc khoi tao");
  } else {
    Serial.println("[Cam bien] LOI: Khong tim thay BH1750!");
    addLog(LOG_LEVEL_ERROR, "BH1750 initialization failed");
  }
  
  // PIR - cam bien chuyen dong (ngat vao so)
  pinMode(PIR_PIN, INPUT);
  Serial.println("[Cam bien] PIR da duoc khoi tao");
  
  // =================== KHOI TAO MQ135 ===================
  // MQ135 - cam bien khi (vao analog)
  pinMode(MQ135_PIN, INPUT);
  
  // Cau hinh attenuation cho ADC
  // ADC_0db:   0-1.1V
  // ADC_2_5db: 0-1.5V
  // ADC_6db:   0-2.2V
  // ADC_11db:  0-3.3V   ← DUNG CAI NAY cho MQ135 (sau chia ap)
  analogSetAttenuation(MQ135_ATTENUATION);
  
  Serial.println("[Cam bien] MQ135 da duoc khoi tao");
  Serial.println("[MQ135] ADC Attenuation: 11dB (0-3.3V range)");
  addLog(LOG_LEVEL_INFO, "MQ135 initialized with ADC_11db attenuation");
  
  // MQ135 Warm-up delay (5 minutes) - QUAN TRONG!
  Serial.println("\n[MQ135] ╔════════════════════════════════════╗");
  Serial.println("[MQ135] ║  DANG WARM-UP 1 PHUT, VUI LONG CHO ║");
  Serial.println("[MQ135] ╚════════════════════════════════════╝\n");
  
  unsigned long warmupStart = millis();
  int lastPrintPercent = 0;
  
  while (millis() - warmupStart < 50000) {  //1p
    unsigned long elapsed = millis() - warmupStart;
    int percent = (elapsed * 100) / 300000;
    
    // Blink LED red
    digitalWrite(LED_RED, HIGH);
    delay(300);
    digitalWrite(LED_RED, LOW);
    delay(200);
    
    // Print progress every 10%
    if (percent > lastPrintPercent + 10) {
      Serial.printf("[MQ135] Tien do: %d%% (%lu/300s)\n", percent, elapsed / 1000);
      lastPrintPercent = percent;
    }
  }
  
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH);
  Serial.println("\n[MQ135] ✅ WARM-UP XONG! CAM BIEN SAN SANG.\n");
  addLog(LOG_LEVEL_INFO, "MQ135 warm-up complete, sensor ready");
  
  // ===================================================
  
  addLog(LOG_LEVEL_INFO, "All sensors initialized successfully");
}

  
// ============ DOC TAT CA CAM BIEN ============
void readAllSensors() {
  gState.totalSensorReads++;
  
  // Cap nhat timestamp
  gState.current.timestamp = getUnixTime();
  
  // Doc DHT22 (Nhiet do + Do am)
  gState.current.temperature = readDHT22Temperature();
  gState.current.humidity = readDHT22Humidity();
  
  // Doc MQ135 (Khi)
  gState.current.gasLevel = readMQ135Gas();
  
  // Doc BH1750 (Anh sang)
  gState.current.light = readBH1750Light();
  
  // Doc PIR (Chuyen dong)
  gState.current.motion = readPIRMotion();
  
  // Doc trang thai relay (tu GPIO)
  gState.current.relayState = digitalRead(RELAY_PIN);
  
  // Kiem tra tinh hop le cua cac doc do
  validateSensorReadings();
  
  // Xuat thong tin debug
  Serial.printf("[Cam bien] T:%.1f H:%.1f Khi:%d Sang:%.0f Chuyen dong:%d Relay:%d\n",
                gState.current.temperature,
                gState.current.humidity,
                gState.current.gasLevel,
                gState.current.light,
                gState.current.motion,
                gState.current.relayState);
}


// ============ DHT22 TEMPERATURE ============
float readDHT22Temperature() {
  float temp = dht.readTemperature();
  
  // Thu lai neu NaN
  for (int retry = 0; retry < SENSOR_READ_RETRIES && isnan(temp); retry++) {
    delay(500);
    temp = dht.readTemperature();
  }
  
  // Kiem tra hop le
  if (!isValidTemperature(temp)) {
    gState.sensorErrors++;
    addLog(LOG_LEVEL_WARNING, "DHT22 nhiet do khong hop le, su dung gia tri da luu");
    return gState.lastValidTemp;
  }
  
  // Cap nhat cache
  gState.lastValidTemp = temp;
  gState.current.tempValid = true;
  return temp;
}


// ============ DHT22 HUMIDITY ============
float readDHT22Humidity() {
  float humidity = dht.readHumidity();
  
  // Thu lai neu NaN
  for (int retry = 0; retry < SENSOR_READ_RETRIES && isnan(humidity); retry++) {
    delay(500);
    humidity = dht.readHumidity();
  }
  
  // Kiem tra hop le
  if (!isValidHumidity(humidity)) {
    gState.sensorErrors++;
    addLog(LOG_LEVEL_WARNING, "DHT22 humidity invalid, using cached value");
    return gState.lastValidHumidity;
  }
  
  // Cap nhat cache
  gState.lastValidHumidity = humidity;
  gState.current.humidityValid = true;
  return humidity;
}


// ============ MQ135 GAS - HAM CHINH ============
int readMQ135Gas() {
  // Doc 5 lan lay trung binh (chong nhieu)
  unsigned long sumADC = 0;
  for (int i = 0; i < 5; i++) {
    sumADC += analogRead(MQ135_PIN);
    delayMicroseconds(100);
  }
  int rawADC = sumADC / 5;
  
  // Chuyen ADC dung (0-3100 sau chia ap, khong 0-4095)
  float voltage = rawADC * (3.3 / 4095.0);
  int ppm = map(rawADC, 0, MQ135_ADC_CALIBRATED_MAX, 0, MQ135_PPM_RANGE);
  
  // DEBUG: In ra ADC va ppm moi 20 lan doc
  static unsigned int readCount = 0;
  readCount++;
  
  if (readCount % 20 == 0) {
    Serial.printf("[MQ135 DEBUG] Doc #%u | ADC thuc: %d/4095 | Dien ap: %.2f V | Uoc PPM: %d ppm\n",
                  readCount, rawADC, voltage, ppm);
  }
  
  // Kiem tra hop le (tam thoi khong bat loi)
  gState.current.gasValid = true;
  return ppm;
}


// ============ BH1750 LIGHT ============
float readBH1750Light() {
  float lux = lightMeter.readLightLevel();
  
  // BH1750 tra ve -1 khi loi
  if (lux < 0) {
    gState.sensorErrors++;
    addLog(LOG_LEVEL_WARNING, "BH1750 read error");
    gState.current.lightValid = false;
    return 0;
  }
  
  // Kiem tra hop le
  if (!isValidLightLevel(lux)) {
    gState.sensorErrors++;
    gState.current.lightValid = false;
    return 0;
  }
  
  gState.current.lightValid = true;
  return lux;
}


// ============ PIR MOTION ============
bool readPIRMotion() {
  // PIR xuat HIGH khi phat hien chuyen dong
  return digitalRead(PIR_PIN) == HIGH;
}


// ============ KIEM TRA TAT CA CAM BIEN ============
bool validateSensorReadings() {
  bool allValid = gState.current.tempValid &&
                  gState.current.humidityValid &&
                  gState.current.gasValid &&
                  gState.current.lightValid;
  
  if (!allValid) {
    addLog(LOG_LEVEL_WARNING, "Mot so doc cam bien khong hop le");
  }
  
  return allValid;
}


// ============ HAM DEBUG - KTRA MQ135 ADC ============
void debugMQ135ADC() {
  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║          KIEM TRA MQ135 ADC            ║");
  Serial.println("╚════════════════════════════════════════╝\n");
  
  Serial.println("Doc MQ135 ADC 50 lan...\n");
  Serial.println("Mau#   | Raw ADC | Dien ap  | Uoc PPM");
  Serial.println("-------|---------|----------|--------");
  
  int minADC = 4095, maxADC = 0, sumADC = 0;
  float minV = 3.3, maxV = 0;
  
  for (int i = 0; i < 50; i++) {
    int raw = analogRead(MQ135_PIN);
    float volt = raw * (3.3 / 4095.0);
    int ppm = map(raw, 0, MQ135_ADC_CALIBRATED_MAX, 0, MQ135_PPM_RANGE);
    
    minADC = min(minADC, raw);
    maxADC = max(maxADC, raw);
    sumADC += raw;
    minV = min(minV, volt);
    maxV = max(maxV, volt);
    
    Serial.printf("%6d  | %7d | %.2f V   | %6d\n", i+1, raw, volt, ppm);
    
    delay(200);
  }
  
  float avgADC = sumADC / 50.0;
  float avgV = avgADC * (3.3 / 4095.0);
  
  Serial.println("-------|---------|----------|--------");
  Serial.printf("\nThong ke:\n");
  Serial.printf("  Min ADC: %d (%.2f V)\n", minADC, minV);
  Serial.printf("  Max ADC: %d (%.2f V)\n", maxADC, maxV);
  Serial.printf("  Avg ADC: %.1f (%.2f V)\n", avgADC, avgV);
  Serial.printf("  Pham vi: %d (Max - Min)\n\n", maxADC - minADC);
  
  // Chan doan
  Serial.println("╔═══════════════════════════════════════╗");
  Serial.println("║       CHAN DOAN & GIAI PHAP          ║");
  Serial.println("╚═══════════════════════════════════════╝");
  
  if (maxADC < 100) {
    Serial.println("\n  LOI: ADC doc QUA NHO (<100)");
    Serial.println("     -> Kiem tra: MQ135 VCC co duoc cap 5V?");
    Serial.println("     -> Kiem tra: GPIO4 co ket noi toi dau ra cua voltage divider?");
    Serial.println("     -> Kiem tra: Resistor R1, R2 da duoc lap dung?");
    Serial.println("     -> Kiem tra: Day GND co ket noi chinh xac?");
    Serial.println("     -> Hanh dong: Kiem tra ket noi phan cung!");
    
  } else if (maxADC > 3900) {
    Serial.println("\n  LOI: ADC doc QUA CAO (>3900)");
    Serial.println("     -> Kiem tra: Dien ap o GPIO4 co vuot 3.3V?");
    Serial.println("     -> Kiem tra: Resistor voltage divider dung gia tri?");
    Serial.println("     -> Kiem tra: R2 co ket noi den GND?");
    Serial.println("     -> Hanh dong: Do dien ap GPIO4 bang dong ho van!");
    
  } else if (minADC < 100 && maxADC < 500) {
    Serial.println("\n  CANH BAO: Pham vi ADC RAT NHO (<500)");
    Serial.println("     -> Nguyen nhan: Sensor can them thoi gian warm-up");
    Serial.println("     -> Nguyen nhan: Kieu khong khi rat sach");
    Serial.println("     -> Hanh dong: Cho sensor hoat dong lau hon");
    
  } else if (maxADC >= 500 && maxADC <= 3500) {
    Serial.println("\n  OK: ADC binh thuong!");
    Serial.println("     -> ADC hoat dong chinh xac");
    Serial.println("     -> Tinh toan PPM co the chinh xac");
    Serial.println("     -> Tiep tuc van hanh binh thuong");
    
  } else {
    Serial.println("\n  CANH BAO: Pham vi ADC bat ngo");
    Serial.println("     -> Kiem tra tat ca ket noi phan cung");
  }
  
  Serial.println("\n╚════════════════════════════════════════╝\n");
}


// ============ IN TRANG THAI CAM BIEN ============
void printSensorStatus() {
  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║       TRANG THAI HIEN TAI CAM BIEN     ║");
  Serial.println("╚════════════════════════════════════════╝\n");
  
  Serial.printf("Nhiet do:        %.1f C (Hop le: %s)\n", 
                gState.current.temperature,
                gState.current.tempValid ? "CO" : "KHONG");
  
  Serial.printf("Do am:           %.1f %% (Hop le: %s)\n",
                gState.current.humidity,
                gState.current.humidityValid ? "CO" : "KHONG");
  
  Serial.printf("Muc khi:         %d ppm (Hop le: %s)\n",
                gState.current.gasLevel,
                gState.current.gasValid ? "CO" : "KHONG");
  
  Serial.printf("Anh sang:        %.0f lux (Hop le: %s)\n",
                gState.current.light,
                gState.current.lightValid ? "CO" : "KHONG");
  
  Serial.printf("Chuyen dong:     %s\n",
                gState.current.motion ? "PHAT HIEN" : "KHONG");
  
  Serial.printf("Relay:           %s\n",
                gState.current.relayState ? "BAT" : "TAT");
  
  Serial.printf("Tong so lan doc: %lu\n",
                gState.totalSensorReads);
  
  Serial.printf("Loi cam bien:    %d\n\n",
                gState.sensorErrors);
  
  Serial.println("╚════════════════════════════════════════╝\n");
}
// ============ FORMAT SENSOR DATA AS JSON ============
