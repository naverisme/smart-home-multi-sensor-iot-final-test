#ifndef STORAGE_HANDLER_H
#define STORAGE_HANDLER_H

#include <Arduino.h>

// File: storage_handler.h
// Muc dich: xu ly luu tru, quan ly cau hinh, ghi log va buffer offline
// Luu y: tat ca comment va thong bao nen la tieng Viet khong dau
// Khi in ra Serial -> goi toAsciiVN(...) neu can chuyen sang tieng Viet khong dau

// ================= SPIFFS / FILESYSTEM =================
// Khoi tao kho luu tru (SPIFFS, LittleFS, ...)
// Neu co thong bao in ra Serial, in bang tieng Viet khong dau
void initStorage();

// ================= QUAN LY CAU HINH ===================
// Load cau hinh tu file -> tra ve true neu thanh cong
// Khi in thong bao loi/ok: viet tieng Viet khong dau
bool loadConfig();
// Luu cau hinh vao file -> tra ve true neu thanh cong
bool saveConfig();
// In cau hinh hien tai (dung cho debug). In ra Serial nen la tieng Viet khong dau
void printConfig();

// ================= GHI LOG DU LIEU =====================
// Them mot dong log (jsonData) vao file log
// Neu in thong bao -> viet tieng Viet khong dau
void appendSensorLog(const String& jsonData);
// Doc cac dong log cuoi cung, mac dinh so dong = 100
// Ket qua tra ve la chuoi; neu in thong bao -> viet tieng Viet khong dau
String readLastLogs(int count = 100);

// ================= BUFFER OFFLINE ======================
// Dua du lieu offline vao buffer neu khong gui duoc
void bufferOfflineData(const String& jsonData);
// Kiem tra co buffer offline hay khong
bool hasOfflineBuffer();
// Doc toan bo buffer offline (tra ve String)
String readOfflineBuffer();
// Xoa buffer offline
void clearOfflineBuffer();
// Lay so luong ban ghi trong buffer
int getBufferSize();

// ================= HO TRO CHUOI KHONG DAU =============
// Chuyen chuoi co dau (tieng Viet) sang chuoi khong dau.
// Goi ham nay truoc khi in ra Serial neu muon hien thi tieng Viet khong dau.
// (Dinh nghia ham o file .cpp tuong ung)
String toAsciiVN(const String& input);

#endif // STORAGE_HANDLER_H
