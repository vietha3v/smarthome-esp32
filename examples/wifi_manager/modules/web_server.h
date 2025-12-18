/*
 * Module Web Server
 * Xử lý HTTP requests và HTML pages
 */

#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include <Arduino.h>
#include <WebServer.h>

extern WebServer server;

// Khởi tạo Web Server
void initWebServer();

// Loop Web Server (gọi trong loop chính)
void loopWebServer();

// HTML Pages
String getHTML();
String getLogHTML();
String getResetHTML();

// Handlers
void handleRoot();
void handleLog();
void handleReset();
void handleResetConfirm();
void handleNotFound();

#endif

