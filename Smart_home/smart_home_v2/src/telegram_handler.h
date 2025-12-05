#ifndef TELEGRAM_HANDLER_H
#define TELEGRAM_HANDLER_H

#include <Arduino.h>

// File: telegram_handler.h
// Mo ta: dinh nghia cac ham xu ly Telegram va mot ham ho tro chuyen chu co dau sang khong dau
// Luu y: cac thong diep in ra Serial nen duoc chuyen sang tieng Viet khong dau o phan implement

// ========== TELEGRAM FUNCTIONS ==========

// Khoi tao ket noi Telegram (goi trong setup)
void initTelegram();

// Gui canh bao len Telegram voi noi dung 'message' (tra ve true neu gui thanh cong)
bool sendTelegramAlert(const String& message);

// Kiem tra xem co trong thoi gian cho (cooldown) de khong gui canh bao lien tuc
bool checkAlertCooldown();

// HO TRO XU LY CHUOI
// Chuyen chuoi tieng Viet co dau sang dang khong dau de in len Serial hoac gui Telegram
// (Implement trong .cpp neu can)
String removeVietnameseAccents(const String& text);

#endif // TELEGRAM_HANDLER_H
