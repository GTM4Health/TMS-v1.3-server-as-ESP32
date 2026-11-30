// ============================================================
//  GTM4Health TMS — Unit-2 : Calling Unit (Push-Button Only)
//
//  Hardware:
//    ESP32 / ESP32-S3
//    Physical Buttons (momentary push — one leg -> GPIO, other -> GND):
//      CALL NEXT  -> GPIO 15  (INPUT_PULLUP)
//      CALL AGAIN -> GPIO 13  (INPUT_PULLUP)
//      RESET      -> GPIO 5   (INPUT_PULLUP, hold 5 s to confirm)
//
//  Button Behaviour:
//    NEXT (GPIO 15)  : Short press -> Call next token in queue (POST /next)
//                      Hold 10 s   -> Clear saved WiFi & enter AP setup mode
//    AGAIN (GPIO 13) : Short press -> Repeat last called token (POST /call_again)
//    RESET (GPIO 5)  : Hold 5 s    -> Reset entire queue (POST /reset)
// ============================================================

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>

// ── Default Server & AP Configuration ─────────────────────────
const char* DEFAULT_SSID     = "GTM-TMS-SERVER";
const char* DEFAULT_PASS     = "12345678";
const char* DEFAULT_SERVER   = "http://192.168.4.1";

String ssid        = DEFAULT_SSID;
String password    = DEFAULT_PASS;
String serverURL   = DEFAULT_SERVER;
String unitName    = "Calling Unit 1";
String proceedText = "Room 1";

// ── Web / DNS (Captive Portal for WiFi Setup if ever needed) ──
WebServer webServer(80);
DNSServer dnsServer;
const byte DNS_PORT = 53;
Preferences preferences;
bool apMode = false;

// ── Physical Push Button Pins ─────────────────────────────────
const int nextButton  = 15;
const int againButton = 13;
const int resetButton = 5;

// Debounce & timing trackers
unsigned long nextPressStart  = 0;
unsigned long againPressStart = 0;
unsigned long resetPressStart = 0;
unsigned long lastPingTime    = 0;

bool lastNextState  = HIGH;
bool lastAgainState = HIGH;
bool lastResetState = HIGH;

// ── Read Unique Hardware MAC ──────────────────────────────────
String getDeviceMAC() {
    uint8_t mac[6];
    WiFi.macAddress(mac);
    char macStr[18];
    snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return String(macStr);
}

// ── NVS Preferences Storage ───────────────────────────────────
void saveWiFi() {
    preferences.begin("tms_caller", false);
    preferences.putString("ssid", ssid);
    preferences.putString("password", password);
    preferences.putString("server", serverURL);
    preferences.end();
}

bool loadWiFi() {
    preferences.begin("tms_caller", true);
    String s = preferences.getString("ssid", "");
    String p = preferences.getString("password", "");
    String u = preferences.getString("server", "");
    preferences.end();

    if (s.length() > 0) {
        ssid      = s;
        password  = p;
        serverURL = u;
        return true;
    }
    ssid      = DEFAULT_SSID;
    password  = DEFAULT_PASS;
    serverURL = DEFAULT_SERVER;
    return true;
}

void clearWiFi() {
    preferences.begin("tms_caller", false);
    preferences.clear();
    preferences.end();
    ssid      = DEFAULT_SSID;
    password  = DEFAULT_PASS;
    serverURL = DEFAULT_SERVER;
}

// ── Connect to Wi-Fi ──────────────────────────────────────────
void connectWiFi() {
    Serial.printf("\n[WiFi] Connecting to %s ...\n", ssid.c_str());
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);

    if (password.length() > 0) {
        WiFi.begin(ssid.c_str(), password.c_str());
    } else {
        WiFi.begin(ssid.c_str());
    }

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 25) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("\n[WiFi] Connected! IP: %s\n", WiFi.localIP().toString().c_str());
        Serial.printf("[Server] Target URL: %s\n", serverURL.c_str());
    } else {
        Serial.println("\n[WiFi] Connection timeout.");
    }
}

// ── Setup AP Portal ───────────────────────────────────────────
const char setupPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head><meta charset="UTF-8"><title>TMS Calling Unit Setup</title>
<style>
body{font-family:Arial;padding:20px;background:#eef6fb;display:flex;justify-content:center;}
.box{background:white;padding:30px;border-radius:10px;max-width:380px;width:100%;box-shadow:0 4px 16px rgba(0,0,0,.1);}
h2{color:#0b4f7c;margin-top:0;}
input{width:100%;padding:10px;margin:8px 0;box-sizing:border-box;}
button{width:100%;padding:12px;background:#0b4f7c;color:white;border:none;font-weight:bold;margin-top:15px;border-radius:6px;}
</style>
</head>
<body>
<div class="box">
  <h2>TMS Calling Unit Setup</h2>
  <form action="/save" method="GET">
    <label>WiFi SSID</label>
    <input type="text" name="ssid" value="GTM-TMS-SERVER" required>
    <label>Password</label>
    <input type="password" name="password" value="Password@123">
    <label>Server URL</label>
    <input type="text" name="server" value="http://192.168.4.1" required>
    <button type="submit">Save & Restart</button>
  </form>
</div>
</body>
</html>
)rawliteral";

void startAP() {
    apMode = true;
    WiFi.mode(WIFI_AP);
    String apSSID = "TMS-Caller-" + getDeviceMAC().substring(12);
    WiFi.softAP(apSSID.c_str());
    dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());

    webServer.on("/", HTTP_GET, []() {
        webServer.send_P(200, "text/html", setupPage);
    });

    webServer.on("/save", HTTP_GET, []() {
        if (webServer.hasArg("ssid") && webServer.hasArg("server")) {
            ssid      = webServer.arg("ssid");
            password  = webServer.arg("password");
            serverURL = webServer.arg("server");
            saveWiFi();
            webServer.send(200, "text/html", "<h3>Saved! Restarting...</h3>");
            delay(1000);
            ESP.restart();
        }
    });

    webServer.begin();
    Serial.printf("[AP] Setup portal active at SSID: %s\n", apSSID.c_str());
}

// ── HTTP API Actions (NEXT / AGAIN / RESET) ───────────────────
String apiPost(const String& endpoint) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[Error] No WiFi connection! Attempting reconnect...");
        connectWiFi();
        if (WiFi.status() != WL_CONNECTED) return "";
    }

    HTTPClient http;
    http.setTimeout(3500);
    String url = serverURL + endpoint;

    String body = "{\"device_id\":\"" + getDeviceMAC() + "\"}";
    Serial.printf("[POST] %s | %s", url.c_str(), body.c_str());

    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    int code = http.POST(body);
    Serial.printf(" -> Code: %d\n", code);

    String resp = (code > 0) ? http.getString() : "";
    http.end();
    return resp;
}

void doCallNext() {
    Serial.println("\n>>> ACTION: CALL NEXT PATIENT");
    String resp = apiPost("/next");
    if (resp.length() > 0) {
        Serial.println("[Response] " + resp);
    }
}

void doCallAgain() {
    Serial.println("\n>>> ACTION: REPEAT CALL (CALL AGAIN)");
    String resp = apiPost("/call_again");
    if (resp.length() > 0) {
        Serial.println("[Response] " + resp);
    }
}

void doResetQueue() {
    Serial.println("\n>>> ACTION: RESET ENTIRE QUEUE");
    String resp = apiPost("/reset");
    if (resp.length() > 0) {
        Serial.println("[Response] " + resp);
    }
}

// ── Background Device Heartbeat & Registration ───────────────
void sendPing() {
    if (WiFi.status() != WL_CONNECTED) return;
    HTTPClient http;
    http.setTimeout(2500);
    http.begin(serverURL + "/api/device/register");
    http.addHeader("Content-Type", "application/json");

    String body = "{\"device_id\":\"" + getDeviceMAC() + "\",\"device_type\":\"calling_unit\"}";
    int code = http.POST(body);
    if (code == 200) {
        String payload = http.getString();
        JsonDocument doc;
        if (!deserializeJson(doc, payload)) {
            unitName    = doc["unit_name"] | unitName;
            proceedText = doc["proceed_text"] | proceedText;
        }
    }
    http.end();
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    pinMode(nextButton,  INPUT_PULLUP);
    pinMode(againButton, INPUT_PULLUP);
    pinMode(resetButton, INPUT_PULLUP);

    Serial.println("\n=========================================");
    Serial.println("  GTM4Health TMS — Doctor Calling Unit    ");
    Serial.printf("  Hardware MAC: %s\n", getDeviceMAC().c_str());
    Serial.println("  GPIO 15 (Next) | GPIO 13 (Again) | GPIO 5 (Reset)");
    Serial.println("=========================================");

    loadWiFi();
    connectWiFi();

    if (WiFi.status() == WL_CONNECTED) {
        sendPing();
    }
}

void loop() {
    if (apMode) {
        dnsServer.processNextRequest();
        webServer.handleClient();
        return;
    }

    // Auto-reconnect if WiFi drops
    if (WiFi.status() != WL_CONNECTED && millis() - lastPingTime > 15000) {
        lastPingTime = millis();
        connectWiFi();
    }

    // Heartbeat every 25 seconds
    if (millis() - lastPingTime >= 25000) {
        lastPingTime = millis();
        sendPing();
    }

    // ─────────────────────────────────────────────────────────
    // 1. NEXT BUTTON (GPIO 15)
    // ─────────────────────────────────────────────────────────
    bool curNext = digitalRead(nextButton);
    if (lastNextState == HIGH && curNext == LOW) {
        nextPressStart = millis();
        delay(40);
    }
    if (lastNextState == LOW && curNext == HIGH) {
        unsigned long dur = millis() - nextPressStart;
        if (dur >= 10000) {
            Serial.println("[Next Button] Held >= 10s -> Resetting credentials to AP mode...");
            clearWiFi();
            startAP();
        } else if (dur >= 50) {
            doCallNext();
        }
        delay(50);
    }
    lastNextState = curNext;

    // ─────────────────────────────────────────────────────────
    // 2. AGAIN BUTTON (GPIO 13)
    // ─────────────────────────────────────────────────────────
    bool curAgain = digitalRead(againButton);
    if (lastAgainState == HIGH && curAgain == LOW) {
        againPressStart = millis();
        delay(40);
    }
    if (lastAgainState == LOW && curAgain == HIGH) {
        unsigned long dur = millis() - againPressStart;
        if (dur >= 50) {
            doCallAgain();
        }
        delay(50);
    }
    lastAgainState = curAgain;

    // ─────────────────────────────────────────────────────────
    // 3. RESET BUTTON (GPIO 5 — Hold 5s to confirm)
    // ─────────────────────────────────────────────────────────
    bool curReset = digitalRead(resetButton);
    if (lastResetState == HIGH && curReset == LOW) {
        resetPressStart = millis();
        delay(40);
    }
    if (curReset == LOW) {
        // Checking if held for 5 seconds
        if (resetPressStart > 0 && (millis() - resetPressStart >= 5000)) {
            Serial.println("\n[Reset Button] Confirmed 5s hold -> RESETTING QUEUE!");
            doResetQueue();
            resetPressStart = 0; // Prevent repeating
            // Wait for button release
            while (digitalRead(resetButton) == LOW) { delay(50); }
        }
    } else {
        resetPressStart = 0;
    }
    lastResetState = curReset;
}
