/*
 * Module WebSocket
 * Xử lý WebSocket communication
 */

#ifndef WEBSOCKET_H
#define WEBSOCKET_H

#include <WebSocketsServer.h>

extern WebSocketsServer webSocket;

// Khởi tạo WebSocket
void initWebSocket();

// Xử lý WebSocket events
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length);

// Gửi trạng thái đến tất cả clients
void broadcastStatus();

// Loop WebSocket (gọi trong loop chính)
void loopWebSocket();

#endif

