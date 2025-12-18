# 🌀 Sơ Đồ Nối Quạt DC 5V

## 📌 GPIO 12 (FAN_PIN) - Quạt thông gió

---

## ⚠️ QUAN TRỌNG

**ESP32 KHÔNG có chân 5V OUTPUT!**
- Chân 5V trên ESP32 là INPUT (nhận nguồn từ USB)
- GPIO chỉ có thể điều khiển tín hiệu HIGH/LOW (3.3V)
- GPIO không thể cấp nguồn cho quạt

**✅ CÁCH ĐÚNG: Dùng Relay Module 5V**

---

## 🔧 Vật Liệu Cần Thiết

- ✅ 1 Quạt DC 5V (quạt máy tính, quạt nhỏ)
- ✅ 1 Relay Module 5V (1 kênh)
- ✅ 1 Nguồn ngoài 5V (adapter USB hoặc power bank)
- ✅ Dây nối (jumper wires)

---

## 📐 Sơ Đồ Nối Dây

```
  ┌─────────────────┐         ┌──────────────┐
  │      ESP32      │         │ Relay Module │
  │                 │         │    5V        │
  │  GPIO 12 (D12)  │─────────┤ IN            │
  │                 │         │              │
  │  5V (INPUT)     │         │              │
  │  (KHÔNG DÙNG)   │         │              │
  │                 │         │              │
  │  GND            │─────────┤ GND           │
  └─────────────────┘         └──────┬───────┘
                                      │
                               ┌──────┴──────┐
                               │   Relay      │
                               │              │
                               │  COM ────────┼───┐
                               │  NO ─────────┼───┼───┐
                               └─────────────┘   │   │
                                                  │   │
                        ┌─────────────────────────┴───┴───┐
                        │    Nguồn Ngoài 5V                │
                        │    (Adapter USB/Power Bank)      │
                        │                                  │
                        │    5V (+) ──────────────────────┼───┐
                        │    GND (-) ──────────────────────┼───┼───┐
                        └──────────────────────────────────┘   │   │
                                                               │   │
                        ┌──────────────────────────────────────┴───┴───┐
                        │         Quạt DC 5V                          │
                        │                                              │
                        │  Dây ĐỎ (+) ←───────────────────────────────┘
                        │  Dây ĐEN (-) ──→ GND (chung với ESP32)
                        └──────────────────────────────────────────────┘
```

---

## 🔌 Cách Nối Chi Tiết

### BƯỚC 1: Nối Relay Module với ESP32
- GPIO 12 ──→ IN của Relay Module
- GND ESP32 ──→ GND của Relay Module
- **KHÔNG nối 5V ESP32** (chân 5V là INPUT, không phải OUTPUT)

### BƯỚC 2: Nối Nguồn Ngoài 5V
- Nguồn ngoài 5V (+) ──→ COM của Relay
- Nguồn ngoài 5V (-) ──→ GND (chung với ESP32)

### BƯỚC 3: Nối Quạt
- Dây ĐỎ của quạt ──→ NO của Relay
- Dây ĐEN của quạt ──→ GND (chung với ESP32 và nguồn)

---

## 💡 Lưu Ý Quan Trọng

✅ **ESP32 chỉ điều khiển Relay (tín hiệu 3.3V)**  
✅ **Relay sẽ đóng/mở để cấp nguồn 5V cho quạt**  
✅ **Nguồn 5V phải từ adapter ngoài, KHÔNG phải từ ESP32**

### 🔍 Nhận Diện Relay Module:
- **IN** - Tín hiệu điều khiển (nối GPIO 12)
- **VCC** - Nguồn cho relay (5V) - **KHÔNG CẦN** nếu relay tự cấp nguồn
- **GND** - Mass (nối GND ESP32)
- **COM** - Cực chung của relay
- **NO** - Cực thường mở (Normally Open)
- **NC** - Cực thường đóng (Normally Closed) - **KHÔNG DÙNG**

### 🔍 Cách Hoạt Động:
- GPIO 12 = HIGH → Relay đóng → Quạt BẬT
- GPIO 12 = LOW → Relay mở → Quạt TẮT

---

## ✅ Sau Khi Nối Xong

1. Upload code `wifi_control.ino`
2. Mở Serial Monitor (115200 baud)
3. Vào web IP của ESP32
4. Nhấn **"BẬT QUẠT"** để test

---

## 🔧 Code Đã Sẵn Sàng

Code trong `wifi_control.ino` đã có sẵn:
- `FAN_PIN 12` - GPIO 12
- `handleFanOn()` - Bật quạt (GPIO 12 = HIGH)
- `handleFanOff()` - Tắt quạt (GPIO 12 = LOW)

---

## 📸 Hình Ảnh Tham Khảo

Nếu có thể, chụp ảnh mạch nối để kiểm tra:
- Transistor nối đúng chân
- Diode nối đúng cực
- Quạt nối đúng dây ĐỎ/ĐEN

