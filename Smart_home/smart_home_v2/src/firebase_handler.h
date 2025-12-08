#ifndef FIREBASE_HANDLER_H
#define FIREBASE_HANDLER_H

#include <Arduino.h>

// FILE: firebase_handler.h
// Mieu ta: cac ham xu ly Firebase cho he thong IoT
// Ghi chu: tat ca comment va thong diep in len Serial duoc viet tieng viet khong dau

// ========== THONG DIEP SERIAL (viet tieng viet khong dau) ==========
// Khai bao cac chuoi thong diep de su dung khi in len Serial.
// Su dung nhung bien nay trong firebase_handler.cpp de dam bao thong diep
// luon la tieng viet khong dau va de quan ly tap trung.
extern const char* FB_MSG_INIT;            // "Khoi tao Firebase..."
extern const char* FB_MSG_CONNECTED;       // "Firebase da duoc ket noi"
extern const char* FB_MSG_CONNECT_FAIL;    // "Loi khi ket noi Firebase"
extern const char* FB_MSG_WRITE_OK;        // "Ghi du lieu thanh cong"
extern const char* FB_MSG_WRITE_FAIL;      // "Ghi du lieu that bai"
extern const char* FB_MSG_SYNC_OFFLINE;    // "Dong bo bo dem offline"
/**
 *
 * Thanh phan:
 *   - Ten: FB_MSG_NO_DATA_TO_SYNC
 *   - Kieu: extern const char* (bien chuoi thong diep)
 *
 * Muc dich:
 *   - Thong bao khi khong co du lieu de dong bo len Firebase
 *
 * Noi dung du kien:
 *   - "Khong co du lieu de dong bo"
 *
 * Cach su dung:
 *   - Duoc khai bao trong header va phai duoc dinh nghia trong file .cpp tuong ung.
 *   - Duoc su dung de hien thi thong bao cho nguoi dung hoac ghi vao log khi khong co du lieu can dong bo.
 *
 * Ghi chu:
 *   - Phai co dinh nghia ngoai (definition) de tranh loi lien ket.
 *   - Neu can ho tro da ngon ngu, nen chuyen thong diep vao he thong tai nguyen/tu dien phien dich.
 */
extern const char* FB_MSG_NO_DATA_TO_SYNC; // "Khong co du lieu de dong bo"

// ========== FIREBASE FUNCTIONS ==========

// Khoi tao ket noi Firebase va cau hinh can thiet
void initFirebase();

// Ghi du lieu len Firebase, tra ve true neu thanh cong
bool writeToFirebase();

// Dong bo bo dem offline len Firebase neu co
void syncOfflineBuffer();

#endif // FIREBASE_HANDLER_H
