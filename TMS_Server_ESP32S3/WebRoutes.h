#pragma once
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
// LittleFS removed - zero external dependencies, 100% PROGMEM
#include "Config.h"
#include "QueueManager.h"
#include "WebSocketHandler.h"
#include "HtmlTemplates.h"

// Helper to extract accumulated POST body
inline String getRequestBody(AsyncWebServerRequest *request) {
    String body = "";
    if (request->_tempObject != NULL) {
        body = *((String*)request->_tempObject);
        delete (String*)request->_tempObject;
        request->_tempObject = NULL;
    }
    return body;
}

inline void collectRequestBody(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
    if (index == 0) {
        request->_tempObject = new String();
    }
    if (request->_tempObject != NULL) {
        String chunk((char*)data, len);
        ((String*)request->_tempObject)->concat(chunk);
    }
}

inline void setupRoutes(AsyncWebServer &server) {

    // ============================================================
    //  STATIC PAGES (HTML / UI)
    // ============================================================

    // Main Display
    auto serveDisplay = [](AsyncWebServerRequest *request) {
        request->send_P(200, "text/html", DISPLAY_HTML);
    };
    server.on("/", HTTP_GET, serveDisplay);
    server.on("/display", HTTP_GET, serveDisplay);

    // Kiosk / Token Dispenser Page
    server.on("/kiosk", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send_P(200, "text/html", KIOSK_HTML);
    });

    // Doctor / Calling Unit Operator Page
    server.on("/operator", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send_P(200, "text/html", OPERATOR_HTML);
    });

    // Device Admin Page
    server.on("/admin", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send_P(200, "text/html", ADMIN_HTML);
    });

    // Print Token Page
    server.on("/print", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send_P(200, "text/html", PRINT_HTML);
    });

    // Catch-all & Captive Portal
    server.onNotFound([](AsyncWebServerRequest *request) {
        if (request->url().startsWith("/print")) {
            request->send_P(200, "text/html", PRINT_HTML);
            return;
        }
        // Redirect captive portal checks directly to main display
        if (request->url().endsWith("generate_204") ||
            request->url().endsWith("hotspot-detect.html") ||
            request->url().endsWith("ncsi.txt")) {
            request->redirect("http://192.168.4.1/display");
            return;
        }
        request->send_P(200, "text/html", DISPLAY_HTML);
    });

    // ============================================================
    //  REST API ENDPOINTS
    // ============================================================

    // ── POST /generate (Dispenser hardware or kiosk button) ─────
    server.on("/generate", HTTP_POST,
        [](AsyncWebServerRequest *request) {
            String body = getRequestBody(request);
            JsonDocument doc;
            deserializeJson(doc, body);
            String deviceId = doc["device_id"] | "";

            String tok = queueMgr.generateToken(deviceId);
            notifyNewToken(tok);

            JsonDocument resp;
            resp["token"] = tok;
            String out;
            serializeJson(resp, out);
            request->send(200, "application/json", out);
        },
        NULL,
        collectRequestBody
    );

    // ── POST /next (Calling unit calls next patient) ────────────
    server.on("/next", HTTP_POST,
        [](AsyncWebServerRequest *request) {
            String body = getRequestBody(request);
            JsonDocument doc;
            deserializeJson(doc, body);
            String deviceId = doc["device_id"] | "";
            String counter = doc["counter"] | "";

            String outToken, outCounter, outUnitName;
            bool hasWaiting = false;
            queueMgr.callNext(deviceId, counter, outToken, outCounter, outUnitName, hasWaiting);

            if (hasWaiting) {
                notifyServingChanged(outToken, outCounter, outUnitName);
            }

            JsonDocument resp;
            resp["serving"] = outToken;
            resp["token"] = outToken;
            resp["counter"] = outCounter;
            resp["unit_name"] = outUnitName;
            resp["message"] = hasWaiting ? "Called" : "No waiting tokens";

            String out;
            serializeJson(resp, out);
            request->send(200, "application/json", out);
        },
        NULL,
        collectRequestBody
    );

    // ── POST /call_again (Repeat announcement) ──────────────────
    server.on("/call_again", HTTP_POST,
        [](AsyncWebServerRequest *request) {
            String body = getRequestBody(request);
            JsonDocument doc;
            deserializeJson(doc, body);
            String deviceId = doc["device_id"] | "";
            String counter = doc["counter"] | "";

            String outToken, outCounter, outUnitName;
            bool found = queueMgr.callAgain(deviceId, counter, outToken, outCounter, outUnitName);

            if (found && outToken != "---") {
                notifyServingChanged(outToken, outCounter, outUnitName);
            }

            JsonDocument resp;
            resp["serving"] = outToken;
            resp["token"] = outToken;
            resp["counter"] = outCounter;
            resp["unit_name"] = outUnitName;
            resp["message"] = found ? "Repeated" : "No token serving";

            String out;
            serializeJson(resp, out);
            request->send(200, "application/json", out);
        },
        NULL,
        collectRequestBody
    );

    // ── POST /call_specific (Call specific token by number) ──────
    server.on("/call_specific", HTTP_POST,
        [](AsyncWebServerRequest *request) {
            String body = getRequestBody(request);
            JsonDocument doc;
            deserializeJson(doc, body);
            String token = doc["token"] | "";
            String counter = doc["counter"] | "";
            String deviceId = doc["device_id"] | "";

            if (token.length() == 0) {
                request->send(400, "application/json", "{\"error\":\"token is required\"}");
                return;
            }

            String outCounter, outUnitName;
            queueMgr.callSpecific(token, deviceId, counter, outCounter, outUnitName);
            notifyServingChanged(token, outCounter, outUnitName);

            JsonDocument resp;
            resp["token"] = token;
            resp["serving"] = token;
            resp["counter"] = outCounter;
            resp["unit_name"] = outUnitName;
            resp["message"] = "Called";

            String out;
            serializeJson(resp, out);
            request->send(200, "application/json", out);
        },
        NULL,
        collectRequestBody
    );

    // ── POST /reset (Reset all tokens) ───────────────────────────
    server.on("/reset", HTTP_POST, [](AsyncWebServerRequest *request) {
        queueMgr.resetQueue();
        notifyQueueReset();
        request->send(200, "application/json", "{\"message\":\"Queue Reset Successfully\",\"token\":\"000\"}");
    });

    // ── GET /latest (Latest generated token) ─────────────────────
    server.on("/latest", HTTP_GET, [](AsyncWebServerRequest *request) {
        String tok = queueMgr.getLatestToken();
        request->send(200, "application/json", "{\"token\":\"" + tok + "\"}");
    });

    // ── GET /current (Current serving token) ─────────────────────
    server.on("/current", HTTP_GET, [](AsyncWebServerRequest *request) {
        String counterFilter = "";
        if (request->hasParam("counter")) {
            counterFilter = request->getParam("counter")->value();
        }
        String tok, cnt;
        queueMgr.getCurrentServing(counterFilter, tok, cnt);

        JsonDocument resp;
        resp["token"] = tok;
        resp["counter"] = cnt;
        String out;
        serializeJson(resp, out);
        request->send(200, "application/json", out);
    });

    // ── GET /serving_all (All active serving tokens) ─────────────
    server.on("/serving_all", HTTP_GET, [](AsyncWebServerRequest *request) {
        String json = queueMgr.getServingAllJson();
        request->send(200, "application/json", json);
    });

    // ── GET /waiting (List of waiting tokens) ────────────────────
    server.on("/waiting", HTTP_GET, [](AsyncWebServerRequest *request) {
        String json = queueMgr.getWaitingJson();
        request->send(200, "application/json", json);
    });

    // ── GET /api/devices (List of registered devices) ───────────
    server.on("/api/devices", HTTP_GET, [](AsyncWebServerRequest *request) {
        String json = queueMgr.getDevicesJson();
        request->send(200, "application/json", json);
    });

    // ── POST /api/device/register (Device handshake) ─────────────
    server.on("/api/device/register", HTTP_POST,
        [](AsyncWebServerRequest *request) {
            String body = getRequestBody(request);
            JsonDocument doc;
            deserializeJson(doc, body);
            String deviceId = doc["device_id"] | "";
            String deviceType = doc["device_type"] | "calling_unit";

            if (deviceId.length() == 0) {
                request->send(400, "application/json", "{\"error\":\"device_id required\"}");
                return;
            }

            bool isNew = false;
            DeviceItem dev;
            queueMgr.registerDevice(deviceId, deviceType, isNew, dev);
            notifyDevicesUpdated();

            JsonDocument resp;
            resp["device_id"] = dev.deviceId;
            resp["unit_number"] = dev.unitNumber;
            resp["unit_name"] = dev.unitName;
            resp["proceed_text"] = dev.proceedText;
            resp["device_type"] = dev.deviceType;
            resp["is_new"] = isNew;

            String out;
            serializeJson(resp, out);
            request->send(200, "application/json", out);
        },
        NULL,
        collectRequestBody
    );

    // ── POST /api/device/update (Edit name/room) ─────────────────
    server.on("/api/device/update", HTTP_POST,
        [](AsyncWebServerRequest *request) {
            String body = getRequestBody(request);
            JsonDocument doc;
            deserializeJson(doc, body);
            String deviceId = doc["device_id"] | "";
            String unitName = doc["unit_name"] | "";
            String proceedText = doc["proceed_text"] | "";

            if (queueMgr.updateDevice(deviceId, unitName, proceedText)) {
                notifyDevicesUpdated();
                request->send(200, "application/json", "{\"message\":\"Device updated successfully\"}");
            } else {
                request->send(404, "application/json", "{\"error\":\"Device not found\"}");
            }
        },
        NULL,
        collectRequestBody
    );

    // ── POST /api/device/delete ──────────────────────────────────
    server.on("/api/device/delete", HTTP_POST,
        [](AsyncWebServerRequest *request) {
            String body = getRequestBody(request);
            JsonDocument doc;
            deserializeJson(doc, body);
            String deviceId = doc["device_id"] | "";

            if (queueMgr.deleteDevice(deviceId)) {
                notifyDevicesUpdated();
                request->send(200, "application/json", "{\"message\":\"Device deleted successfully\"}");
            } else {
                request->send(404, "application/json", "{\"error\":\"Device not found\"}");
            }
        },
        NULL,
        collectRequestBody
    );

    // ── Device Ping / Heartbeat ──────────────────────────────────
    auto handlePing = [](AsyncWebServerRequest *request) {
        request->send(200, "application/json", "{\"status\":\"ok\"}");
    };
    server.on("/api/device/ping", HTTP_GET, handlePing);
    server.on("/api/device/ping", HTTP_POST, handlePing);

    // ── System Health ────────────────────────────────────────────
    server.on("/health", HTTP_GET, [](AsyncWebServerRequest *request) {
        JsonDocument doc;
        doc["status"] = "healthy";
        doc["uptime_sec"] = millis() / 1000;
        doc["free_heap"] = ESP.getFreeHeap();
        doc["psram_free"] = ESP.getFreePsram();
        String out;
        serializeJson(doc, out);
        request->send(200, "application/json", out);
    });
}
