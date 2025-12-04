#include "sensors.h"
#include "system_state.h"
#include "config.h"
#include "constants.h"
#include "utils.h"
#include "logger.h"

// Global sensor objects
DHT dht(DHT22_PIN, DHTTYPE);
BH1750 lightMeter;

void initSensors() {
  Serial.println("[Sensors] Initializing sensors...");
  
  // DHT22
  dht.begin();
  Serial.println("[Sensors] DHT22 initialized");
  
  // I2C for BH1750
  Wire.begin(I2C_SDA, I2C_SCL);
  
  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
    Serial.println("[Sensors] BH1750 initialized");
  } else {
    Serial.println("[Sensors] ERROR: BH1750 not found!");
    addLog(LOG_LEVEL_ERROR, "BH1750 initialization failed");
  }
  
  // PIR (digital input, no init needed)
  pinMode(PIR_PIN, INPUT);
  Serial.println("[Sensors] PIR initialized");
  
  // MQ135 (analog input, no init needed)
  pinMode(MQ135_PIN, INPUT);
  Serial.println("[Sensors] MQ135 initialized");
  
  addLog(LOG_LEVEL_INFO, "All sensors initialized");
}

void readAllSensors() {
  gState.totalSensorReads++;
  
  // Update timestamp
  gState.current.timestamp = getUnixTime();
  
  // Read DHT22 (Temperature + Humidity)
  gState.current.temperature = readDHT22Temperature();
  gState.current.humidity = readDHT22Humidity();
  
  // Read MQ135 (Gas)
  gState.current.gasLevel = readMQ135Gas();
  
  // Read BH1750 (Light)
  gState.current.light = readBH1750Light();
  
  // Read PIR (Motion)
  gState.current.motion = readPIRMotion();
  
  // Read relay state (from GPIO)
  gState.current.relayState = digitalRead(RELAY_PIN);
  
  // Validate readings
  validateSensorReadings();
  
  // Debug output
  Serial.printf("[Sensors] T:%.1f H:%.1f Gas:%d Light:%.0f Motion:%d Relay:%d\n",
                gState.current.temperature,
                gState.current.humidity,
                gState.current.gasLevel,
                gState.current.light,
                gState.current.motion,
                gState.current.relayState);
}

float readDHT22Temperature() {
  float temp = dht.readTemperature();
  
  // Retry if NaN
  for (int retry = 0; retry < SENSOR_READ_RETRIES && isnan(temp); retry++) {
    delay(500);
    temp = dht.readTemperature();
  }
  
  // Validate
  if (!isValidTemperature(temp)) {
    gState.sensorErrors++;
    addLog(LOG_LEVEL_WARNING, "DHT22 temp invalid, using cached value");
    return gState.lastValidTemp;
  }
  
  // Update cache
  gState.lastValidTemp = temp;
  gState.current.tempValid = true;
  return temp;
}

float readDHT22Humidity() {
  float humidity = dht.readHumidity();
  
  // Retry if NaN
  for (int retry = 0; retry < SENSOR_READ_RETRIES && isnan(humidity); retry++) {
    delay(500);
    humidity = dht.readHumidity();
  }
  
  // Validate
  if (!isValidHumidity(humidity)) {
    gState.sensorErrors++;
    addLog(LOG_LEVEL_WARNING, "DHT22 humidity invalid, using cached value");
    return gState.lastValidHumidity;
  }
  
  // Update cache
  gState.lastValidHumidity = humidity;
  gState.current.humidityValid = true;
  return humidity;
}

int readMQ135Gas() {
  int rawADC = analogRead(MQ135_PIN);
  
  // Convert ADC (0-4095) to ppm (0-500)
  // MQ135 is non-linear, this is simplified mapping
  // For accurate readings, use calibration curve
  int ppm = map(rawADC, 0, 4095, 0, 500);
  
  // Validate
  if (!isValidGasLevel(ppm)) {
    gState.sensorErrors++;
    addLog(LOG_LEVEL_WARNING, "MQ135 reading out of range");
    gState.current.gasValid = false;
    return 0;
  }
  
  gState.current.gasValid = true;
  return ppm;
}

float readBH1750Light() {
  float lux = lightMeter.readLightLevel();
  
  // BH1750 returns -1 on error
  if (lux < 0) {
    gState.sensorErrors++;
    addLog(LOG_LEVEL_WARNING, "BH1750 read error");
    gState.current.lightValid = false;
    return 0;
  }
  
  // Validate
  if (!isValidLightLevel(lux)) {
    gState.sensorErrors++;
    gState.current.lightValid = false;
    return 0;
  }
  
  gState.current.lightValid = true;
  return lux;
}

bool readPIRMotion() {
  // PIR outputs HIGH when motion detected
  return digitalRead(PIR_PIN) == HIGH;
}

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
