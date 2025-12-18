/*
 * Module WiFi Setup - Implementation
 */

#include "modules/wifi_setup.h"
#include "modules/log.h"
#include "../../config/config.h"
#include <Arduino.h>
#include <esp_system.h>

// WiFi Manager
WiFiManager wifiManager;

// Kiểm tra nút reset
bool checkResetButton() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  delay(100);
  
  if (digitalRead(BUTTON_PIN) == LOW) {
    addLog("🔘 Nút BOOT được nhấn!");
    addLog("🔄 Vào chế độ cấu hình WiFi...");
    return true;
  }
  return false;
}

// Khởi tạo WiFi
void initWiFi() {
  bool forceConfig = checkResetButton();
  
  // Cấu hình WiFi Manager
  wifiManager.setAPCallback([](WiFiManager *myWiFiManager) {
    addLog("📶 ESP32 đã tạo Access Point");
    addLog("SSID: " + String(myWiFiManager->getConfigPortalSSID()));
    addLog("Kết nối WiFi 'Thanh Esp32' và mở trình duyệt");
    addLog("Hoặc vào: http://192.168.4.1");
  });
  
  // Nếu nhấn nút reset hoặc không có WiFi đã lưu → vào chế độ config
  if (forceConfig) {
    addLog("🔄 Xóa WiFi đã lưu...");
    wifiManager.resetSettings();
  }
  
  // Tự động kết nối WiFi đã lưu, nếu không có thì tạo AP
  if (!wifiManager.autoConnect("Thanh Esp32", "12345678")) {
    addLog("❌ Không thể kết nối WiFi. Khởi động lại...");
      delay(3000);
      esp_restart();
  }
  
  addLog("✅ WiFi đã kết nối!");
  addLog("🌐 IP Address: " + WiFi.localIP().toString());
}

