#ifndef TELEGRAM_HANDLER_H
#define TELEGRAM_HANDLER_H

#include <Arduino.h>

// ========== TELEGRAM FUNCTIONS ==========
void initTelegram();
bool sendTelegramAlert(const String& message);
bool checkAlertCooldown();

#endif // TELEGRAM_HANDLER_H
