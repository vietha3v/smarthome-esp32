/*
 * Module WebSocket - Implementation
 */

#include "modules/websocket.h"
#include "modules/devices.h"
#include "modules/door.h"
#include "modules/log.h"
#include <Arduino.h>

// WebSocket Server (port 81)
WebSocketsServer webSocket = WebSocketsServer(81);

// Khởi tạo WebSocket
void initWebSocket() {
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
}

// Loop WebSocket
void loopWebSocket() {
  webSocket.loop();
}

// Gửi trạng thái đến tất cả clients
void broadcastStatus() {
  // Format đơn giản: "led:1,led2:0,door:1,fan:0,warning:0"
  String status = "status:";
  for(int i = 0; i < NUM_DEVICES; i++) {
    if(i > 0) status += ",";
    status += devices[i].name + ":" + String(devices[i].state ? "1" : "0");
  }
  // Thêm trạng thái cảnh báo
  status += ",warning:" + String(doorWarningActive ? "1" : "0");
  
  // Gửi đến tất cả clients đã kết nối
  webSocket.broadcastTXT(status);
}

// Xử lý WebSocket events
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  switch(type) {
    case WStype_DISCONNECTED:
      addLog("🔌 Client [" + String(num) + "] ngắt kết nối");
      break;
      
    case WStype_CONNECTED:
      {
        IPAddress ip = webSocket.remoteIP(num);
        addLog("🔌 Client [" + String(num) + "] kết nối từ " + String(ip[0]) + "." + String(ip[1]) + "." + String(ip[2]) + "." + String(ip[3]));
        // Gửi trạng thái hiện tại khi client kết nối
        broadcastStatus();
      }
      break;
      
    case WStype_TEXT:
      {
        addLog("📨 Nhận lệnh: " + String((char*)payload));
        
        // Format đơn giản: "led:on" hoặc "getStatus"
        String message = String((char*)payload);
        
        if(message == "getStatus") {
          // Client yêu cầu trạng thái
          broadcastStatus();
        }
        else if(message == "getLogs") {
          // Gửi toàn bộ log buffer cho client
          for(int i = 0; i < logCount; i++) {
            int idx = (logIndex - logCount + i + MAX_LOG_ENTRIES) % MAX_LOG_ENTRIES;
            webSocket.sendTXT(num, "log:" + logBuffer[idx]);
          }
        }
        else if(message.indexOf(":") > 0) {
          // Format: "device:action" (ví dụ: "led:on", "door:open")
          int colon = message.indexOf(":");
          String deviceName = message.substring(0, colon);
          String action = message.substring(colon + 1);
          
          // Xử lý cửa riêng
          if(deviceName == "door") {
            controlDoor(action);
          } else {
            // Xử lý các thiết bị khác
            controlDevice(deviceName, action);
          }
        }
      }
      break;
      
    default:
      break;
  }
}

