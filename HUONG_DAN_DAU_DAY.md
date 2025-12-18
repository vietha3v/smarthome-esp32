# 🔌 Hướng Dẫn Đấu Dây Thiết Bị Với ESP32

## 📋 Tổng Quan

| Thiết Bị | GPIO | Chức Năng |
|----------|------|-----------|
| **Đèn 1** | GPIO 2 (D2) | Digital Output |
| **Đèn 2** | GPIO 22 (D22) | Digital Output |
| **Cửa 1** | GPIO 5 (D5) | PWM (Servo) |
| **Cửa 2** | GPIO 18 (D18) | PWM (Servo) |
| **Quạt** | GPIO 12 (D12) | PWM |

---

## 💡 1. ĐẤU ĐÈN LED

### Vật Liệu:
- LED
- Điện trở 220Ω - 1kΩ
- Dây nối

### Sơ Đồ:
```
ESP32                    LED
GPIO 2 (D2) ────[220Ω]───[+] LED
                               |
GND ──────────────────────[-] LED
```

### Cách Đấu:
1. **Đèn 1**: Chân dương LED (+) → Nối qua điện trở 220Ω → GPIO 2 (ESP32)
2. **Đèn 2**: Chân dương LED (+) → Nối qua điện trở 220Ω → GPIO 22 (ESP32)
3. **Đèn Cảnh Báo**: Chân dương LED (+) → Nối qua điện trở 220Ω → GPIO 19 (ESP32)
4. Tất cả chân âm LED (-) → Nối trực tiếp GND (ESP32)

---

## 🚪 2. ĐẤU CỬA SERVO MOTOR (MG995)

### Vật Liệu:
- Servo Motor MG995
- Nguồn 5V ngoài (adapter 2A trở lên)
- Dây nối

### Thông Số MG995:
- Điện áp: 4.8V - 7.2V (hoạt động tốt ở 5V)
- Dòng điện: 1-2A khi hoạt động
- Góc quay: 0-180°

### Sơ Đồ Nối Dây:
```
ESP32                    Servo MG995
GPIO 5 (D5) ───────────── Signal (Vàng/Cam)
                          |
Nguồn 5V ngoài (+) ─────── VCC (Đỏ)
Nguồn 5V ngoài (-) ─────── GND (Nâu/Đen)
GND ESP32 ──────────────── GND (Nâu/Đen) - chung GND
```

### Cách Đấu Chi Tiết:

#### Bước 1: Nối Signal với ESP32
- Dây **Signal (Vàng/Cam)** của servo → **GPIO 5** trên ESP32

#### Bước 2: Nối Nguồn cho Servo
- Dây **VCC (Đỏ)** của servo → **Nguồn 5V ngoài (+)** (adapter 2A trở lên)
- **KHÔNG** nối VCC vào ESP32 (ESP32 30 chân không có chân 5V output)

#### Bước 3: Nối GND (Quan trọng!)
- Dây **GND (Nâu/Đen)** của servo → **GND ESP32**
- **GND nguồn ngoài** → **GND ESP32** (nối chung)
- **Tất cả GND phải nối chung**: ESP32, nguồn ngoài, servo

### Lưu Ý:
- ⚠️ **BẮT BUỘC** nối chung GND: ESP32, nguồn ngoài, servo
- ⚠️ **KHÔNG** nối VCC servo vào ESP32 (ESP32 30 chân không có 5V output)
- ✅ Chỉ nối Signal và GND với ESP32
- ✅ VCC servo nối trực tiếp với nguồn 5V ngoài

---

## 🌀 3. ĐẤU QUẠT 5V DC

### ⚠️ QUAN TRỌNG: Chọn Phương Án Phù Hợp

**Có 2 cách đấu quạt:**

1. **Dùng Relay** → Chỉ BẬT/TẮT (không điều chỉnh tốc độ)
2. **Dùng MOSFET/Transistor** → Điều chỉnh tốc độ 0-100% (PWM)

---

### 🔴 PHƯƠNG ÁN 1: Dùng Relay (Chỉ BẬT/TẮT)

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
                          NO ───────────────────── [+] Quạt
                          |
Nguồn 5V ngoài (+) ─────── COM ──────────────────── [+] Quạt
Nguồn 5V ngoài (+) ─────── VCC
Nguồn 5V ngoài (-) ─────── GND (chung với ESP32)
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

#### ⚠️ Lưu Ý:
- **Relay chỉ BẬT/TẮT**, không điều chỉnh tốc độ được
- Code sẽ tự động chuyển sang chế độ digital (HIGH/LOW)
- Slider điều chỉnh tốc độ sẽ không hoạt động

---

### 🟢 PHƯƠNG ÁN 2: Dùng MOSFET/Transistor (Điều Chỉnh Tốc Độ)

#### Vật Liệu:
- Quạt DC 5V
- MOSFET N-channel (IRF540N, IRLZ44N) hoặc Transistor NPN (2N2222, BC547)
- Điện trở 1kΩ (cho MOSFET) hoặc 220Ω (cho Transistor)
- Diode 1N4007 (bảo vệ ngược)
- Nguồn 5V ngoài (adapter USB hoặc power bank)
- Dây nối

#### Sơ Đồ với MOSFET:
```
ESP32                    MOSFET (IRF540N)          Quạt 5V
GPIO 12 (D12) ────[1kΩ]─── Gate (G)
                          |
                          Drain (D) ────[Diode]─── [+] Quạt
                          |              |
Nguồn 5V ngoài (+) ───────┴──────────────┘
                          |
                          Source (S) ──────────── [-] Quạt
                          |
GND ESP32 ────────────────┴─────────────────────── [-] Quạt
GND nguồn ngoài ──────────┘
```

#### Cách Đấu với MOSFET:

**Bước 1: Nối MOSFET với ESP32**
1. GPIO 12 → Điện trở 1kΩ → Gate (G) của MOSFET
2. GND ESP32 → Source (S) của MOSFET
3. GND ESP32 → GND nguồn ngoài (nối chung)

**Bước 2: Nối Quạt và Nguồn**
1. Nguồn 5V ngoài (+) → Drain (D) của MOSFET
2. Drain (D) → Diode 1N4007 (cực dương) → Chân dương quạt (+)
3. Cực âm Diode → Drain (D)
4. Chân âm quạt (-) → Source (S) của MOSFET (hoặc GND chung)

#### Sơ Đồ với Transistor NPN (Đơn giản hơn):
```
ESP32                    Transistor (2N2222)      Quạt 5V
GPIO 12 (D12) ────[220Ω]─── Base (B)
                          |
                          Collector (C) ────[Diode]─── [+] Quạt
                          |                  |
Nguồn 5V ngoài (+) ───────┴──────────────────┘
                          |
                          Emitter (E) ──────────── [-] Quạt
                          |
GND ESP32 ────────────────┴─────────────────────── [-] Quạt
GND nguồn ngoài ──────────┘
```

#### Cách Đấu với Transistor:

**Bước 1: Nối Transistor với ESP32**
1. GPIO 12 → Điện trở 220Ω → Base (B) của Transistor
2. GND ESP32 → Emitter (E) của Transistor
3. GND ESP32 → GND nguồn ngoài (nối chung)

**Bước 2: Nối Quạt và Nguồn**
1. Nguồn 5V ngoài (+) → Collector (C) của Transistor
2. Collector (C) → Diode 1N4007 (cực dương) → Chân dương quạt (+)
3. Cực âm Diode → Collector (C)
4. Chân âm quạt (-) → Emitter (E) của Transistor (hoặc GND chung)

#### ✅ Ưu Điểm:
- **Điều chỉnh tốc độ 0-100%** qua PWM
- Slider trên web hoạt động đúng
- Quạt chạy mượt, không giật

#### ⚠️ Lưu Ý:
- Diode 1N4007 bảo vệ ngược dòng từ quạt
- Nối chung GND: ESP32, nguồn ngoài, quạt
- MOSFET chịu dòng tốt hơn Transistor (dùng cho quạt lớn)

---

## 🔧 4. SƠ ĐỒ TỔNG HỢP

```
                    ESP32 Dev Module
    ┌─────────────────────────────────────┐
    │                                     │
    │  GPIO 2  ────[220Ω]─── LED 1       │
    │  GPIO 22 ────[220Ω]─── LED 2       │
    │  GPIO 5  ───────────── Servo 1 Signal │
    │  GPIO 18 ───────────── Servo 2 Signal │
    │  GPIO 12 ───────────── Relay IN     │
    │  GND     ───────────── Tất cả GND   │
    │                                     │
    └─────────────────────────────────────┘
              │
              │
    ┌─────────┴─────────┐
    │                   │
    │  Servo 1         │  Servo 2         │  Relay Module
    │  ┌───────────┐   │  ┌───────────┐   │  ┌───────────┐
    │  │ Signal    │   │  │ Signal    │   │  │ IN        │
    │  │ VCC ──┐   │   │  │ VCC ──┐   │   │  │ VCC ──┐   │
    │  │ GND   │   │   │  │ GND   │   │   │  │ GND   │   │
    │  └───────┘   │   │  └───────┘   │   │  │ COM ──┼───┼─── Quạt (+)
    │              │   │              │   │  │ NO ───┼───┼─── Quạt (+)
    │              │   │              │   │  └───────┘   │
    │              │   │              │   │              │
    │              │   │              │   └──────────────┘
    │              │   │              │                  │
    │              └───┴──────────────┴──────────────────┘
    │                              │
    │                    Nguồn 5V ─┘
    │                    (Ngoài)
    │
    └─────────────────── GND ──────────── Quạt (-), Servo 1 GND, Servo 2 GND
```

---

## ✅ Kiểm Tra Sau Khi Đấu

- [ ] Đèn 1: Bật/Tắt qua web
- [ ] Đèn 2: Bật/Tắt qua web
- [ ] Đèn Cảnh Báo: Tự động nhấp nháy khi cửa mở > 10s
- [ ] Cửa: Mở/Đóng qua web (0° ↔ 90°)
- [ ] Quạt: Bật/Tắt qua web
- [ ] Khi khởi động: Cửa tự động đóng, Quạt tự động tắt

---

## 📝 Lưu Ý

1. Tắt nguồn trước khi đấu dây
2. Kiểm tra cực dương/âm trước khi nối
3. Dùng điện trở bảo vệ cho LED
4. ESP32 30 chân không có chân 5V output → Dùng nguồn ngoài cho servo và relay
5. Nối chung GND: GND ESP32, GND nguồn ngoài, GND servo, GND relay phải nối chung
