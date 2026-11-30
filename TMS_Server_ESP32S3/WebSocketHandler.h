#pragma once
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include "Config.h"

extern AsyncWebSocket ws;

inline void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
    switch (type) {
        case WS_EVT_CONNECT:
            Serial.printf("[WebSocket] Client #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
            break;
        case WS_EVT_DISCONNECT:
            Serial.printf("[WebSocket] Client #%u disconnected\n", client->id());
            break;
        case WS_EVT_DATA:
            // Client data received (optional ping/pong or client action)
            break;
        case WS_EVT_PONG:
        case WS_EVT_ERROR:
            break;
    }
}

inline void broadcastWsEvent(const String &jsonMsg) {
    ws.textAll(jsonMsg);
}

inline void notifyNewToken(const String &token) {
    JsonDocument doc;
    doc["event"] = "new_token";
    doc["token"] = token;
    String out;
    serializeJson(doc, out);
    broadcastWsEvent(out);
}

inline void notifyServingChanged(const String &token, const String &counter, const String &unitName) {
    JsonDocument doc;
    doc["event"] = "serving_changed";
    doc["token"] = token;
    doc["counter"] = counter;
    doc["unit_name"] = unitName;
    String out;
    serializeJson(doc, out);
    broadcastWsEvent(out);
}

inline void notifyQueueReset() {
    JsonDocument doc;
    doc["event"] = "queue_reset";
    String out;
    serializeJson(doc, out);
    broadcastWsEvent(out);
}

inline void notifyDevicesUpdated() {
    JsonDocument doc;
    doc["event"] = "devices_updated";
    String out;
    serializeJson(doc, out);
    broadcastWsEvent(out);
}
