#include "relay_control.h"
#include "system_state.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include "constants.h"

void initRelay() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Initial state: OFF
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(BUZZER_PIN, LOW);
  
  gState.relayOn = false;
  gState.relayOnTime = 0;
  
  Serial.println("[Relay] Relay control initialized (OFF)");
  addLog(LOG_LEVEL_INFO, "Relay initialized");
}

void setRelay(bool state) {
  // Don't change if already in this state
  if (gState.relayOn == state) return;
  
  // Set GPIO
  digitalWrite(RELAY_PIN, state ? HIGH : LOW);
  
  // Update state
  gState.relayOn = state;
  gState.relayOnTime = state ? millis() : 0;
  gState.current.relayState = state;
  
  // Update status LED
  setStatusLED(true); // Green = system OK
  
  // Log
  String msg = String("Relay ") + (state ? "ON" : "OFF");
  Serial.println("[Relay] " + msg);
  addLog(LOG_LEVEL_INFO, msg);
}

void toggleRelay() {
  setRelay(!gState.relayOn);
}

void evaluateRelayLogic() {
  // ========== RULE 1: AUTO FAN CONTROL ==========
  // Turn ON if: Hot (>=30°C) AND Dark (<500 lux) AND Motion detected
  // Turn OFF if: Cool (<=25°C) AND No motion
  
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
  
  // ========== RULE 2: GAS ALERT ==========
  if (gState.current.gasLevel > gConfig.gas_threshold) {
    triggerGasAlert();
  } else {
    // Reset alert flag when gas level is normal
    if (gState.gasAlertSent && gState.current.gasLevel < (gConfig.gas_threshold - 20)) {
      gState.gasAlertSent = false;
      digitalWrite(LED_RED, LOW);
      addLog(LOG_LEVEL_INFO, "Gas level normalized");
    }
  }
  
  // ========== RULE 3: TEMPERATURE ALERT ==========
  if (gState.current.temperature > 35.0) { // Critical temperature
    triggerTempAlert();
  } else {
    if (gState.tempAlertSent && gState.current.temperature < 33.0) {
      gState.tempAlertSent = false;
      addLog(LOG_LEVEL_INFO, "Temperature normalized");
    }
  }
}

void checkRelayTimeout() {
  // ========== RULE 4: SAFETY TIMEOUT ==========
  // Force relay OFF if ON for more than 30 minutes
  
  if (!gState.relayOn) return;
  
  unsigned long elapsedTime = millis() - gState.relayOnTime;
  
  if (elapsedTime > RELAY_TIMEOUT) {
    setRelay(false);
    
    String msg = "Safety: Relay auto-OFF after 30 min";
    addLog(LOG_LEVEL_ERROR, msg);
    
    // Alert (will be sent via Telegram in telegram_handler.cpp)
    // Flag for telegram to send
    gState.tempAlertSent = true; // Reuse flag to trigger telegram
  }
}

void triggerGasAlert() {
  // Only trigger once per alert cycle (cooldown managed by telegram_handler)
  if (gState.gasAlertSent) return;
  
  // Visual alert
  digitalWrite(LED_RED, HIGH);
  
  // Audible alert (2 seconds beep)
  tone(BUZZER_PIN, 2000, 2000);
  
  // Log
  String msg = String("GAS ALERT! Level: ") + String(gState.current.gasLevel) + " ppm";
  addLog(LOG_LEVEL_ERROR, msg);
  
  // Set flag (telegram_handler will send message)
  gState.gasAlertSent = true;
}

void triggerTempAlert() {
  if (gState.tempAlertSent) return;
  
  // Visual alert
  digitalWrite(LED_RED, HIGH);
  
  // Log
  String msg = String("TEMP ALERT! Temp: ") + String(gState.current.temperature, 1) + "°C";
  addLog(LOG_LEVEL_ERROR, msg);
  
  // Set flag
  gState.tempAlertSent = true;
}
