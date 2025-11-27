#ifndef WEBSERVER_H
#define WEBSERVER_H

void webserver_init();
void webserver_handle();
// Xu ly cac yeu cau den web server
void handle_Root();
// Xu ly yeu cau lay du lieu cam bien moi nhat
void handleGetLatest();
void handleGetLog();
void handleRelayControl();

//login
void handleLogin();
void handleLoginPost();

// wifi config
void handleConfigWiFi();
void handleConfigSave();

// Settings
void handleSettings();

// 404 Not Found
void handleNotFound();

#endif  // WEBSERVER_H