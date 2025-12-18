/*
 * Module WiFi Setup
 * Cấu hình WiFi Manager và kết nối WiFi
 */

#ifndef WIFI_SETUP_H
#define WIFI_SETUP_H

#include <WiFiManager.h>

extern WiFiManager wifiManager;

// Khởi tạo WiFi
void initWiFi();

// Kiểm tra nút reset
bool checkResetButton();

#endif

