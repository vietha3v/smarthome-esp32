/*
 * Module Watchdog Timer - Implementation
 */

#include "modules/watchdog.h"
#include "modules/log.h"
#include <esp_task_wdt.h>

// Khởi tạo Watchdog Timer
void initWatchdog() {
  // Cấu hình watchdog với API mới của ESP32
  esp_task_wdt_config_t wdt_config;
  wdt_config.timeout_ms = WDT_TIMEOUT * 1000;  // 30 giây
  wdt_config.idle_core_mask = 0;
  wdt_config.trigger_panic = true;
  
  esp_task_wdt_init(&wdt_config);
  esp_task_wdt_add(NULL);  // Thêm task hiện tại vào watchdog
  addLog("🛡️ Watchdog Timer đã khởi động (30s timeout)");
}

// Reset Watchdog Timer
void resetWatchdog() {
  esp_task_wdt_reset();
}

