#ifndef OTA_HANDLER_H
#define OTA_HANDLER_H

#include <Arduino.h>

// Thiet lap cac ham lien quan den OTA
// setupOTA(): goi tu setup() de khoi tao va bat dau OTA
// initOTA(): dang ky cac callback OTA va bat dau dich vu OTA
// handleOTA(): goi thuong xuyen tu loop() de xu ly OTA
void setupOTA();

void initOTA();
void handleOTA();

#endif
