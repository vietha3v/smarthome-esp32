/*
 * Module Watchdog Timer
 * Tự động reset ESP32 nếu hệ thống treo
 */

#ifndef WATCHDOG_H
#define WATCHDOG_H

#define WDT_TIMEOUT 60  // Timeout 60 giây (tăng lên để tránh reset khi WiFi chậm)

// Khởi tạo watchdog
void initWatchdog();

// Reset watchdog (gọi trong loop)
void resetWatchdog();

#endif

