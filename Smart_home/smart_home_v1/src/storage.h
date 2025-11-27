#ifndef STORAGE_H
#define STORAGE_H

#include "sensors.h"

void storage_init(); // khoi tao he thong luu tru
void save_to_spiffs(SensorData data); // luu du lieu cam bien vao SPIFFS

#endif // STORAGE_H
