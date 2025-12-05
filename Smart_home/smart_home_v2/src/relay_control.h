#ifndef RELAY_CONTROL_H
#define RELAY_CONTROL_H

#include <Arduino.h>

// ========== QUAN LY RELAY ==========
// Khoi tao relay, dat trang thai mac dinh
// VD in Serial khi khoi tao: Serial.println("Relay da khoi tao");
void initRelay();

// Dat trang thai relay
// state = true -> bat, state = false -> tat
// VD in Serial: Serial.println(state ? "Relay da bat" : "Relay da tat");
void setRelay(bool state);

// Chuyen trang thai relay (bat <-> tat)
// VD in Serial: Serial.println("Relay chuyen trang thai");
void toggleRelay();

// ========== LOGIC DIEU KHIEN TU DONG ==========
// Thuc hien danh gia dieu kien de bat/tat relay
// (dieu kien tuong ung can duoc viet trong .cpp)
// VD in Serial: Serial.println("Danh gia logic relay");
void evaluateRelayLogic();

// Kiem tra timeout/han thoi gian cho relay neu co
// VD in Serial: Serial.println("Kiem tra timeout relay");
void checkRelayTimeout();

// ========== HAM CANH BAO ==========
// Kich hoat canh bao khi phat hien khi gas
// VD in Serial: Serial.println("CANH BAO: Co khi gas!");
void triggerGasAlert();

// Kich hoat canh bao khi nhiet do vuot nguong
// VD in Serial: Serial.println("CANH BAO: Nhiet do cao!");
void triggerTempAlert();

#endif // RELAY_CONTROL_H
