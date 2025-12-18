/*
 * Ví dụ Điều khiển qua Blynk Cloud: ESP32 với Blynk IoT
 * 
 * Chức năng:
 * - Kết nối WiFi và Blynk Cloud
 * - Điều khiển LED và Relay từ app Blynk
 * - Gửi dữ liệu cảm biến lên Blynk Cloud
 * - Nhận lệnh điều khiển từ Blynk app
 * 
 * Yêu cầu:
 * - Cài đặt thư viện Blynk: Tools -> Manage Libraries -> Tìm "Blynk" -> Install
 * - Tạo device trên https://blynk.cloud/
 * - Lấy Auth Token và điền vào config.h
 */

#define BLYNK_PRINT Serial

// Include file cấu hình TRƯỚC (để có BLYNK_TEMPLATE_ID và BLYNK_TEMPLATE_NAME)
#include "../../config/config.h"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// ========== BIẾN TRẠNG THÁI ==========
bool ledState = false;
bool relayState = false;

// ========== HÀM CALLBACK BLYNK ==========

// Virtual Pin V0: Điều khiển LED
BLYNK_WRITE(V0) {
  int pinValue = param.asInt();
  ledState = (pinValue == 1);
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  
  Serial.print("LED: ");
  Serial.println(ledState ? "ON" : "OFF");
  
  // Cập nhật trạng thái lên Blynk
  Blynk.virtualWrite(V1, ledState);
}

// Virtual Pin V2: Điều khiển Relay
BLYNK_WRITE(V2) {
  int pinValue = param.asInt();
  relayState = (pinValue == 1);
  digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
  
  Serial.print("Relay: ");
  Serial.println(relayState ? "ON" : "OFF");
  
  // Cập nhật trạng thái lên Blynk
  Blynk.virtualWrite(V3, relayState);
}

// Virtual Pin V4: Đọc giá trị cảm biến (Button từ Blynk app)
BLYNK_READ(V4) {
  int sensorValue = analogRead(SENSOR_PIN);
  Blynk.virtualWrite(V4, sensorValue);
}

// ========== SETUP ==========
void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(1000);
  
  Serial.println("======================================");
  Serial.println("ThanhOceanPark - Blynk Control");
  Serial.println("======================================");
  
  // Cấu hình GPIO
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(SENSOR_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // Khởi tạo trạng thái
  digitalWrite(LED_PIN, LOW);
  digitalWrite(RELAY_PIN, LOW);
  
  // Kết nối WiFi
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  
  // Kết nối Blynk Cloud
  Serial.print("Connecting to Blynk Cloud... ");
  Serial.print("Template ID: ");
  Serial.println(BLYNK_TEMPLATE_ID);
  
  // Kết nối với Template ID
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD, BLYNK_SERVER, BLYNK_PORT);
  
  Serial.println("Connected to Blynk Cloud!");
  
  // Gửi thông tin ban đầu lên Blynk
  Blynk.virtualWrite(V1, 0);  // LED status
  Blynk.virtualWrite(V3, 0);  // Relay status
  
  Serial.println("Blynk setup complete!");
  Serial.println("Open Blynk app to control device");
}

// ========== LOOP ==========
void loop() {
  Blynk.run();
  
  // Đọc cảm biến và gửi lên Blynk mỗi 2 giây
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > SENSOR_UPDATE_INTERVAL) {
    int sensorValue = analogRead(SENSOR_PIN);
    Blynk.virtualWrite(V4, sensorValue);
    
    // Gửi RSSI (tín hiệu WiFi)
    int rssi = WiFi.RSSI();
    Blynk.virtualWrite(V5, rssi);
    
    lastUpdate = millis();
  }
  
  // Đọc button local và gửi lên Blynk
  static int lastButtonState = HIGH;
  int buttonState = digitalRead(BUTTON_PIN);
  if (buttonState != lastButtonState) {
    if (buttonState == LOW) {
      // Toggle LED khi nhấn button
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState ? HIGH : LOW);
      Blynk.virtualWrite(V0, ledState ? 1 : 0);
      Blynk.virtualWrite(V1, ledState ? 1 : 0);
    }
    lastButtonState = buttonState;
  }
  
  delay(10);
}

