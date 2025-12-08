// File: storage_handler.h
// Duong dan: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/storage_handler.h
// Muc dich: xu ly luu tru, quan ly cau hinh, ghi log va buffer offline cho he thong Smart Home
// Cau truc file (tat ca bang tieng Viet khong dau):
// - Include guard va thu vien can thiet
// - Khai bao ham khoi tao luu tru: initStorage()
// - Ham quan ly cau hinh: loadConfig(), saveConfig(), printConfig()
// - Ham ghi log: appendSensorLog(), readLastLogs()
// - Buffer offline: bufferOfflineData(), hasOfflineBuffer(), readOfflineBuffer(), clearOfflineBuffer(), getBufferSize()
// - Ho tro chuoi khong dau: toAsciiVN()
//
// Mo ta chuc nang tung thanh phan (tat ca tieng Viet khong dau):
// - initStorage(): khoi tao he thong luu tru (SPIFFS, LittleFS, ...). In thong bao khoi tao neu can, luu y thong bao phai la tieng Viet khong dau.
// - loadConfig(): doc file cau hinh, nap vao bo nho; tra ve true neu thanh cong. In thong bao loi/ok bang tieng Viet khong dau.
// - saveConfig(): luu cau hinh hien tai vao file; tra ve true neu thanh cong. In thong bao bang tieng Viet khong dau neu can.
// - printConfig(): in ra cau hinh hien tai tren Serial (dung cho debug). IN bang tieng Viet khong dau; neu ban co chuoi co dau, goi toAsciiVN() truoc khi in.
// - appendSensorLog(): them mot dong log (jsonData) vao file log. In thong bao bang tieng Viet khong dau neu can.
// - readLastLogs(count): doc cac dong log cuoi cung (mac dinh 100), tra ve mot String gom cac dong log; thong bao luu y nen la tieng Viet khong dau.
// - bufferOfflineData(): dua du lieu offline vao buffer neu khong gui duoc; thong bao luu y la tieng Viet khong dau.
// - hasOfflineBuffer(): tra ve true neu con data trong buffer offline.
// - readOfflineBuffer(): doc toan bo buffer offline va tra ve String cua cac ban ghi dang cho offline.
// - clearOfflineBuffer(): xoa tat ca ban ghi trong buffer offline.
// - getBufferSize(): tra ve so luong ban ghi hien co trong buffer offline.
// - toAsciiVN(input): chuyen chuoi co dau (tieng Viet) sang chuoi khong dau; goi ham nay truoc khi in ra Serial neu muon hien thi tieng Viet khong dau.
//
// Huong dan thuc hien: giu nguyen cac prototype va code o duoi. Tat ca thong bao in ra Serial trong file .cpp tuong ung phai la tieng Viet khong dau
// (hoac goi toAsciiVN(...) de chuyen tu chuoi co dau sang khong dau).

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
