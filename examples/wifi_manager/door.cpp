/*
 * Module Quản Lý Cửa và Cảnh Báo - Implementation
 */

#include "modules/door.h"
#include "modules/log.h"
#include "modules/websocket.h"
#include <Arduino.h>

// Servo Motor
Servo doorServo;

// Cảnh báo cửa
unsigned long doorOpenTime = 0;
bool doorWarningActive = false;
unsigned long lastWarningBlink = 0;
bool warningLedState = false;

// Khởi tạo cửa
void initDoor() {
  doorServo.attach(DOOR_PIN);
  doorServo.write(DOOR_CLOSE_ANGLE);
  delay(500);
  
  // Đảm bảo cửa đóng khi khởi động
  doorState = false;
  doorOpenTime = 0;
  doorWarningActive = false;
  digitalWrite(WARNING_LED_PIN, LOW);
  
  // Cập nhật trạng thái trong devices array
  for(int i = 0; i < NUM_DEVICES; i++) {
    if(devices[i].name == "door") {
      devices[i].state = false;
      break;
    }
  }
}

// Điều khiển cửa
void controlDoor(String action) {
  bool newState = (action == "open");
  doorState = newState;
  
  // Cập nhật trạng thái trong devices array
  for(int i = 0; i < NUM_DEVICES; i++) {
    if(devices[i].name == "door") {
      devices[i].state = newState;
      break;
    }
  }
  
  if(newState) {
    // MỞ CỬA
    doorServo.write(DOOR_OPEN_ANGLE);
    doorOpenTime = millis();  // Bắt đầu đếm thời gian từ thời điểm này
    doorWarningActive = false;  // Reset cảnh báo
    digitalWrite(WARNING_LED_PIN, LOW);  // Tắt đèn cảnh báo
    lastWarningBlink = 0;  // Reset timer nhấp nháy
    addLog("🚪 Cửa: MỞ (90°)");
  } else {
    // ĐÓNG CỬA
    doorServo.write(DOOR_CLOSE_ANGLE);
    doorOpenTime = 0;  // Clear timeout - reset về 0 để lần sau đếm lại từ đầu
    doorWarningActive = false;  // Tắt cảnh báo
    digitalWrite(WARNING_LED_PIN, LOW);  // Tắt đèn cảnh báo
    lastWarningBlink = 0;  // Reset timer nhấp nháy
    addLog("🚪 Cửa: ĐÓNG (0°)");
  }
  
  delay(500);  // Đợi servo di chuyển
  
  // QUAN TRỌNG: Broadcast trạng thái ngay sau khi đóng/mở cửa để cập nhật UI
  broadcastStatus();
}

// Kiểm tra cảnh báo cửa
void checkDoorWarning() {
  // Chỉ kiểm tra khi cửa đang MỞ và đã bắt đầu đếm thời gian
  if(doorState && doorOpenTime > 0) {
    unsigned long doorOpenDuration = millis() - doorOpenTime;
    
    // Kiểm tra nếu cửa mở quá 10 giây
    if(doorOpenDuration > DOOR_WARNING_TIME) {
      // Cửa mở quá 10 giây - Bật cảnh báo
      if(!doorWarningActive) {
        doorWarningActive = true;
        addLog("⚠️ CẢNH BÁO: Cửa đã mở quá 10 giây!");
        broadcastStatus();  // Gửi cảnh báo đến web để hiển thị warning trên UI
      }
      
      // Nhấp nháy đèn cảnh báo mỗi 500ms (trong khi cảnh báo đang active)
      if(millis() - lastWarningBlink > 500) {
        warningLedState = !warningLedState;
        digitalWrite(WARNING_LED_PIN, warningLedState ? HIGH : LOW);
        lastWarningBlink = millis();
      }
    }
  } else {
    // Cửa đã ĐÓNG (doorState = false) hoặc chưa mở (doorOpenTime = 0)
    // Đảm bảo tắt cảnh báo nếu đang active
    if(doorWarningActive) {
      doorWarningActive = false;
      digitalWrite(WARNING_LED_PIN, LOW);
      warningLedState = false;
      broadcastStatus();  // Gửi trạng thái đến web để ẩn warning trên UI
    }
  }
}

