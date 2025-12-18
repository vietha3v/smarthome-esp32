/*
 * Module Log Buffer
 * Quản lý log buffer và gửi log qua WebSocket
 */

#ifndef LOG_H
#define LOG_H

#include <Arduino.h>

#define MAX_LOG_ENTRIES 100

// Hàm ghi log
void addLog(String message);

// Hàm khởi tạo log buffer
void initLog();

// Export log buffer cho các module khác
extern String logBuffer[];
extern int logCount;
extern int logIndex;

#endif

