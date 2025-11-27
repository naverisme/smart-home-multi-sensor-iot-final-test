#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "telegram.h"
#include "logic.h"
// Bien toan cuc de theo doi thoi gian relay duoc bat
extern unsigned long relay_on_time;


// Ham danh gia cac quy tac de kich hoat relay va canh bao
void evaluate_rules()
{
    // Bật quạt nếu: 
    //   - Nhiệt độ > 30°C
    //   - Ánh sáng > 500 lux (ban ngày)
    //   - Có chuyển động
    Serial.println("[LOGIC] DANH GIA CAC QUY TAC DE KICH HOAT RELAY...");
    bool should_turn_on_relay = false;

    if (current_readings.temperature > TEMP_THRESHOLD && current_readings.light_lux > LIGHT_DAY_THRESHOLD && current_readings.motion_detected) {
        Serial.println("[RELAY] bat quat.");
        should_turn_on_relay = true;
    }
    // tat quat vao ban dem
    if(current_readings.light_lux < LIGHT_NIGHT_THRESHOLD){
        Serial.println("[RELAY] tat quat vao ban dem.");
        should_turn_on_relay = false;
    }
    // gas cao hon nguong canh bao
    if (current_readings.gas_Level > GAS_ALERT_THRESHOLD) {
        digitalWrite(BUZZER_PIN, HIGH); // bat buzzer
        digitalWrite(LED_RED_PIN, HIGH); 
        delay(500);
        digitalWrite(BUZZER_PIN, LOW); // bat led bao dong
        Serial.println("[ALERT] MUC DO KHI GAS CAO HON NGUONG CANH BAO!");
        
        String alert_msg = "[ALERT] MUC DO KHI GAS CAO HON NGUONG CANH BAO!\n";
        alert_msg += "Muc do hien tai: " + String(current_readings.gas_Level) + " ppm\n";
    }else{
        digitalWrite(LED_RED_PIN, LOW); // tat led bao dong
    }
    
    control_relay(should_turn_on_relay);
}

// Ham dieu khien relay
void control_relay(bool state){
    // Kiem tra thoi gian relay da bat
    if(state != current_readings.relay_state){
        current_readings.relay_state = state;
        digitalWrite(RELAY_PIN, state ? HIGH : LOW);
        // Neu bat relay, luu thoi gian
        if(state){
            relay_on_time = millis();
            Serial.println("[RELAY] Relay da duoc bat.");
        }else{
            Serial.println("[RELAY] Relay da duoc tat.");
        }
    }
}
