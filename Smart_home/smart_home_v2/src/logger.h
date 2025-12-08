#ifndef LOGGER_H
#define LOGGER_H

/*
    File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/logger.h
    Mo ta: Khai bao giao dien cho module logger nho (Arduino/ESP).
                 Logger giup bat Serial, luu dong log nho, tra ve dang JSON va in log.
    Cau truc file o dau trang:
        - Include guard: tranh include nhieu lan
        - Include Arduino.h: su dung String va Serial
        - Khai bao ham: initLogger, addLog (2 overload), getLogsJSON, printLogs
    Ghi chu: tat ca chu thich va ten ham dang tieng Viet khong dau
*/

/* Su dung thu vien Arduino de dung String va Serial */
#include <Arduino.h>

// ========== CAC HAM LOGGER ==========

// Khoi tao logger: bat Serial va reset bo dem log (goi mot lan khi khoi dong)
void initLogger();

// Them mot dong log voi cap do (level) va noi dung (message)
// level: "INFO", "WARN", "ERROR", ...
// overload: ho tro truyen const char* hoac String
void addLog(const char* level, const char* message);
void addLog(const char* level, const String& message);

// Tra ve tap hop log dang JSON: {"logs":[{"level":"...","message":"..."}, ...]}
// Su dung khi muon gui log di hoac lay toan bo log dang chuoi JSON
String getLogsJSON();

// In tat ca log len Serial (tieng Viet khong dau)
// Dung de debug tren Serial Monitor
void printLogs();

#endif // LOGGER_H
