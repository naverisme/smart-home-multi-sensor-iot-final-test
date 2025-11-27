#ifndef RELAY_CONTROL_CPP
#define RELAY_CONTROL_CPP


#include <Arduino.h>
// relay control  class
class RelayControl {
    private:
        int pinRelay;
        bool relayState;
        unsignned long realyOnTime;
        unsigned long relayTimeoutMs;

    public:
        RelayControl(int pin, unsigned long timeout = 1800000);
        void begin();
        void turnON();
        void turnOFF();
        bool checkTimeout();
        bool getState();
        void SetTimeoutMs(unsigned long timeout);
};

extern RelayControl relayControl;
#endif
