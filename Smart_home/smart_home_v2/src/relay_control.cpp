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
    addLog(LOG_LEVEL_INFO, "Auto ON: Hot + Dark + Motion");
  } else if (shouldTurnOff && gState.relayOn) {
    setRelay(false);
    addLog(LOG_LEVEL_INFO, "Auto OFF: Cool + No motion");
  }
  
  // ========== QUY TAC 2: CANH BAO KHI CO KHI GAS ==========
  if (gState.current.gasLevel > gConfig.gas_threshold) {
    triggerGasAlert();
  } else {
    // Dat lai co khi da binh thuong
    if (gState.gasAlertSent && gState.current.gasLevel < (gConfig.gas_threshold - 20)) {
      gState.gasAlertSent = false;
      digitalWrite(LED_RED, LOW);
      addLog(LOG_LEVEL_INFO, "Gas level normalized");
    }
  }
  
  // ========== QUY TAC 3: CANH BAO NHIET DO ==========
  if (gState.current.temperature > 35.0) { // Nhiet do nguy hiem
    triggerTempAlert();
  } else {
    if (gState.tempAlertSent && gState.current.temperature < 33.0) {
      gState.tempAlertSent = false;
      addLog(LOG_LEVEL_INFO, "Temperature normalized");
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
    
    String msg = "Safety: Relay auto-OFF after 30 min";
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
  
  // Canh bao am thanh (keu 2 giay)
  tone(BUZZER_PIN, 2000, 2000);
  
  // Log
  String msg = String("GAS ALERT! Level: ") + String(gState.current.gasLevel) + " ppm";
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
  String msg = String("TEMP ALERT! Temp: ") + String(gState.current.temperature, 1) + "°C";
  addLog(LOG_LEVEL_ERROR, msg);
  
  // Dat co
  gState.tempAlertSent = true;
}
