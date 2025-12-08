#ifndef TELEGRAM_HANDLER_H
#define TELEGRAM_HANDLER_H

#include <Arduino.h>

/*
    File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/telegram_handler.h
    Mo ta: Dinh nghia cac ham xu ly Telegram va ham ho tro chuyen chu co dau sang khong dau.
    Muc dich: Tach giao dien Telegram va chuc nang gui canh bao ra mot module rieng, giup giam do phuc tap trong code chinh.
    Huong dan: Giui prototype o day, implement o file .cpp tuong ung. Tat ca thong diep in ra Serial trong phan implement nen la tieng Viet khong dau.
    Tac gia: (de trong neu can)
    Ban quyen: Duoc su dung theo quy tac du an
*/

// ========== HAM XU LY TELEGRAM ==========

// Khoi tao ket noi Telegram (goi trong setup)
// Cong dung: Thiet lap ket noi Telegram, cau hinh token/chat id, bat su kien lien quan.
// Goi trong ham setup() de kich hoat tinh nang Telegram.
void initTelegram();

// Gui canh bao len Telegram voi noi dung 'message' (tra ve true neu gui thanh cong)
// Cong dung: Gui thong diep canh bao len Telegram; neu bypassCooldown = true thi bo qua gio cho giua cac canh bao.
// Tra ve: true neu gui thanh cong, false neu that bai.
bool sendTelegramAlert(const String& message, bool bypassCooldown = false);

// Kiem tra xem co trong thoi gian cho (cooldown) de khong gui canh bao lien tuc
// Cong dung: Kiem tra co dang trong thoi gian cooldown de tranh gui lien tuc nhieu thong diep.
bool checkAlertCooldown();

// HO TRO XU LY CHUOI
// Chuyen chuoi tieng Viet co dau sang dang khong dau de in len Serial hoac gui Telegram
// (Implement trong .cpp neu can)
// Cong dung: Loai bo dau tieng Viet (accent) tu mot chuoi de dam bao hien thi/so sanh don gian.
String removeVietnameseAccents(const String& text);

#endif // TELEGRAM_HANDLER_H
