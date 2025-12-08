/*
 File: /d:/PROJECT/final_test_iot_basic_2025/Smart_home/smart_home_v2/src/relay_control.cpp

 Mo ta:
  - Cac ham va bien lien quan den viec dieu khien relay, LED, buzzer va co che canh bao.
  - Chiu trach nhiem khoi tao GPIO, bat/tat relay, danh gia luat dieu khien tu dong, kiem tra thoi gian an toan va kich hoat canh bao gas/nhiet do.

 Cau truc va cong dung tung thanh phan (tieng Viet khong dau):
  - #include "...": nhung tieu de can thiet (trang thai he thong, cau hinh, logger, tien ich, hang so).
  - initRelay():
      + Khoi tao cac chan GPIO cho RELAY_PIN, LED_RED, LED_GREEN, BUZZER_PIN.
      + Dat trang thai ban dau (relay tat, LED green bat) va cap nhat gState ban dau.
      + Ghi log khoi tao.
  - setRelay(bool state):
      + Bat hoac tat relay (khong lam gi neu da o trang thai do).
      + Cap nhat gState.relayOn, gState.relayOnTime va gState.current.relayState.
      + Cap nhat LED trang thai he thong va ghi log su kien.
  - toggleRelay():
      + Dao trang thai relay su dung setRelay.
  - evaluateRelayLogic():
      + Thuc hien cac luat dieu khien tu dong:
        * Luat 1 (auto ON/OFF): dua tren nhiet do, do sang va chuyen dong.
        * Luat 2 (canh bao gas): neu muc gas vuot nguong thi kich hoat canh bao, neu binh thuong thi dat lai flag va tat LED.
        * Luat 3 (canh bao nhiet do): neu nhiet do nguy hiem thi kich hoat canh bao, neu binh thuong thi dat lai flag.
  - checkRelayTimeout():
      + Kiem tra thoi gian relay da bat va tat neu vuot qua RELAY_TIMEOUT.
      + Ghi log va dat flag de thong bao (su dung cho telegram_handler).
  - triggerGasAlert():
      + Chi kich hoat 1 lan tren 1 chu ky (dung flag gState.gasAlertSent).
      + Bat LED do, phat tieng voi buzzer, ghi log va dat flag.
  - triggerTempAlert():
      + Chi kich hoat 1 lan tren 1 chu ky (dung flag gState.tempAlertSent).
      + Bat LED do, ghi log va dat flag.
  - Bien lien quan (tu cac header):
      + gState: cau truc luu trang thai hien tai (relayOn, relayOnTime, current, flags).
      + gConfig: cau hinh nguong (temp_threshold_on/off, light_threshold_off, gas_threshold,...).
      + CAC HANG SO: RELAY_PIN, LED_RED, LED_GREEN, BUZZER_PIN, RELAY_TIMEOUT, LOG_LEVEL_*.
  - Luu y:
      + Toan bo code goc ben duoi duoc giu nguyen khong thay doi.

*/

#include "relay_control.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include "constants.h"

// CAC HAM VA BIEN LIEN QUAN DEN RELE VA CANH BAO

// Khoi tao cac chan GPIO cho rele, led, buzzer va trang thai ban dau
void initRelay() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Trang thai ban dau: TAT
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(BUZZER_PIN, LOW);
  
  gState.relayOn = false;
  gState.relayOnTime = 0;
  
  Serial.println("[Relay] Khoi tao relay (TAT)");
  addLog(LOG_LEVEL_INFO, "Relay initialized");
}

// Bat / tat rele theo truong hop
void setRelay(bool state) {
  // Khong thay doi neu da o trang thai nay
  if (gState.relayOn == state) return;
  
  // Cai dat GPIO
  digitalWrite(RELAY_PIN, state ? HIGH : LOW);
  
  // Cap nhat trang thai
  gState.relayOn = state;
  gState.relayOnTime = state ? millis() : 0;
  gState.current.relayState = state;
  
  // Cap nhat LED trang thai
  setStatusLED(true); // Green = system OK
  
  // Log tren Serial (tieng Viet khong dau)
  String msg = String(state ? "Rele BAT" : "Rele TAT");
  Serial.println("[Relay] " + msg);
  addLog(LOG_LEVEL_INFO, msg);
}

void toggleRelay() {
  // Dao trang thai rele
  setRelay(!gState.relayOn);
}

// Danh gia cac luat dieu khien tu dong cho rele va canh bao
void evaluateRelayLogic() {
  // ========== QUY TAC 1: DIEU KHIEN QUAT TU DONG ==========
  // Bat neu: Nong (>= threshold_on) AND Toi (< light_threshold_off) AND Co chuyen dong
  // Tat neu: Mat (<= threshold_off) AND Khong co chuyen dong
  
  bool shouldTurnOn = (gState.current.temperature >= gConfig.temp_threshold_on) &&
                      (gState.current.light < gConfig.light_threshold_off) &&
                      (gState.current.motion == true);
  
  bool shouldTurnOff = (gState.current.temperature <= gConfig.temp_threshold_off) &&
                       (gState.current.motion == false);
  
  if (shouldTurnOn && !gState.relayOn) {
    setRelay(true);
    addLog(LOG_LEVEL_INFO, "Auto ON: Nong + Toi + Co chuyen dong");
  } else if (shouldTurnOff && gState.relayOn) {
    setRelay(false);
    addLog(LOG_LEVEL_INFO, "Auto OFF: Mat + Khong co chuyen dong");
  }
  
  // ========== QUY TAC 2: CANH BAO KHI CO KHI GAS ==========
  if (gState.current.gasLevel > gConfig.gas_threshold) {
    triggerGasAlert();
  } else {
    // Dat lai co khi da binh thuong
    if (gState.gasAlertSent && gState.current.gasLevel < (gConfig.gas_threshold - 20)) {
      gState.gasAlertSent = false;
      digitalWrite(LED_RED, LOW);
      addLog(LOG_LEVEL_INFO, "Muc khi gas da binh thuong");
    }
  }
  
  // ========== QUY TAC 3: CANH BAO NHIET DO ==========
  if (gState.current.temperature > 35.0) { // Nhiet do nguy hiem
    triggerTempAlert();
  } else {
    if (gState.tempAlertSent && gState.current.temperature < 33.0) {
      gState.tempAlertSent = false;
      addLog(LOG_LEVEL_INFO, "Nhiet do da tro lai binh thuong");
    }
  }
}

// Kiem tra thoi gian bang chuoc an toan (max thoi gian rele cho phep)
void checkRelayTimeout() {
  // ========== QUY TAC 4: THOI GIAN AN TOAN ==========
  // Bat buoc tat rele neu da bat > RELAY_TIMEOUT
  
  if (!gState.relayOn) return;
  
  unsigned long elapsedTime = millis() - gState.relayOnTime;
  
  if (elapsedTime > RELAY_TIMEOUT) {
    setRelay(false);
    
    String msg = "An toan: Relay tu dong tat sau 60 phut";
    addLog(LOG_LEVEL_ERROR, msg);
    
    // Canh bao (duoc gui boi telegram_handler.cpp)
    // Dat co de telegram gui
    gState.tempAlertSent = true; // Tai su dung flag de kich hoat telegram
  }
}

// Kich hoat canh bao khi co gas
void triggerGasAlert() {
  // Chi kich hoat 1 lan trong 1 chu ky canh bao (cooldown boi telegram_handler)
  if (gState.gasAlertSent) return;
  
  // Canh bao hinh anh
  digitalWrite(LED_RED, HIGH);
  
  // Canh bao am thanh (keu 10 giay)
  tone(BUZZER_PIN, 2000, 10000); 
  delay(5000);
  tone(BUZZER_PIN, 2000, 7000);
  
  // Log
  String msg = String("CANH BAO KHI! Muc: ") + String(gState.current.gasLevel) + " ppm";
  addLog(LOG_LEVEL_ERROR, msg);
  
  // Dat co
  gState.gasAlertSent = true;
}

// Kich hoat canh bao nhiet do
void triggerTempAlert() {
  if (gState.tempAlertSent) return;
  
  // Canh bao hinh anh
  digitalWrite(LED_RED, HIGH);
  
  // Log
  String msg = String("CANH BAO NHIET DO! Nhiet do: ") + String(gState.current.temperature, 1) + "°C";
  addLog(LOG_LEVEL_ERROR, msg);
  
  // Dat co
  gState.tempAlertSent = true;
}
