#ifndef STORAGE_HANDLER_H
#define STORAGE_HANDLER_H

#include <Arduino.h>

// ========== SPIFFS INITIALIZATION ==========
void initStorage();

// ========== CONFIG MANAGEMENT ==========
bool loadConfig();
bool saveConfig();
void printConfig();

// ========== DATA LOGGING ==========
void appendSensorLog(const String& jsonData);
String readLastLogs(int count = 100);

// ========== OFFLINE BUFFER ==========
void bufferOfflineData(const String& jsonData);
bool hasOfflineBuffer();
String readOfflineBuffer();
void clearOfflineBuffer();
int getBufferSize();

#endif // STORAGE_HANDLER_H
