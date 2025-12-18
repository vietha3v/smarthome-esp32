/*
 * WiFi Manager - Cấu Hình WiFi Qua Điện Thoại
 * 
 * Chức năng:
 * - ESP32 tạo Access Point "Thanh Esp32"
 * - Kết nối WiFi này bằng điện thoại
 * - Mở trình duyệt → Tự động hiện trang cấu hình
 * - Chọn WiFi và nhập mật khẩu
 * - ESP32 tự động kết nối và lưu thông tin
 * - Lần sau tự động kết nối WiFi đã lưu
 * 
 * Thư viện cần cài:
 * - WiFiManager by tzapu (Tools -> Manage Libraries)
 * - WebSocketsServer (có sẵn trong ESP32 core)
 * 
 * WebSocket:
 * - Port: 81
 * - Protocol: ws://
 * - Real-time communication, không cần polling
 */

#include <WiFi.h>
#include <Arduino.h>

// Include file cấu hình
#include "../../config/config.h"

// Include các module
#include "modules/devices.h"
#include "modules/door.h"
#include "modules/log.h"
// #include "modules/watchdog.h"  // Đã tắt watchdog - chỉ reset bằng nút BOOT
#include "modules/websocket.h"
#include "modules/web_server.h"
#include "modules/wifi_setup.h"

// ========== SETUP ==========
void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(1000);
  
  Serial.println("\n======================================");
  Serial.println("ThanhOceanPark - WiFi Manager");
  Serial.println("======================================");
  
  // Khởi tạo thiết bị (đảm bảo quạt tắt)
  initDevices();
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  
  // Khởi tạo cửa (đảm bảo cửa đóng)
  initDoor();
  
  // Ghi log trạng thái ban đầu (chỉ Serial, chưa có WebSocket)
  Serial.println("✅ Hệ thống đã khởi động - Cửa: ĐÓNG, Quạt: TẮT");
  
  // Khởi tạo WiFi (có thể mất nhiều thời gian)
  initWiFi();
  
  // Khởi tạo Web Server
  initWebServer();
  
  // Khởi tạo WebSocket
  initWebSocket();
  
  // Ghi log qua hệ thống (có WebSocket)
  addLog("✅ Hệ thống đã khởi động - Cửa: ĐÓNG, Quạt: TẮT");
  addLog("🌐 Web Server đã khởi động!");
  addLog("🔗 Mở trình duyệt: http://" + WiFi.localIP().toString());
  addLog("🔌 WebSocket Server đã khởi động trên port 81!");
}

// ========== LOOP ==========
void loop() {
  // Xử lý web server và WebSocket
  loopWebServer();
  loopWebSocket();
  
  // Kiểm tra cảnh báo cửa mở quá lâu
  checkDoorWarning();
  
  delay(10);
}
