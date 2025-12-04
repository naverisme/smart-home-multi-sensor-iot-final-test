#ifndef RELAY_CONTROL_H
#define RELAY_CONTROL_H

#include <Arduino.h>

// ========== RELAY CONTROL ==========
void initRelay();
void setRelay(bool state);
void toggleRelay();

// ========== AUTO CONTROL LOGIC ==========
void evaluateRelayLogic();
void checkRelayTimeout();

// ========== ALERT FUNCTIONS ==========
void triggerGasAlert();
void triggerTempAlert();

#endif // RELAY_CONTROL_H
