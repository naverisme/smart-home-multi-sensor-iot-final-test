// File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/relay_control.h
// Mo ta: Khai bao cac ham de quan ly relay va cac ham canh bao cho he thong Smart Home
// Cong dung tung thanh phan:
//   initRelay()            - Khoi tao relay, dat trang thai mac dinh. Goi khi khoi dong he thong.
//   setRelay(bool state)   - Dat trang thai relay: state = true -> bat, state = false -> tat.
//   toggleRelay()          - Chuyen trang thai relay tu bat sang tat hoac nguoc lai.
//   evaluateRelayLogic()   - Thuc hien danh gia cac dieu kien tu dong de bat/tat relay (logic tu dong).
//   checkRelayTimeout()    - Kiem tra timeout/han thoi gian lien quan den relay neu co.
//   triggerGasAlert()      - Kich hoat canh bao khi phat hien khi gas.
//   triggerTempAlert()     - Kich hoat canh bao khi nhiet do vuot nguong.
// Cach su dung: include "relay_control.h" trong chuong trinh chinh va goi cac ham tuong ung.
// Ghi chu: Gi giu nguyen cac khai bao va chu thich o duoi, moi thay doi se duoc cap nhat sau.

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
