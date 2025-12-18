/*
 * Module Quản Lý Thiết Bị - Implementation
 */

#include "modules/devices.h"
#include "modules/log.h"
#include "modules/websocket.h"
#include <Arduino.h>

// Danh sách thiết bị
Device devices[] = {
  {LED_PIN, false, "led", false, false},
  {LED2_PIN, false, "led2", false, false},
  {DOOR_PIN, false, "door", true, false},   // Servo
  {FAN_PIN, false, "fan", false, false}    // Quạt digital (BẬT/TẮT)
};

const int NUM_DEVICES = 4;

// Biến trạng thái
bool doorState = false;

// Khởi tạo thiết bị
void initDevices() {
  for(int i = 0; i < NUM_DEVICES; i++) {
    if(!devices[i].isServo) {
      pinMode(devices[i].pin, OUTPUT);
      digitalWrite(devices[i].pin, LOW);
    }
  }
  
  // Khởi tạo đèn cảnh báo
  pinMode(WARNING_LED_PIN, OUTPUT);
  digitalWrite(WARNING_LED_PIN, LOW);
  
  // Đảm bảo quạt tắt khi khởi động
  digitalWrite(FAN_PIN, LOW);
  for(int i = 0; i < NUM_DEVICES; i++) {
    if(devices[i].name == "fan") {
      devices[i].state = false;
      break;
    }
  }
}

// Hàm điều khiển thiết bị
void controlDevice(String deviceName, String action) {
  for(int i = 0; i < NUM_DEVICES; i++) {
    if(devices[i].name == deviceName) {
      bool newState = (action == "on" || action == "open");
      
      // Xử lý digital (LED, Quạt) - dùng digitalWrite
      if(!devices[i].isServo) {
        devices[i].state = newState;
        digitalWrite(devices[i].pin, newState ? HIGH : LOW);
        
        // Ghi log và emit trạng thái
        if(deviceName == "fan") {
          addLog("🌀 Quạt: " + String(newState ? "BẬT" : "TẮT"));
        } else {
          addLog("💡 " + deviceName + ": " + String(newState ? "BẬT" : "TẮT"));
        }
        broadcastStatus();
      }
      break;
    }
  }
}

