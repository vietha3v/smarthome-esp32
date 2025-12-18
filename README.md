# 🏠 ThanhSmartHome - Hệ Thống Điều Khiển Thông Minh ESP32

Hệ thống điều khiển thiết bị thông minh sử dụng ESP32 với giao diện web, hỗ trợ WiFi Manager để cấu hình WiFi dễ dàng qua điện thoại.

## 📋 Mục Lục

- [Tính Năng](#-tính-năng)
- [Cài Đặt](#-cài-đặt)
- [Sử Dụng](#-sử-dụng)
- [Đấu Mạch](#-đấu-mạch)
- [Cấu Hình](#-cấu-hình)
- [Khắc Phục Sự Cố](#-khắc-phục-sự-cố)

---

## ✨ Tính Năng

### Thiết Bị Điều Khiển
- 💡 **Đèn LED 1** (GPIO 2) - Bật/Tắt
- 💡 **Đèn LED 2** (GPIO 22) - Bật/Tắt
- 🚪 **Cửa Servo** (GPIO 18) - Mở/Đóng (0° ↔ 90°)
- 🌀 **Quạt Thông Gió** (GPIO 12) - Bật/Tắt qua Relay
- ⚠️ **Đèn Cảnh Báo** (GPIO 19) - Tự động nhấp nháy khi cửa mở quá 10 giây

### Tính Năng Hệ Thống
- 🌐 **Web Interface** - Điều khiển qua trình duyệt
- 🔌 **WebSocket** - Cập nhật trạng thái real-time không cần reload
- 📋 **Log Monitor** - Xem log hệ thống real-time
- 🔄 **WiFi Manager** - Cấu hình WiFi qua Access Point, không cần hardcode
- 🔒 **Reset Bảo Mật** - Reset WiFi yêu cầu mã xác nhận (000000)
- 🚀 **Khởi Động An Toàn** - Cửa tự động đóng, quạt tự động tắt khi khởi động

---

## 🔧 Cài Đặt

### Yêu Cầu Hệ Thống
- **Arduino IDE** 1.8.19 trở lên
- **ESP32 Board Support** (ESP32 Dev Module)
- **Thư viện cần thiết** (xem bên dưới)

### Bước 1: Cài Đặt ESP32 Board Support

1. Mở **Arduino IDE**
2. Vào **File → Preferences**
3. Thêm URL vào **Additional Boards Manager URLs**:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Vào **Tools → Board → Boards Manager**
5. Tìm **"esp32"** và cài đặt **"esp32 by Espressif Systems"**
6. Chọn board: **Tools → Board → ESP32 Arduino → ESP32 Dev Module**

### Bước 2: Cài Đặt Thư Viện

Vào **Tools → Manage Libraries** và cài đặt:

1. **WiFiManager** by tzapu (phiên bản 2.0.17+)
2. **ESP32Servo** by Kevin Harrington (phiên bản 3.0.9+)
3. **WebSockets** by Links2004 (phiên bản 2.7.1+)

> 💡 **Lưu ý**: WebServer và WiFi đã có sẵn trong ESP32 core, không cần cài thêm.

### Bước 3: Cấu Hình Project

1. Mở file `examples/wifi_manager/wifi_manager.ino` trong Arduino IDE
2. Kiểm tra file `config/config.h` (nếu chưa có, copy từ `config/config.h.example`)
3. Upload code lên ESP32:
   - Chọn đúng **Port** (Tools → Port)
   - Nhấn **Upload** (Ctrl+U)

---

## 📱 Sử Dụng

### Lần Đầu Cấu Hình WiFi

1. **Upload code** lên ESP32 lần đầu
2. ESP32 sẽ tự động tạo **Access Point** tên **"Thanh Esp32"**
3. Kết nối điện thoại/laptop vào WiFi **"Thanh Esp32"** (mật khẩu: `12345678`)
4. Mở trình duyệt, sẽ tự động hiện trang cấu hình WiFi Manager
5. Chọn WiFi của bạn và nhập mật khẩu
6. ESP32 sẽ tự động kết nối và lưu thông tin
7. Sau khi kết nối, mở Serial Monitor (115200 baud) để xem IP Address
8. Mở trình duyệt và vào địa chỉ IP (ví dụ: `http://192.168.1.100`)

### Điều Khiển Thiết Bị

#### Giao Diện Web
- Mở trình duyệt và vào địa chỉ IP của ESP32
- Giao diện hiển thị trạng thái real-time của tất cả thiết bị
- Nhấn các nút để điều khiển:
  - **BẬT/TẮT ĐÈN 1** - Điều khiển LED GPIO 2
  - **BẬT/TẮT ĐÈN 2** - Điều khiển LED GPIO 22
  - **MỞ/ĐÓNG CỬA** - Điều khiển Servo (0° ↔ 90°)
  - **BẬT/TẮT QUẠT** - Điều khiển quạt qua Relay

#### Trang Log
- Nhấn nút **"📋 XEM LOG"** để xem log hệ thống real-time
- Log tự động cập nhật qua WebSocket
- Hiển thị tối đa 100 dòng log gần nhất

### Reset WiFi / Đổi WiFi

#### Cách 1: Qua Web Interface
1. Nhấn nút **"🔄 ĐỔI WIFI / RESET"** trên trang chủ
2. Nhập mã xác nhận: **000000**
3. ESP32 sẽ reset và tạo lại Access Point "Thanh Esp32"

#### Cách 2: Qua Nút BOOT
1. **Nhấn giữ nút BOOT** trên ESP32
2. **Nhấn nút RESET** (vẫn giữ BOOT)
3. Thả nút BOOT sau khi ESP32 khởi động lại
4. ESP32 sẽ vào chế độ cấu hình WiFi

### Cảnh Báo Cửa Mở Quá Lâu

- Khi cửa mở quá **10 giây**, hệ thống sẽ:
  - ⚠️ Hiển thị cảnh báo trên web interface
  - 💡 Đèn cảnh báo (GPIO 19) tự động nhấp nháy mỗi 500ms
  - 📋 Ghi log cảnh báo vào hệ thống
- **Đóng cửa** sẽ tự động tắt cảnh báo và cập nhật UI ngay lập tức
- Trong khi cảnh báo vẫn có thể đóng cửa bình thường

---

## 🔌 Đấu Mạch

### 📋 Tổng Quan GPIO

| Thiết Bị | GPIO | Chức Năng |
|----------|------|-----------|
| **Đèn 1** | GPIO 2 (D2) | Digital Output |
| **Đèn 2** | GPIO 22 (D22) | Digital Output |
| **Đèn Cảnh Báo** | GPIO 19 (D19) | Digital Output |
| **Cửa** | GPIO 18 (D18) | PWM (Servo) |
| **Quạt** | GPIO 12 (D12) | Digital Output (Relay) |

### 💡 1. Đấu Đèn LED

#### Vật Liệu:
- LED (bất kỳ màu)
- Điện trở 220Ω - 1kΩ
- Dây nối

#### Sơ Đồ:
```
ESP32                    LED
GPIO 2 (D2) ────[220Ω]───[+] LED
                               |
GND ──────────────────────[-] LED
```

#### Cách Đấu:
1. **Đèn 1**: Chân dương LED (+) → Nối qua điện trở 220Ω → GPIO 2 (ESP32)
2. **Đèn 2**: Chân dương LED (+) → Nối qua điện trở 220Ω → GPIO 22 (ESP32)
3. **Đèn Cảnh Báo**: Chân dương LED (+) → Nối qua điện trở 220Ω → GPIO 19 (ESP32)
4. Tất cả chân âm LED (-) → Nối trực tiếp GND (ESP32)

> ⚠️ **Lưu ý**: Bắt buộc dùng điện trở để bảo vệ LED và ESP32.

---

### 🚪 2. Đấu Cửa Servo Motor (MG995)

#### Vật Liệu:
- Servo Motor MG995
- Nguồn 5V ngoài (adapter 2A trở lên)
- Dây nối

#### Thông Số MG995:
- Điện áp: 4.8V - 7.2V (hoạt động tốt ở 5V)
- Dòng điện: 1-2A khi hoạt động
- Góc quay: 0-180° (hệ thống dùng 0° và 90°)

#### Sơ Đồ Nối Dây:
```
ESP32                    Servo MG995
GPIO 18 (D18) ────────── Signal (Vàng/Cam)
                          |
Nguồn 5V ngoài (+) ─────── VCC (Đỏ)
Nguồn 5V ngoài (-) ─────── GND (Nâu/Đen)
GND ESP32 ──────────────── GND (Nâu/Đen) - chung GND
```

#### Cách Đấu Chi Tiết:

**Bước 1: Nối Signal với ESP32**
- Dây **Signal (Vàng/Cam)** của servo → **GPIO 18** trên ESP32

**Bước 2: Nối Nguồn cho Servo**
- Dây **VCC (Đỏ)** của servo → **Nguồn 5V ngoài (+)** (adapter 2A trở lên)
- **KHÔNG** nối VCC vào ESP32 (ESP32 30 chân không có chân 5V output)

**Bước 3: Nối GND (Quan trọng!)**
- Dây **GND (Nâu/Đen)** của servo → **GND ESP32**
- **GND nguồn ngoài** → **GND ESP32** (nối chung)
- **Tất cả GND phải nối chung**: ESP32, nguồn ngoài, servo

> ⚠️ **QUAN TRỌNG**: 
> - **BẮT BUỘC** nối chung GND: ESP32, nguồn ngoài, servo
> - **KHÔNG** nối VCC servo vào ESP32 (ESP32 30 chân không có 5V output)
> - Chỉ nối Signal và GND với ESP32
> - VCC servo nối trực tiếp với nguồn 5V ngoài

---

### 🌀 3. Đấu Quạt 5V DC (Chỉ BẬT/TẮT)

#### Vật Liệu:
- Quạt DC 5V
- Relay Module 5V (1 kênh)
- Nguồn 5V ngoài (adapter USB hoặc power bank)
- Dây nối

#### Sơ Đồ:
```
ESP32                    Relay Module              Quạt 5V
GPIO 12 (D12) ────────── IN (Signal)
GND ───────────────────── GND ──────────────────── [-] Quạt
                          |
Nguồn 5V ngoài (+) ─────── VCC ──────────────────── COM
                          |
                          NO ───────────────────── [+] Quạt
```

#### Cách Đấu:

**Bước 1: Nối Relay Module với ESP32**
1. IN (Signal) → GPIO 12 (ESP32)
2. VCC → Nguồn 5V ngoài (+)
3. GND → GND (ESP32) - nối chung với GND nguồn ngoài

**Bước 2: Nối Quạt với Relay**
1. COM (Relay) → Nguồn 5V ngoài (+)
2. NO (Relay) → Chân dương quạt (+)
3. Chân âm quạt (-) → GND (ESP32 hoặc nguồn ngoài)

> ⚠️ **Lưu ý**: 
> - Relay chỉ BẬT/TẮT, không điều chỉnh tốc độ được
> - ESP32 30 chân không có chân 5V output → Dùng nguồn ngoài cho relay
> - Nối chung GND: GND ESP32, GND nguồn ngoài, GND relay phải nối chung

---

### 🔧 4. Sơ Đồ Tổng Hợp

```
                    ESP32 Dev Module
    ┌─────────────────────────────────────┐
    │                                     │
    │  GPIO 2  ────[220Ω]─── LED 1       │
    │  GPIO 22 ────[220Ω]─── LED 2       │
    │  GPIO 19 ────[220Ω]─── LED Cảnh Báo │
    │  GPIO 18 ───────────── Servo Signal │
    │  GPIO 12 ───────────── Relay IN     │
    │  GND     ───────────── Tất cả GND   │
    │                                     │
    └─────────────────────────────────────┘
              │
              │
    ┌─────────┴─────────┐
    │                   │
    │  Servo MG995      │  Relay Module
    │  ┌───────────┐   │  ┌───────────┐
    │  │ Signal    │   │  │ IN        │
    │  │ VCC ──┐   │   │  │ VCC ──┐   │
    │  │ GND   │   │   │  │ GND   │   │
    │  └───────┘   │   │  │ COM ──┼───┼─── Quạt (+)
    │              │   │  │ NO ───┼───┼─── Quạt (+)
    │              │   │  └───────┘   │
    │              │   │              │
    │              └───┴──────────────┘
    │                              │
    │                    Nguồn 5V ─┘
    │                    (Ngoài, 2A+)
    │
    └─────────────────── GND ──────────── Quạt (-), Servo GND, LED Cảnh Báo GND
```

---

## ⚙️ Cấu Hình

### File Config

File cấu hình nằm tại `config/config.h`. Nếu chưa có, copy từ `config/config.h.example`.

#### Các Thông Số Quan Trọng:

```cpp
// GPIO Pins
#define LED_PIN 2        // Đèn 1
#define LED2_PIN 22      // Đèn 2
#define WARNING_LED_PIN 19  // Đèn cảnh báo
#define DOOR_PIN 18      // Cửa Servo
#define FAN_PIN 12       // Quạt (Relay)
#define BUTTON_PIN 0     // Nút BOOT

// Server
#define WEB_SERVER_PORT 80
#define SERIAL_BAUD_RATE 115200
```

> 💡 **Lưu ý**: WiFi SSID và Password không cần cấu hình trong code vì hệ thống dùng WiFi Manager.

---

## 🔍 Khắc Phục Sự Cố

### ESP32 Không Kết Nối WiFi

1. **Kiểm tra Serial Monitor** (115200 baud) để xem log
2. **Reset WiFi**: Nhấn giữ nút BOOT khi khởi động
3. **Kiểm tra Access Point**: Tìm WiFi "Thanh Esp32" và kết nối
4. **Kiểm tra mật khẩu WiFi**: Đảm bảo nhập đúng mật khẩu

### Web Interface Không Truy Cập Được

1. **Kiểm tra IP Address** trong Serial Monitor
2. **Kiểm tra cùng mạng WiFi**: Đảm bảo điện thoại/laptop cùng mạng với ESP32
3. **Thử reset ESP32**: Nhấn nút RESET trên ESP32
4. **Kiểm tra firewall**: Tắt firewall tạm thời để test

### Cửa Không Hoạt Động

1. **Kiểm tra nguồn servo**: Đảm bảo nguồn 5V 2A+ đã kết nối
2. **Kiểm tra GND chung**: Đảm bảo GND ESP32, nguồn ngoài, servo nối chung
3. **Kiểm tra dây Signal**: Đảm bảo dây Signal nối đúng GPIO 18
4. **Kiểm tra servo**: Thử servo với code test đơn giản

### Quạt Không Hoạt Động

1. **Kiểm tra relay**: Đảm bảo relay module đã được cấp nguồn 5V
2. **Kiểm tra nguồn quạt**: Đảm bảo nguồn 5V ngoài đủ công suất
3. **Kiểm tra dây nối**: Đảm bảo COM và NO của relay nối đúng
4. **Kiểm tra GPIO**: Đảm bảo GPIO 12 nối đúng IN của relay

### Đèn Cảnh Báo Không Nhấp Nháy

1. **Kiểm tra cửa đã mở**: Đảm bảo cửa đã mở và đợi hơn 10 giây
2. **Kiểm tra GPIO 19**: Đảm bảo đèn cảnh báo nối đúng GPIO 19
3. **Kiểm tra Serial Monitor**: Xem log có cảnh báo không

---

## 📚 Tài Liệu Tham Khảo

- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [WiFiManager Library](https://github.com/tzapu/WiFiManager)
- [ESP32Servo Library](https://github.com/madhephaestus/ESP32Servo)
- [WebSockets Library](https://github.com/Links2004/arduinoWebSockets)

---

## 📝 License

Dự án này được phát triển cho mục đích giáo dục và cá nhân.

---

## 👨‍💻 Tác Giả

**ThanhSmartHome** - Hệ thống điều khiển thông minh ESP32

---

**Chúc bạn sử dụng thành công! 🎉**
