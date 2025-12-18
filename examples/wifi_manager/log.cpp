/*
 * Module Log Buffer - Implementation
 */

#include "modules/log.h"
#include "modules/websocket.h"
#include <Arduino.h>

// Log buffer
String logBuffer[MAX_LOG_ENTRIES];
int logIndex = 0;
int logCount = 0;

// Khởi tạo log buffer
void initLog() {
  logIndex = 0;
  logCount = 0;
  addLog("🚀 Hệ thống khởi động");
}

// Hàm ghi log
void addLog(String message) {
  // Thêm timestamp
  unsigned long now = millis();
  String logEntry = "[" + String(now / 1000) + "s] " + message;
  
  // Lưu vào buffer
  logBuffer[logIndex] = logEntry;
  logIndex = (logIndex + 1) % MAX_LOG_ENTRIES;
  if (logCount < MAX_LOG_ENTRIES) logCount++;
  
  // In ra Serial (luôn luôn)
  Serial.println(logEntry);
  
  // Gửi qua WebSocket (chỉ khi WebSocket đã được khởi tạo)
  // Kiểm tra WebSocket đã được khởi tạo bằng cách kiểm tra port
  extern WebSocketsServer webSocket;
  // WebSocket được khởi tạo sau WiFi, nên chỉ broadcast khi đã sẵn sàng
  // Kiểm tra bằng cách xem WiFi đã kết nối chưa
  if (WiFi.status() == WL_CONNECTED) {
    webSocket.broadcastTXT("log:" + logEntry);
  }
}

// Export log buffer cho WebSocket module
String* getLogBuffer() {
  return logBuffer;
}

int getLogCount() {
  return logCount;
}

int getLogIndex() {
  return logIndex;
}

