# Thư mục Cấu hình - Config

Thư mục này chứa các file cấu hình cho dự án ThanhOceanPark.

## File Cấu hình

### `config.h.example`
- File mẫu chứa template cấu hình
- **An toàn để commit lên Git** (không chứa thông tin nhạy cảm)
- Dùng làm template để tạo file `config.h`

### `config.h`
- File cấu hình thực tế chứa thông tin WiFi và các cấu hình khác
- **KHÔNG được commit lên Git** (đã thêm vào .gitignore)
- Chứa thông tin nhạy cảm như mật khẩu WiFi

## Cách Sử dụng

### Bước 1: Tạo file config.h

Nếu chưa có file `config.h`, copy từ file mẫu:

```bash
cp config/config.h.example config/config.h
```

Hoặc tạo thủ công trong Arduino IDE:
1. Mở file `config/config.h.example`
2. Save As thành `config.h` trong cùng thư mục

### Bước 2: Điền thông tin WiFi

Mở file `config/config.h` và sửa các dòng:

```cpp
#define WIFI_SSID "TEN_WIFI_CUA_BAN"        // Ví dụ: "MyHomeWiFi"
#define WIFI_PASSWORD "MAT_KHAU_WIFI"       // Ví dụ: "password123"
```

### Bước 3: Sử dụng trong Code

Các sketch sẽ tự động include file config.h:

```cpp
#include "../../config/config.h"

// Sử dụng các define từ config.h
WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
digitalWrite(LED_PIN, HIGH);
```

## Các Cấu hình Có sẵn

### WiFi
- `WIFI_SSID` - Tên mạng WiFi
- `WIFI_PASSWORD` - Mật khẩu WiFi

### GPIO Pins
- `LED_PIN` - Chân điều khiển LED (mặc định: 2)
- `RELAY_PIN` - Chân điều khiển Relay (mặc định: 4)
- `SENSOR_PIN` - Chân đọc cảm biến analog (mặc định: 34)
- `BUTTON_PIN` - Chân đọc nút nhấn (mặc định: 0)

### Server
- `WEB_SERVER_PORT` - Port cho Web Server (mặc định: 80)
- `MQTT_SERVER` - Địa chỉ MQTT server
- `MQTT_PORT` - Port MQTT (mặc định: 1883)

### OTA
- `OTA_HOSTNAME` - Tên hostname cho OTA (mặc định: "ThanhOceanPark")
- `OTA_PASSWORD` - Mật khẩu OTA

### Khác
- `SERIAL_BAUD_RATE` - Tốc độ Serial (mặc định: 115200)
- `SENSOR_UPDATE_INTERVAL` - Khoảng thời gian cập nhật cảm biến (ms)

## Lưu ý Bảo mật

⚠️ **QUAN TRỌNG:**
- File `config.h` chứa thông tin nhạy cảm (mật khẩu WiFi)
- File này đã được thêm vào `.gitignore` để không commit lên Git
- **KHÔNG BAO GIỜ** commit file `config.h` lên repository công khai
- Chia sẻ file `config.h.example` thay vì `config.h`

## Troubleshooting

### Lỗi: "config.h: No such file or directory"

**Nguyên nhân:** File `config.h` chưa được tạo

**Giải pháp:**
1. Copy file `config.h.example` thành `config.h`
2. Điền thông tin cấu hình vào `config.h`

### Lỗi: "WiFi không kết nối được"

**Nguyên nhân:** Thông tin WiFi trong `config.h` sai

**Giải pháp:**
1. Kiểm tra lại `WIFI_SSID` và `WIFI_PASSWORD` trong `config.h`
2. Đảm bảo WiFi là băng tần 2.4GHz
3. Kiểm tra SSID và password phân biệt chữ hoa/thường


