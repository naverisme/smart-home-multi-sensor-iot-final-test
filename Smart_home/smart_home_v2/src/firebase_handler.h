#ifndef FIREBASE_HANDLER_H
#define FIREBASE_HANDLER_H

#include <Arduino.h>

// ========== FIREBASE FUNCTIONS ==========
void initFirebase();
bool writeToFirebase();
void syncOfflineBuffer();

#endif // FIREBASE_HANDLER_H
