#ifndef MQTT_H
#define MQTT_H

#include <Arduino.h>
#include <PubSubClient.h>
// khoi tao object mqttClient
extern PubSubClient mqttClient;

void mqtt_init(); // khoi tao
void mqtt_loop(); // vong lap
void mqtt_reconnect(); // ket noi lai neu mat ket noi
void publish_mqtt_data(); // gui du lieu cam bien len mqtt
void control_relay(bool state); // dieu khien relay

#endif // MQTT_H