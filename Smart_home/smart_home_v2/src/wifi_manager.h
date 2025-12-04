#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

// ========== WIFI FUNCTIONS ==========
void initWiFi();
bool connectWiFi();
void reconnectWiFi();
void checkWiFiConnection();

// ========== AP CONFIG PORTAL ==========
void startConfigPortal();
bool isConfigPortalActive();

#endif // WIFI_MANAGER_H
