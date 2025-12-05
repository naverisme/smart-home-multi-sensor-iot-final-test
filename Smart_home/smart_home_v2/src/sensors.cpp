#include "sensors.h"
#include "system_state.h"
#include "config.h"
#include "constants.h"
#include "utils.h"
#include "logger.h"


// ============ MQ135 CONFIGURATION ============
#define MQ135_ATTENUATION ADC_11db      // 0-3.3V range
#define MQ135_ADC_CALIBRATED_MAX 3100   // After voltage divider: ~0-2.5V = 0-3100 ADC
#define MQ135_PPM_RANGE 500             // Max ppm to display


// Doi tuong cam bien toan cuc
DHT dht(DHT22_PIN, DHTTYPE);
BH1750 lightMeter;


// ============ INIT SENSORS ============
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
  
  // =================== MQ135 INIT ===================
  // MQ135 - cam bien khi (vao analog)
  pinMode(MQ135_PIN, INPUT);
  
  // ✅ FIX #1: Cau hinh attenuation cho ADC
  // ADC_0db:   0-1.1V   (cho dien ap thap, nhay cam cao)
  // ADC_2_5db: 0-1.5V
  // ADC_6db:   0-2.2V
  // ADC_11db:  0-3.3V   ← DUNG CAI NAY cho MQ135 (sau chia ap)
  analogSetAttenuation(MQ135_ATTENUATION);
  
  Serial.println("[Cam bien] MQ135 da duoc khoi tao");
  Serial.println("[MQ135] ADC Attenuation: 11dB (0-3.3V range)");
  addLog(LOG_LEVEL_INFO, "MQ135 initialized with ADC_11db attenuation");
  
  // MQ135 Warm-up delay (5 minutes) - CRITICAL!
  Serial.println("\n[MQ135] ╔════════════════════════════════════╗");
  Serial.println("[MQ135] ║  DANG WARM-UP 1 PHUT, PLEASE WAIT ║");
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
      Serial.printf("[MQ135] Progress: %d%% (%lu/300 seconds)\n", percent, elapsed / 1000);
      lastPrintPercent = percent;
    }
  }
  
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH);
  Serial.println("\n[MQ135] ✅ WARM-UP XONG! Sensor san sang.\n");
  addLog(LOG_LEVEL_INFO, "MQ135 warm-up complete, sensor ready");
  
  // ===================================================
  
  addLog(LOG_LEVEL_INFO, "All sensors initialized successfully");
}


// ============ READ ALL SENSORS ============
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
    addLog(LOG_LEVEL_WARNING, "DHT22 temp invalid, using cached value");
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


// ============ MQ135 GAS - MAIN FUNCTION ============
// ✅ FIXED VERSION
int readMQ135Gas() {
  // ✅ FIX #3: Doc 5 lan lay trung binh (chong nhieu)
  unsigned long sumADC = 0;
  for (int i = 0; i < 5; i++) {
    sumADC += analogRead(MQ135_PIN);
    delayMicroseconds(100);
  }
  int rawADC = sumADC / 5;
  
  // ✅ FIX #2: Chuyen ADC dung (0-3100 sau chia ap, khong 0-4095)
  // After voltage divider (R1=10k, R2=10k):
  // Input: 0-5V → Output: 0-2.5V → ADC reads: 0-3100 (not 4095)
  float voltage = rawADC * (3.3 / 4095.0);
  int ppm = map(rawADC, 0, MQ135_ADC_CALIBRATED_MAX, 0, MQ135_PPM_RANGE);
  
  // ✅ DEBUG: In ra ADC va ppm moi 20 lan doc
  static unsigned int readCount = 0;
  readCount++;
  
  if (readCount % 20 == 0) {
    Serial.printf("[MQ135 DEBUG] Read #%u | Raw ADC: %d/4095 | Voltage: %.2f V | Estimated PPM: %d ppm\n",
                  readCount, rawADC, voltage, ppm);
  }
  
  // Kiem tra hop le
  if (!isValidGasLevel(ppm)) {
    gState.sensorErrors++;
    addLog(LOG_LEVEL_WARNING, String("MQ135 reading out of range: ") + String(ppm) + " ppm");
    gState.current.gasValid = false;
    
    // ✅ DEBUG: In loi chi tiet
    Serial.printf("[MQ135 ERROR] Invalid reading: ADC=%d, PPM=%d\n", rawADC, ppm);
    
    return 0;
  }
  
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


// ============ VALIDATE ALL SENSORS ============
bool validateSensorReadings() {
  bool allValid = gState.current.tempValid &&
                  gState.current.humidityValid &&
                  gState.current.gasValid &&
                  gState.current.lightValid;
  
  if (!allValid) {
    addLog(LOG_LEVEL_WARNING, "Some sensor readings invalid");
  }
  
  return allValid;
}


// ============ DEBUG FUNCTION - TEST MQ135 ADC ============
// Goi ham nay tu setup() hoac qua HTTP API de test
void debugMQ135ADC() {
  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║          MQ135 ADC DEBUG TEST          ║");
  Serial.println("╚════════════════════════════════════════╝\n");
  
  Serial.println("Reading MQ135 ADC 50 times...\n");
  Serial.println("Sample# | Raw ADC | Voltage | Est PPM");
  Serial.println("--------|---------|---------|--------");
  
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
    
    Serial.printf("%6d  | %7d | %.2f V  | %6d\n", i+1, raw, volt, ppm);
    
    delay(200);
  }
  
  float avgADC = sumADC / 50.0;
  float avgV = avgADC * (3.3 / 4095.0);
  
  Serial.println("--------|---------|---------|--------");
  Serial.printf("\nStatistics:\n");
  Serial.printf("  Min ADC: %d (%.2f V)\n", minADC, minV);
  Serial.printf("  Max ADC: %d (%.2f V)\n", maxADC, maxV);
  Serial.printf("  Avg ADC: %.1f (%.2f V)\n", avgADC, avgV);
  Serial.printf("  Range: %d (Max - Min)\n\n", maxADC - minADC);
  
  // Diagnosis
  Serial.println("╔═══════════════════════════════════════╗");
  Serial.println("║         DIAGNOSIS & SOLUTIONS        ║");
  Serial.println("╚═══════════════════════════════════════╝");
  
  if (maxADC < 100) {
    Serial.println("\n  ❌ PROBLEM: ADC reading TOO LOW (<100)");
    Serial.println("     → Check 1: MQ135 VCC pin connected to 5V?");
    Serial.println("     → Check 2: GPIO4 pin connected to voltage divider output?");
    Serial.println("     → Check 3: Voltage divider resistors installed (R1, R2)?");
    Serial.println("     → Check 4: GND wire connected properly?");
    Serial.println("     → Action: Verify hardware connections first!");
    
  } else if (maxADC > 3900) {
    Serial.println("\n  ❌ PROBLEM: ADC reading TOO HIGH (>3900)");
    Serial.println("     → Check 1: Voltage at GPIO4 exceeds 3.3V?");
    Serial.println("     → Check 2: Voltage divider resistors correct? (both 10k?)");
    Serial.println("     → Check 3: Is resistor R2 properly connected to GND?");
    Serial.println("     → Action: Measure GPIO4 voltage with multimeter!");
    
  } else if (minADC < 100 && maxADC < 500) {
    Serial.println("\n  ⚠️  WARNING: ADC range VERY SMALL (<500)");
    Serial.println("     → Possible cause: Sensor needs more warm-up time");
    Serial.println("     → Possible cause: Environmental air quality very low");
    Serial.println("     → Action: Wait longer for sensor to stabilize");
    
  } else if (maxADC >= 500 && maxADC <= 3500) {
    Serial.println("\n  ✅ GOOD: ADC reading looks NORMAL!");
    Serial.println("     → ADC is working correctly");
    Serial.println("     → PPM calculation should be accurate");
    Serial.println("     → You can proceed with normal operation");
    
  } else {
    Serial.println("\n  ⚠️  WARNING: Unexpected ADC range");
    Serial.println("     → Please check all hardware connections");
  }
  
  Serial.println("\n╚════════════════════════════════════════╝\n");
}


// ============ PRINT SENSOR STATUS ============
void printSensorStatus() {
  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║       CURRENT SENSOR STATUS           ║");
  Serial.println("╚════════════════════════════════════════╝\n");
  
  Serial.printf("Temperature:     %.1f°C (Valid: %s)\n", 
                gState.current.temperature,
                gState.current.tempValid ? "YES" : "NO");
  
  Serial.printf("Humidity:        %.1f%% (Valid: %s)\n",
                gState.current.humidity,
                gState.current.humidityValid ? "YES" : "NO");
  
  Serial.printf("Gas Level:       %d ppm (Valid: %s)\n",
                gState.current.gasLevel,
                gState.current.gasValid ? "YES" : "NO");
  
  Serial.printf("Light:           %.0f lux (Valid: %s)\n",
                gState.current.light,
                gState.current.lightValid ? "YES" : "NO");
  
  Serial.printf("Motion:          %s\n",
                gState.current.motion ? "DETECTED" : "NONE");
  
  Serial.printf("Relay:           %s\n",
                gState.current.relayState ? "ON" : "OFF");
  
  Serial.printf("Total Reads:     %lu\n",
                gState.totalSensorReads);
  
  Serial.printf("Sensor Errors:   %d\n\n",
                gState.sensorErrors);
  
  Serial.println("╚════════════════════════════════════════╝\n");
}
// ============ FORMAT SENSOR DATA AS JSON ============