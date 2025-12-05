#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>

// ========== CAC HAM LOGGER ==========
// Khoi tao logger (bat Serial va reset bo dem log)
void initLogger();

// Them mot dong log voi cap do (level) va noi dung (message)
void addLog(const char* level, const char* message);
void addLog(const char* level, const String& message);

// Tra ve tap hop log dang JSON: {"logs":[{"level":"...","message":"..."}, ...]}
String getLogsJSON();

// In tat ca log len Serial (tieng Viet khong dau)
void printLogs();

#endif // LOGGER_H
