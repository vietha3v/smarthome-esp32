/*
 * Module Quản Lý Thiết Bị
 * Quản lý tất cả các thiết bị (LED, Cửa, Quạt)
 */

#ifndef DEVICES_H
#define DEVICES_H

#include <Arduino.h>
#include "../../config/config.h"

// ========== STRUCT QUẢN LÝ THIẾT BỊ ==========
struct Device {
  int pin;
  bool state;
  String name;
  bool isServo;  // true nếu là servo, false nếu là digital
  bool isPWM;    // true nếu hỗ trợ PWM (quạt)
};

// Danh sách thiết bị
extern Device devices[];
extern const int NUM_DEVICES;

// Biến trạng thái
extern bool doorState;

// Hàm khởi tạo thiết bị
void initDevices();

// Hàm điều khiển thiết bị
void controlDevice(String deviceName, String action);

#endif

