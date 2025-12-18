# ThanhOceanPark - ESP32 Control Project

Dự án điều khiển thiết bị ESP32 qua WiFi và Bluetooth.

## Cấu trúc

```
.
├── README.md
├── config/
│   ├── config.h.example    # Template cấu hình
│   └── config.h            # Cấu hình WiFi (tạo từ example)
└── examples/
    ├── basic_control/      # Điều khiển GPIO cơ bản
    ├── wifi_control/       # Điều khiển qua WiFi
    └── bluetooth_control/  # Điều khiển qua Bluetooth BLE
```

## Setup

1. Copy config: `cp config/config.h.example config/config.h`
2. Điền WiFi vào `config/config.h`
3. Mở file `.ino` trong Arduino IDE
4. Chọn board: ESP32 Dev Module
5. Upload code

## Code Examples

- `examples/basic_control/` - GPIO control (LED, button, sensor)
- `examples/wifi_control/` - Web server control via WiFi
- `examples/bluetooth_control/` - BLE control for mobile apps
- `examples/blynk_control/` - Blynk Cloud control (https://blynk.cloud/)

## Blynk Cloud Setup

1. Tạo account tại https://blynk.cloud/
2. Tạo device mới và lấy Auth Token
3. Điền token vào `config/config.h`: `BLYNK_AUTH_TOKEN`
4. Cài thư viện Blynk: Tools -> Manage Libraries -> "Blynk" -> Install
5. Upload code `examples/blynk_control/blynk_control.ino`
6. Mở Blynk app và điều khiển thiết bị

**Virtual Pins:**
- V0: Điều khiển LED (Button/Switch)
- V1: Trạng thái LED (LED widget)
- V2: Điều khiển Relay (Button/Switch)
- V3: Trạng thái Relay (LED widget)
- V4: Giá trị cảm biến (Gauge/Chart)
- V5: RSSI WiFi signal (Gauge)
