/*
 * Module Web Server - Implementation
 */

#include "modules/web_server.h"
#include "modules/devices.h"
#include "modules/door.h"
#include "modules/log.h"
#include "modules/websocket.h"
#include <WiFi.h>
#include <WiFiManager.h>
#include <Arduino.h>
#include <esp_system.h>

// Web Server
WebServer server(WEB_SERVER_PORT);

// WiFi Manager (cần cho reset)
extern WiFiManager wifiManager;

// HTML Trang Chủ
String getHTML() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>ThanhSmartHome Control</title>";
  html += "<style>";
  html += "@import url('https://fonts.googleapis.com/css2?family=Roboto:wght@400;500;700&display=swap');";
  html += "body { font-family: 'Roboto', 'Segoe UI', Arial, sans-serif; text-align: center; margin: 50px; background: #f5f5f5; }";
  html += ".container { background: white; padding: 30px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); max-width: 600px; margin: 0 auto; }";
  html += ".button { background-color: #4CAF50; border: none; color: white; padding: 15px 32px; text-align: center; text-decoration: none; display: inline-block; font-size: 16px; margin: 4px 2px; cursor: pointer; border-radius: 5px; }";
  html += ".button-off { background-color: #f44336; }";
  html += ".status { margin: 20px 0; padding: 15px; background: #e8f5e9; border-radius: 5px; }";
  html += "h1 { color: #333; }";
  html += "</style></head><body>";
  html += "<div class='container'>";
  html += "<h1>🏠 ThanhSmartHome Control</h1>";
  html += "<p>IP: " + WiFi.localIP().toString() + "</p>";
  
  // LED 1
  html += "<div class='status'>";
  html += "<p>💡 Đèn 1 (GPIO 2): <strong id='led-status'>TẮT</strong></p>";
  html += "<button class='button' onclick=\"ws.send('led:on')\">BẬT ĐÈN 1</button>";
  html += "<button class='button button-off' onclick=\"ws.send('led:off')\">TẮT ĐÈN 1</button>";
  html += "</div>";
  
  // LED 2
  html += "<div class='status'>";
  html += "<p>💡 Đèn 2 (GPIO 22): <strong id='led2-status'>TẮT</strong></p>";
  html += "<button class='button' onclick=\"ws.send('led2:on')\">BẬT ĐÈN 2</button>";
  html += "<button class='button button-off' onclick=\"ws.send('led2:off')\">TẮT ĐÈN 2</button>";
  html += "</div>";
  
  // Cửa
  html += "<div class='status'>";
  html += "<p>🚪 Cửa (GPIO 18): <strong id='door-status'>ĐÓNG</strong></p>";
  html += "<p id='door-warning' style='color: #f44336; font-weight: bold; display: none;'>⚠️ CẢNH BÁO: Cửa đã mở quá 10 giây!</p>";
  html += "<button class='button' onclick=\"ws.send('door:open')\">MỞ CỬA</button>";
  html += "<button class='button button-off' onclick=\"ws.send('door:close')\">ĐÓNG CỬA</button>";
  html += "</div>";
  
  // Quạt
  html += "<div class='status'>";
  html += "<p>🌀 Quạt (GPIO 12): <strong id='fan-status'>TẮT</strong></p>";
  html += "<button class='button' onclick=\"ws.send('fan:on')\">BẬT QUẠT</button>";
  html += "<button class='button button-off' onclick=\"ws.send('fan:off')\">TẮT QUẠT</button>";
  html += "</div>";
  
  // Nút Reset WiFi
  html += "<div class='status'>";
  html += "<p>⚙️ Cấu Hình WiFi</p>";
  html += "<p style='font-size: 12px; color: #666;'>Nhấn để đổi WiFi hoặc reset cấu hình</p>";
  html += "<a href='/reset'><button class='button' style='background-color: #ff9800;'>🔄 ĐỔI WIFI / RESET</button></a>";
  html += "<p style='font-size: 11px; color: #999; margin-top: 10px;'>Hoặc nhấn giữ nút BOOT khi khởi động ESP32</p>";
  html += "<p style='font-size: 10px; color: #f44336; margin-top: 5px;'>⚠️ Reset yêu cầu nhập mã xác nhận</p>";
  html += "</div>";
  
  // Nút xem log
  html += "<div class='status'>";
  html += "<a href='/log'><button class='button' style='background-color: #2196F3;'>📋 XEM LOG</button></a>";
  html += "</div>";
  
  html += "</div>";
  
  // JavaScript cho WebSocket
  html += "<script>";
  html += "const ws = new WebSocket('ws://' + window.location.hostname + ':81');";
  html += "";
  html += "ws.onopen = () => {";
  html += "  console.log('✅ WebSocket connected');";
  html += "  ws.send('getStatus');";
  html += "};";
  html += "";
  html += "ws.onmessage = (event) => {";
  html += "  const msg = event.data;";
  html += "  if(msg.startsWith('status:')) {";
  html += "    const status = msg.substring(7);";
  html += "    const devices = status.split(',');";
  html += "    devices.forEach(device => {";
  html += "      const [name, value] = device.split(':');";
  html += "      if(name === 'warning') {";
  html += "        const warningEl = document.getElementById('door-warning');";
  html += "        if(warningEl) warningEl.style.display = (value === '1') ? 'block' : 'none';";
  html += "      } else {";
  html += "        updateStatus(name, value === '1');";
  html += "      }";
  html += "    });";
  html += "  }";
  html += "};";
  html += "";
  html += "ws.onerror = (error) => console.error('WebSocket error:', error);";
  html += "";
  html += "ws.onclose = () => {";
  html += "  console.log('WebSocket closed. Reconnecting...');";
  html += "  setTimeout(() => location.reload(), 2000);";
  html += "};";
  html += "";
  html += "function updateStatus(device, state) {";
  html += "  const map = {";
  html += "    'led': {el: 'led-status', on: 'BẬT', off: 'TẮT'},";
  html += "    'led2': {el: 'led2-status', on: 'BẬT', off: 'TẮT'},";
  html += "    'door': {el: 'door-status', on: 'MỞ', off: 'ĐÓNG'},";
  html += "    'fan': {el: 'fan-status', on: 'BẬT', off: 'TẮT'}";
  html += "  };";
  html += "  const info = map[device];";
  html += "  if(info) document.getElementById(info.el).textContent = state ? info.on : info.off;";
  html += "}";
  html += "</script>";
  
  html += "</body></html>";
  return html;
}

// HTML Trang Log
String getLogHTML() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>📋 Log Monitor - ThanhSmartHome</title>";
  html += "<style>";
  html += "@import url('https://fonts.googleapis.com/css2?family=Roboto+Mono:wght@400;500&display=swap');";
  html += "body { font-family: 'Roboto Mono', monospace; background: #1e1e1e; color: #d4d4d4; margin: 0; padding: 20px; }";
  html += ".container { max-width: 1200px; margin: 0 auto; }";
  html += "h1 { color: #4CAF50; margin-bottom: 10px; }";
  html += ".header { display: flex; justify-content: space-between; align-items: center; margin-bottom: 20px; }";
  html += ".button { background-color: #4CAF50; border: none; color: white; padding: 10px 20px; text-decoration: none; border-radius: 5px; cursor: pointer; }";
  html += ".button:hover { background-color: #45a049; }";
  html += ".log-container { background: #252526; border: 1px solid #3e3e42; border-radius: 5px; padding: 15px; height: 70vh; overflow-y: auto; }";
  html += ".log-entry { padding: 5px 0; border-bottom: 1px solid #2d2d30; font-size: 13px; }";
  html += ".log-entry:last-child { border-bottom: none; }";
  html += ".status { color: #4CAF50; }";
  html += ".error { color: #f44336; }";
  html += ".info { color: #2196F3; }";
  html += ".warning { color: #ff9800; }";
  html += "</style></head><body>";
  html += "<div class='container'>";
  html += "<div class='header'>";
  html += "<h1>📋 Log Monitor</h1>";
  html += "<a href='/' class='button'>🏠 Về Trang Chủ</a>";
  html += "</div>";
  html += "<div class='log-container' id='logContainer'>";
  html += "<div class='log-entry status'>Đang kết nối...</div>";
  html += "</div>";
  html += "</div>";
  
  // JavaScript cho WebSocket
  html += "<script>";
  html += "const ws = new WebSocket('ws://' + window.location.hostname + ':81');";
  html += "const logContainer = document.getElementById('logContainer');";
  html += "";
  html += "ws.onopen = () => {";
  html += "  addLog('✅ Kết nối WebSocket thành công', 'status');";
  html += "  ws.send('getLogs');";
  html += "};";
  html += "";
  html += "ws.onmessage = (event) => {";
  html += "  const msg = event.data;";
  html += "  if(msg.startsWith('log:')) {";
  html += "    const logText = msg.substring(4);";
  html += "    let className = 'info';";
  html += "    if(logText.includes('✅') || logText.includes('BẬT') || logText.includes('MỞ')) className = 'status';";
  html += "    else if(logText.includes('❌') || logText.includes('TẮT') || logText.includes('ĐÓNG')) className = 'error';";
  html += "    else if(logText.includes('⚠️') || logText.includes('WARN')) className = 'warning';";
  html += "    addLog(logText, className);";
  html += "  }";
  html += "};";
  html += "";
  html += "ws.onerror = (error) => addLog('❌ WebSocket error', 'error');";
  html += "";
  html += "ws.onclose = () => {";
  html += "  addLog('⚠️ Mất kết nối. Đang thử kết nối lại...', 'warning');";
  html += "  setTimeout(() => location.reload(), 2000);";
  html += "};";
  html += "";
  html += "function addLog(text, className = 'info') {";
  html += "  const entry = document.createElement('div');";
  html += "  entry.className = 'log-entry ' + className;";
  html += "  entry.textContent = text;";
  html += "  logContainer.appendChild(entry);";
  html += "  logContainer.scrollTop = logContainer.scrollHeight;";
  html += "}";
  html += "</script>";
  
  html += "</body></html>";
  return html;
}

// HTML Trang Reset
String getResetHTML() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>Xác Nhận Reset WiFi</title>";
  html += "<style>";
  html += "@import url('https://fonts.googleapis.com/css2?family=Roboto:wght@400;500;700&display=swap');";
  html += "body { font-family: 'Roboto', 'Segoe UI', Arial, sans-serif; text-align: center; margin: 50px; background: #f5f5f5; }";
  html += ".container { background: white; padding: 30px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); max-width: 400px; margin: 0 auto; }";
  html += ".warning { background: #fff3cd; border: 2px solid #ffc107; padding: 15px; border-radius: 5px; margin: 20px 0; color: #856404; }";
  html += "input { width: 100%; padding: 12px; font-size: 18px; text-align: center; letter-spacing: 5px; border: 2px solid #ddd; border-radius: 5px; margin: 10px 0; }";
  html += ".button { background-color: #f44336; border: none; color: white; padding: 15px 32px; text-align: center; text-decoration: none; display: inline-block; font-size: 16px; margin: 10px 5px; cursor: pointer; border-radius: 5px; width: 100%; }";
  html += ".button-cancel { background-color: #757575; }";
  html += "h1 { color: #f44336; }";
  html += "</style></head><body>";
  html += "<div class='container'>";
  html += "<h1>⚠️ Xác Nhận Reset WiFi</h1>";
  html += "<div class='warning'>";
  html += "<p><strong>⚠️ CẢNH BÁO:</strong></p>";
  html += "<p>Hành động này sẽ xóa cấu hình WiFi hiện tại và khởi động lại ESP32.</p>";
  html += "</div>";
  html += "<form action='/reset/confirm' method='POST'>";
  html += "<p>Nhập mã xác nhận: <strong>000000</strong></p>";
  html += "<input type='text' name='code' placeholder='000000' maxlength='6' pattern='[0-9]{6}' required autofocus>";
  html += "<button type='submit' class='button'>🔄 XÁC NHẬN RESET</button>";
  html += "</form>";
  html += "<a href='/'><button class='button button-cancel'>❌ HỦY</button></a>";
  html += "</div></body></html>";
  return html;
}

// Handlers
void handleRoot() {
  server.send(200, "text/html", getHTML());
}

void handleLog() {
  server.send(200, "text/html", getLogHTML());
}

void handleReset() {
  addLog("🔒 Yêu cầu reset WiFi - Hiển thị trang xác nhận");
  server.send(200, "text/html", getResetHTML());
}

void handleResetConfirm() {
  if (server.hasArg("code")) {
    String code = server.arg("code");
    
    if (code == "000000") {
      addLog("✅ Mã xác nhận đúng - Đang reset WiFi...");
      server.send(200, "text/html", 
        "<html><head><meta charset='UTF-8'><meta http-equiv='refresh' content='5;url=/'></head><body style='font-family: Arial; text-align: center; padding: 50px;'>"
        "<h1>✅ Đang reset WiFi...</h1>"
        "<p>ESP32 sẽ khởi động lại và tạo Access Point 'Thanh Esp32'.</p>"
        "<p>Vui lòng đợi...</p>"
        "</body></html>");
      
      delay(1000);
      wifiManager.resetSettings();
      esp_restart();
    } else {
      addLog("❌ Mã xác nhận sai: " + code);
      String html = getResetHTML();
      html.replace("<div class='container'>", "<div class='container'><div style='background: #ffebee; color: #c62828; padding: 15px; border-radius: 5px; margin-bottom: 20px;'>❌ Mã xác nhận sai! Vui lòng nhập lại.</div>");
      server.send(200, "text/html", html);
    }
  } else {
    handleReset();
  }
}

void handleNotFound() {
  server.send(404, "text/plain", "Not Found");
}

// Khởi tạo Web Server
void initWebServer() {
  server.on("/", handleRoot);
  server.on("/log", handleLog);
  server.on("/reset", handleReset);
  server.on("/reset/confirm", HTTP_POST, handleResetConfirm);
  server.onNotFound(handleNotFound);
  
  server.begin();
}

// Loop Web Server
void loopWebServer() {
  server.handleClient();
}

