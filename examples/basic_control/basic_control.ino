/*
 * Ví dụ Cơ bản: Điều khiển GPIO trên ESP32
 * 
 * Chức năng:
 * - Điều khiển LED tích hợp (GPIO 2)
 * - Đọc trạng thái nút nhấn (GPIO 0)
 * - Điều khiển relay/thiết bị ngoài qua GPIO
 */

// Định nghĩa các chân GPIO
#define LED_BUILTIN 2        // LED tích hợp trên ESP32
#define BUTTON_PIN 0         // Nút BOOT trên ESP32 (GPIO 0)
#define RELAY_PIN 4          // Chân điều khiển relay/thiết bị ngoài
#define SENSOR_PIN 34        // Chân đọc cảm biến analog (ADC)

// Biến trạng thái
bool ledState = false;
bool relayState = false;
int sensorValue = 0;

void setup() {
  // Khởi tạo Serial Monitor
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("ThanhOceanPark - Basic Control Example");
  Serial.println("=======================================");
  
  // Cấu hình các chân GPIO
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(SENSOR_PIN, INPUT);
  
  // Khởi tạo trạng thái ban đầu
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(RELAY_PIN, LOW);
  
  Serial.println("System initialized!");
  Serial.println("Press BOOT button to toggle LED and Relay");
}

void loop() {
  // Đọc trạng thái nút nhấn
  bool buttonState = !digitalRead(BUTTON_PIN); // Đảo ngược vì dùng INPUT_PULLUP
  
  // Xử lý khi nhấn nút
  if (buttonState) {
    delay(50); // Debounce
    if (!digitalRead(BUTTON_PIN)) {
      // Toggle LED và Relay
      ledState = !ledState;
      relayState = !relayState;
      
      digitalWrite(LED_BUILTIN, ledState);
      digitalWrite(RELAY_PIN, relayState);
      
      Serial.print("LED: ");
      Serial.println(ledState ? "ON" : "OFF");
      Serial.print("Relay: ");
      Serial.println(relayState ? "ON" : "OFF");
      
      delay(200); // Tránh nhấn nhiều lần
    }
  }
  
  // Đọc giá trị cảm biến analog (0-4095 cho ESP32)
  sensorValue = analogRead(SENSOR_PIN);
  
  // In thông tin mỗi 2 giây
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 2000) {
    Serial.print("Sensor Value: ");
    Serial.println(sensorValue);
    lastPrint = millis();
  }
  
  delay(10); // Delay nhỏ để ổn định
}

