#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <DHT.h>
#include <BH1750.h>
#include <Wire.h>

// ========== SENSOR INITIALIZATION ==========
void initSensors();

// ========== SENSOR READING ==========
void readAllSensors();
float readDHT22Temperature();
float readDHT22Humidity();
int readMQ135Gas();
float readBH1750Light();
bool readPIRMotion();

// ========== SENSOR VALIDATION ==========
bool validateSensorReadings();

// ========== GLOBAL SENSOR OBJECTS ==========
extern DHT dht;
extern BH1750 lightMeter;

#endif // SENSORS_H
