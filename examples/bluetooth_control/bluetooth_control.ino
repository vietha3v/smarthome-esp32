/*
 * Ví dụ Điều khiển qua Bluetooth: BLE trên ESP32
 * 
 * Chức năng:
 * - Tạo BLE Server để nhận lệnh điều khiển
 * - Điều khiển LED và Relay qua Bluetooth
 * - Gửi dữ liệu cảm biến qua BLE
 * 
 * Sử dụng ứng dụng BLE Scanner trên smartphone để kết nối
 */

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ========== ĐỊNH NGHĨA CHÂN GPIO ==========
#define LED_PIN 2
#define RELAY_PIN 4
#define SENSOR_PIN 34

// ========== UUID CHO BLE SERVICE VÀ CHARACTERISTICS ==========
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID_LED "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define CHARACTERISTIC_UUID_RELAY "beb5483e-36e1-4688-b7f5-ea07361b26a9"
#define CHARACTERISTIC_UUID_SENSOR "beb5483e-36e1-4688-b7f5-ea07361b26aa"

// ========== BIẾN TRẠNG THÁI ==========
bool deviceConnected = false;
bool ledState = false;
bool relayState = false;

// ========== CALLBACK CHO BLE SERVER ==========
class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
      Serial.println("Device connected");
    }

    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
      Serial.println("Device disconnected");
      // Khởi động lại advertising để cho phép kết nối lại
      BLEDevice::startAdvertising();
    }
};

// ========== CALLBACK CHO BLE CHARACTERISTIC ==========
class LEDControlCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      std::string value = pCharacteristic->getValue();
      
      if (value.length() > 0) {
        Serial.print("LED Control received: ");
        for (int i = 0; i < value.length(); i++) {
          Serial.print((char)value[i]);
        }
        Serial.println();
        
        // Xử lý lệnh điều khiển
        if (value.find("ON") != std::string::npos || value.find("on") != std::string::npos) {
          ledState = true;
          digitalWrite(LED_PIN, HIGH);
          Serial.println("LED turned ON");
        } else if (value.find("OFF") != std::string::npos || value.find("off") != std::string::npos) {
          ledState = false;
          digitalWrite(LED_PIN, LOW);
          Serial.println("LED turned OFF");
        }
      }
    }
};

class RelayControlCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      std::string value = pCharacteristic->getValue();
      
      if (value.length() > 0) {
        Serial.print("Relay Control received: ");
        for (int i = 0; i < value.length(); i++) {
          Serial.print((char)value[i]);
        }
        Serial.println();
        
        // Xử lý lệnh điều khiển
        if (value.find("ON") != std::string::npos || value.find("on") != std::string::npos) {
          relayState = true;
          digitalWrite(RELAY_PIN, HIGH);
          Serial.println("Relay turned ON");
        } else if (value.find("OFF") != std::string::npos || value.find("off") != std::string::npos) {
          relayState = false;
          digitalWrite(RELAY_PIN, LOW);
          Serial.println("Relay turned OFF");
        }
      }
    }
};

void setup() {
  // Khởi tạo Serial
  Serial.begin(115200);
  delay(1000);
  
  // Cấu hình GPIO
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(SENSOR_PIN, INPUT);
  
  digitalWrite(LED_PIN, LOW);
  digitalWrite(RELAY_PIN, LOW);
  
  Serial.println("\nThanhOceanPark - Bluetooth Control Example");
  Serial.println("===========================================");
  
  // Khởi tạo BLE Device
  BLEDevice::init("ThanhOceanPark"); // Tên hiển thị khi scan
  
  // Tạo BLE Server
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  
  // Tạo BLE Service
  BLEService *pService = pServer->createService(SERVICE_UUID);
  bb
  // Tạo BLE Characteristics
  // LED Control Characteristic
  BLECharacteristic *pLEDCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID_LED,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_WRITE
                                       );
  pLEDCharacteristic->setCallbacks(new LEDControlCallbacks());
  pLEDCharacteristic->setValue("LED Control");
  
  // Relay Control Characteristic
  BLECharacteristic *pRelayCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID_RELAY,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_WRITE
                                       );
  pRelayCharacteristic->setCallbacks(new RelayControlCallbacks());
  pRelayCharacteristic->setValue("Relay Control");
  
  // Sensor Data Characteristic (Read only)
  BLECharacteristic *pSensorCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID_SENSOR,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_NOTIFY
                                       );
  
  // Thêm descriptor để hỗ trợ notifications
  pSensorCharacteristic->addDescriptor(new BLE2902());
  
  // Khởi động Service
  pService->start();
  
  // Bắt đầu Advertising
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(false);
  pAdvertising->setMinPreferred(0x0);  // set value to 0x00 to not advertise this parameter
  BLEDevice::startAdvertising();
  
  Serial.println("BLE Server started!");
  Serial.println("Device name: ThanhOceanPark");
  Serial.println("Waiting for connections...");
}

void loop() {
  // Gửi dữ liệu cảm biến qua BLE nếu có thiết bị kết nối
  if (deviceConnected) {
    static unsigned long lastUpdate = 0;
    if (millis() - lastUpdate > 1000) { // Gửi mỗi giây
      int sensorValue = analogRead(SENSOR_PIN);
      String sensorStr = "Sensor: " + String(sensorValue);
      
      // Tìm characteristic sensor và gửi dữ liệu
      BLEServer* pServer = BLEDevice::getServer();
      BLEService* pService = pServer->getServiceByUUID(SERVICE_UUID);
      if (pService != nullptr) {
        BLECharacteristic* pSensorChar = pService->getCharacteristic(CHARACTERISTIC_UUID_SENSOR);
        if (pSensorChar != nullptr) {
          pSensorChar->setValue(sensorStr.c_str());
          pSensorChar->notify();
        }
      }
      
      Serial.print("Sensor value sent: ");
      Serial.println(sensorValue);
      
      lastUpdate = millis();
    }
  }
  
  delay(100);
}

