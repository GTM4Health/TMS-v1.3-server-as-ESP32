// ============================================================
//  GTM4Health Token Management System (TMS)
//  Standalone Local Server Firmware for ESP32-S3 N16R8
//
//  Hardware:
//    - ESP32-S3 (16MB Flash, 8MB Octal PSRAM)
//    - Autonomous SoftAP: "GTM-TMS-SERVER" (192.168.4.1)
//    - Complete Web UI + WebSocket + REST API + NVS Queue Persistence
//
//  Zero External Internet or Wi-Fi Router Required.
// ============================================================

#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include "Config.h"
#include "QueueManager.h"
#include "WebSocketHandler.h"
#include "WebRoutes.h"

// ── Global Server Objects ─────────────────────────────────────
AsyncWebServer server(HTTP_PORT);
AsyncWebSocket ws(WS_ENDPOINT);
DNSServer dnsServer;
QueueManager queueMgr;

// ── Heartbeat Timer ───────────────────────────────────────────
unsigned long lastHeartbeat = 0;

void setup() {
    // 1. Cool Thermal Profile: 160 MHz reduces power by ~40% while maintaining high speed
    setCpuFrequencyMhz(160);

    Serial.begin(115200);
    
    // Wait for native USB Serial
    unsigned long waitStart = millis();
    while (!Serial && (millis() - waitStart < 2500)) {
        delay(10);
    }
    delay(200);

    Serial.println("\n");
    Serial.println("=============================================================");
    Serial.println("   GTM4Health TMS — ESP32-S3 Standalone Server               ");
    Serial.println("=============================================================");
    Serial.printf("[System] CPU Frequency set to %d MHz (Cool & Energy Efficient)\n", getCpuFrequencyMhz());

    // 2. Check PSRAM (N16R8 has 8MB Octal PSRAM)
    if (psramFound()) {
        Serial.printf("[System] PSRAM detected! Total PSRAM: %u bytes\n", ESP.getPsramSize());
    } else {
        Serial.println("[System] PSRAM not enabled in Tools > PSRAM (Set to 'OPI PSRAM').");
    }
    Serial.printf("[System] Free Internal Heap: %u bytes\n", ESP.getFreeHeap());

    // 3. Initialize Queue Manager & NVS Persistence
    queueMgr.begin();

    // 4. Configure Wi-Fi SoftAP with Cool RF Power
    WiFi.mode(WIFI_AP);
    delay(100);

    // Drop transmit power from default 20dBm (100mW) to 13dBm (~20mW).
    // This stops the chip from getting hot while still easily covering 30+ meters!
    WiFi.setTxPower(WIFI_POWER_13dBm);
    WiFi.setSleep(true); // Enable modem sleep when idle
    
    // Start SoftAP (Defaults to 192.168.4.1 with clean internal DHCP)
    bool apStarted = WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, AP_HIDDEN, AP_MAX_CLIENTS);
    if (apStarted) {
        Serial.println("[WiFi AP] SoftAP started successfully!");
        Serial.printf("          SSID:        %s\n", AP_SSID);
        Serial.printf("          Password:    %s\n", AP_PASSWORD);
        Serial.printf("          Server IP:   %s\n", WiFi.softAPIP().toString().c_str());
        Serial.printf("          Max Clients: %d\n", AP_MAX_CLIENTS);
    } else {
        Serial.println("[WiFi AP] ERROR: Failed to start SoftAP!");
    }

    // 5. Start mDNS (allows http://tms.local in addition to http://192.168.4.1)
    if (MDNS.begin("tms")) {
        Serial.println("[mDNS] Active! You can open: http://tms.local");
    }

    // 6. Start Captive Portal DNS Server (redirects unknown hostnames to server IP)
    dnsServer.start(DNS_PORT, "*", AP_IP);
    Serial.println("[DNS] Captive Portal DNS active on port 53.");

    // 7. Attach WebSocket Handler
    ws.onEvent(onWsEvent);
    server.addHandler(&ws);
    Serial.println("[WebSocket] Endpoint active at /ws");

    // 8. Register REST APIs and Web Routes
    setupRoutes(server);
    Serial.println("[Routes] REST API and HTML pages registered.");

    // 9. Start Async Web Server
    server.begin();
    Serial.println("[Server] HTTP Server listening on port 80.");

    Serial.println("=============================================================");
    Serial.println("  SYSTEM READY & RUNNING COOL!");
    Serial.println("  1. Connect your PC / Smart TV / Phone to Wi-Fi: " AP_SSID);
    Serial.println("     Password: " AP_PASSWORD);
    Serial.println("  2. Open browser: http://192.168.4.1/display (or http://tms.local)");
    Serial.println("  3. Turn on Calling Units and Dispensers to auto-connect.");
    Serial.println("=============================================================\n");
}

void loop() {
    // Process Captive DNS queries
    dnsServer.processNextRequest();

    // Clean up closed WebSocket clients
    ws.cleanupClients();

    // Yield CPU slice to FreeRTOS networking tasks and let CPU idle coolly
    delay(5);

    // Heartbeat & Serial Monitor Info every 5 seconds
    unsigned long now = millis();
    if (now - lastHeartbeat >= 5000) {
        lastHeartbeat = now;

        uint8_t stationCount = WiFi.softAPgetStationNum();
        Serial.printf("[Status] Connected Clients: %u | Free Heap: %u B | Uptime: %lu s\n",
                      stationCount, ESP.getFreeHeap(), now / 1000);
    }
}
