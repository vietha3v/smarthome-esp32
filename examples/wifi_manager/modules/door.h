/*
 * Module Quản Lý Cửa và Cảnh Báo
 * Xử lý servo cửa và cảnh báo khi mở quá lâu
 */

#ifndef DOOR_H
#define DOOR_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "modules/devices.h"
#include "../../config/config.h"

// ========== SERVO MOTOR ==========
extern Servo doorServo;
#define DOOR_CLOSE_ANGLE 0
#define DOOR_OPEN_ANGLE 90

// ========== CẢNH BÁO CỬA MỞ QUÁ LÂU ==========
#define DOOR_WARNING_TIME 10000  // 10 giây (milliseconds)
extern unsigned long doorOpenTime;
extern bool doorWarningActive;
extern unsigned long lastWarningBlink;
extern bool warningLedState;

// Hàm khởi tạo cửa
void initDoor();

// Hàm kiểm tra cảnh báo cửa
void checkDoorWarning();

// Hàm điều khiển cửa (override từ devices)
void controlDoor(String action);

#endif

