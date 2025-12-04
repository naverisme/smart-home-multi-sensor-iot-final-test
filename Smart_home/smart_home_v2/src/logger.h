#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>

// ========== LOGGER FUNCTIONS ==========
void initLogger();
void addLog(const char* level, const char* message);
void addLog(const char* level, const String& message);
String getLogsJSON();
void printLogs();

#endif // LOGGER_H
