#include "relay_control.h"
#include "config.h"

RelayControl relayControl(RELAY_PIN, RELAY_TIMEOUT_MS);
RelayControl::RelayControl(int pin, unsigned long timeout) 
    : pinRelay(pin), relayState(false), realyOnTime(0), relayTimeoutMs(timeout) {}
// khoi tao relay
void RelayControl::begin() {
    pinMode(pinRelay, OUTPUT);
    digitalWrite(pinRelay, LOW); // Tat relay luc dau
    relayState = false;
    serial.println("[RelayControl] relay off.");
}
// bat relay
void RelayControl::turnON() {
    if (!relayState) {
    digitalWrite(pinRelay, HIGH);
    relayState = true;
    realyOnTime = millis();

    digitalWrite(PIN_LED_GREEN, HIGH); // Bat LED xanh khi relay bat
    digitalWrite(PIN_LED_RED, LOW);    // Tat LED do khi relay bat
    Serial.println("[RelayControl] relay on.");
    }
}

// tat relay
void RelayControl::turnOFF() {
    if (relayState) {
    digitalWrite(pinRelay, LOW);
    relayState = false;

    digitalWrite(PIN_LED_GREEN, LOW); // Tat LED xanh khi relay tat
    digitalWrite(PIN_LED_RED, LOW);   // Bat LED do khi relay tat
    Serial.println("[RelayControl] relay off.");
    }
}
// kiem tra timeout cho relay
void RelayControl::checkTimeout() {
    if (relayState) {
        unsigned long currentTime = millis() - realyOnTime;

        if (currentTime >= relayTimeoutMs) {
            turnOFF();
            Serial.println("[RelayControl] relay timeout, turned off.");

            digitalWrite(PIN_LED_RED, HIGH); // Bat LED do de bao timeout
            tone(PIN_BUZZER, 1000, 500); // Phat tin hieu am thanh
        }
    }
}
// lay trang thai relay
bool RelayControl::getState() {
    return relayState;
}
// dat thoi gian timeout moi cho relay
void RelayControl::SetTimeoutMs(unsigned long timeout) {
    relayTimeoutMs = timeout;
}