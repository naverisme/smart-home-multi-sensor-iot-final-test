#ifndef MQTT_HANDLER_H
#define MQTT_HANDLER_H

#include <Arduino.h>
#include "sensors.h"

extern void initMQTT();
extern void bool connectMQTT();
extern void mqttloop();
extern void publishSensorData(const sensorReadings &readings);
extern void bool isMQTTConnected();
extern void onMQTTMessage(char* topic, byte* payload, unsigned int length);


#endif // MQTT_HANDLER_H