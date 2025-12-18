# 🎤 Nhận Diện Giọng Nói với Gemini - Hướng Dẫn Tích Hợp

## 📋 Tổng Quan

ESP32 sẽ thu âm từ microphone, gửi lên Gemini API để nhận diện giọng nói, nhận lệnh và điều khiển thiết bị.

---

## 🏗️ Kiến Trúc Hệ Thống

```
┌─────────────┐      ┌──────────────┐      ┌─────────────┐
│   Microphone│ ────▶│    ESP32     │ ────▶│  Gemini API │
│   (I2S)     │      │  (Thu âm)    │      │  (Cloud)    │
└─────────────┘      └──────┬───────┘      └──────┬──────┘
                            │                     │
                            │                     │
                    ┌───────▼─────────────────────▼───────┐
                    │      Điều Khiển Thiết Bị            │
                    │  (LED, Quạt, Cửa, Relay)            │
                    └──────────────────────────────────────┘
```

---

## 🔧 Phần Cứng Cần Thiết

### 1. Microphone Module
- **INMP441** (I2S Digital Microphone) - Khuyến nghị
  - Độ nhạy cao
  - Tín hiệu số (I2S), không cần ADC
  - Giá rẻ (~50k VNĐ)
  
- **Hoặc MAX9814** (Analog Microphone với AGC)
  - Cần ADC của ESP32
  - Rẻ hơn nhưng chất lượng thấp hơn

### 2. Kết Nối INMP441 với ESP32

```
INMP441          ESP32
─────────────────────────
VDD      ────▶  3.3V
GND      ────▶  GND
WS       ────▶  GPIO 25 (Word Select)
SCK      ────▶  GPIO 26 (Serial Clock)
SD       ────▶  GPIO 32 (Serial Data)
L/R      ────▶  GND (Chọn kênh trái)
```

### 3. GPIO Đã Sử Dụng
- GPIO 25: WS (Word Select) cho I2S
- GPIO 26: SCK (Serial Clock) cho I2S  
- GPIO 32: SD (Serial Data) cho I2S

---

## 📦 Thư Viện Cần Cài Đặt

### 1. Arduino Libraries
```bash
# Trong Arduino IDE: Tools -> Manage Libraries
- ESP32-audioI2S (hoặc I2S.h có sẵn trong ESP32)
- ArduinoJson (để parse JSON từ Gemini API)
- HTTPClient (có sẵn trong ESP32)
```

### 2. Gemini API
- Cần API Key từ Google AI Studio: https://makersuite.google.com/app/apikey
- Hoặc Google Cloud Console: https://console.cloud.google.com/

---

## 🔑 Cấu Hình Cần Thêm

### 1. Thêm vào `config/config.h`:

```cpp
// ========== CẤU HÌNH VOICE CONTROL ==========
#define GEMINI_API_KEY "your_gemini_api_key_here"
#define GEMINI_API_URL "https://generativelanguage.googleapis.com/v1beta/models/gemini-pro-vision:generateContent"
#define AUDIO_SAMPLE_RATE 16000  // 16kHz - chuẩn cho speech recognition
#define AUDIO_BUFFER_SIZE 1024   // Kích thước buffer audio
#define RECORDING_DURATION_MS 3000  // Ghi âm 3 giây

// ========== CẤU HÌNH I2S MICROPHONE ==========
#define I2S_WS 25    // Word Select
#define I2S_SCK 26   // Serial Clock
#define I2S_SD 32    // Serial Data
#define I2S_PORT I2S_NUM_0
```

---

## 💻 Code Cần Viết

### 1. Thu Âm từ Microphone (I2S)
- Khởi tạo I2S
- Đọc dữ liệu audio từ microphone
- Lưu vào buffer

### 2. Gửi Audio lên Gemini API
- Convert audio sang base64 hoặc gửi trực tiếp
- Gửi HTTP POST request lên Gemini API
- Nhận JSON response

### 3. Parse Lệnh từ Gemini
- Parse JSON response
- Nhận diện lệnh điều khiển (ví dụ: "bật đèn", "tắt quạt")
- Map lệnh thành hành động GPIO

### 4. Điều Khiển Thiết Bị
- Thực thi lệnh (bật/tắt LED, quạt, cửa, relay)

---

## 🎯 Lệnh Giọng Nói Hỗ Trợ

### Lệnh Điều Khiển Đèn:
- "bật đèn" / "bật đèn 1" → LED_PIN (GPIO 2)
- "tắt đèn" / "tắt đèn 1" → LED_PIN
- "bật đèn 2" → LED2_PIN (GPIO 22)
- "tắt đèn 2" → LED2_PIN

### Lệnh Điều Khiển Quạt:
- "bật quạt" → FAN_PIN (GPIO 12)
- "tắt quạt" → FAN_PIN

### Lệnh Điều Khiển Cửa:
- "mở cửa" → DOOR_PIN (GPIO 5) - Servo
- "đóng cửa" → DOOR_PIN

### Lệnh Điều Khiển Relay:
- "bật relay" → RELAY_PIN (GPIO 4)
- "tắt relay" → RELAY_PIN

---

## 📊 Quy Trình Hoạt Động

1. **Người dùng nói lệnh** → Microphone thu âm
2. **ESP32 ghi âm 3 giây** → Lưu vào buffer
3. **Gửi audio lên Gemini API** → HTTP POST với audio data
4. **Gemini xử lý và trả về text** → JSON response
5. **ESP32 parse lệnh** → Nhận diện từ khóa
6. **Thực thi lệnh** → Điều khiển GPIO

---

## ⚠️ Hạn Chế và Lưu Ý

### Hạn Chế:
- ESP32 có RAM hạn chế (~520KB), không thể xử lý audio dài
- Cần kết nối WiFi ổn định để gửi lệnh lên cloud
- Latency: ~2-5 giây từ khi nói đến khi thiết bị phản hồi
- Gemini API có giới hạn request (free tier)

### Lưu Ý:
- Microphone cần ở gần người nói (1-2 mét)
- Môi trường yên tĩnh sẽ nhận diện tốt hơn
- Có thể cần filter noise nếu môi trường ồn

---

## 🚀 Bước Tiếp Theo

1. **Mua Microphone INMP441**
2. **Lấy Gemini API Key** từ Google AI Studio
3. **Cài đặt thư viện** cần thiết
4. **Nối microphone** vào ESP32
5. **Viết code** thu âm và gửi lên Gemini
6. **Test** với các lệnh đơn giản

---

## 📚 Tài Liệu Tham Khảo

- ESP32 I2S: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/i2s.html
- Gemini API: https://ai.google.dev/docs
- INMP441 Datasheet: https://www.invensense.com/products/digital/inmp441/

---

## 💡 Tối Ưu Hóa (Tùy Chọn)

### 1. Xử Lý Audio Local (ESP32)
- Có thể dùng thư viện VAD (Voice Activity Detection) để chỉ gửi khi có giọng nói
- Filter noise trước khi gửi lên cloud

### 2. Cache Lệnh
- Lưu các lệnh thường dùng để giảm latency

### 3. Wake Word Detection
- Thêm wake word ("Hey ESP32") để kích hoạt nhận diện
- Tiết kiệm năng lượng và API calls


