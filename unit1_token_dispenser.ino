// ============================================================
//  GTM4Health TMS — Unit-1 : Token Dispenser (Push-Button Only)
//
//  Hardware:
//    ESP32 / ESP32-S3
//    Token Button -> GPIO 4 (other leg -> GND, internal pullup)
//
//  Behaviour:
//    - Automatically connects to ESP32-S3 Server ("GTM-TMS-SERVER")
//    - Short press (<10 s) -> POST http://192.168.4.1/generate
//    - Hold >=10 s         -> Clear saved WiFi & enter AP setup mode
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

String ssid      = DEFAULT_SSID;
String password  = DEFAULT_PASS;
String serverURL = DEFAULT_SERVER;
String unitName  = "Dispenser 1";

// ── Web / DNS (Captive Portal for WiFi Setup if ever needed) ──
WebServer webServer(80);
DNSServer dnsServer;
const byte DNS_PORT = 53;
Preferences preferences;
bool apMode = false;

// ── Push Button Pin ───────────────────────────────────────────
const int buttonPin = 4;
bool lastButtonState = HIGH;
unsigned long buttonPressStart = 0;
unsigned long lastPingTime = 0;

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
    preferences.begin("tms_dispenser", false);
    preferences.putString("ssid", ssid);
    preferences.putString("password", password);
    preferences.putString("server", serverURL);
    preferences.end();
}

bool loadWiFi() {
    preferences.begin("tms_dispenser", true);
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
    // Fall back to preconfigured Standalone Server defaults
    ssid      = DEFAULT_SSID;
    password  = DEFAULT_PASS;
    serverURL = DEFAULT_SERVER;
    return true;
}

void clearWiFi() {
    preferences.begin("tms_dispenser", false);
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

// ── Fallback Setup Portal ─────────────────────────────────────
const char setupPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head><meta charset="UTF-8"><title>TMS Dispenser Setup</title>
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
  <h2>TMS Dispenser Setup</h2>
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
    String apSSID = "TMS-Dispenser-" + getDeviceMAC().substring(12);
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

// ── HTTP API: Generate Token ──────────────────────────────────
void generateToken() {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[Error] Cannot generate: WiFi disconnected! Reconnecting...");
        connectWiFi();
        if (WiFi.status() != WL_CONNECTED) return;
    }

    HTTPClient http;
    http.setTimeout(3000);
    String url = serverURL + "/generate";
    http.begin(url);
    http.addHeader("Content-Type", "application/json");

    String body = "{\"device_id\":\"" + getDeviceMAC() + "\"}";
    Serial.printf("[POST] %s | %s\n", url.c_str(), body.c_str());

    int code = http.POST(body);
    if (code == 200) {
        String payload = http.getString();
        JsonDocument doc;
        if (!deserializeJson(doc, payload)) {
            const char* tok = doc["token"];
            Serial.printf(">>> SUCCESS: Token #%s issued!\n", tok);
        }
    } else {
        Serial.printf("[Error] Server returned code: %d\n", code);
    }
    http.end();
}

// ── Background Device Heartbeat Ping ──────────────────────────
void sendPing() {
    if (WiFi.status() != WL_CONNECTED) return;
    HTTPClient http;
    http.setTimeout(2500);
    http.begin(serverURL + "/api/device/register");
    http.addHeader("Content-Type", "application/json");

    String body = "{\"device_id\":\"" + getDeviceMAC() + "\",\"device_type\":\"dispenser\"}";
    int code = http.POST(body);
    http.end();
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    pinMode(buttonPin, INPUT_PULLUP);

    Serial.println("\n=========================================");
    Serial.println("  GTM4Health TMS — Token Dispenser Unit   ");
    Serial.printf("  Hardware MAC: %s\n", getDeviceMAC().c_str());
    Serial.println("=========================================");

    loadWiFi();
    connectWiFi();

    if (WiFi.status() != WL_CONNECTED) {
        // Try fallback to default Standalone Server AP
        ssid = DEFAULT_SSID;
        password = DEFAULT_PASS;
        serverURL = DEFAULT_SERVER;
        connectWiFi();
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

    // Periodic Heartbeat every 30 seconds
    if (millis() - lastPingTime >= 30000) {
        lastPingTime = millis();
        sendPing();
    }

    // Button Handling
    bool currentButtonState = digitalRead(buttonPin);

    // Button Pressed (Falling Edge)
    if (lastButtonState == HIGH && currentButtonState == LOW) {
        buttonPressStart = millis();
        delay(40); // Debounce
    }

    // Button Released (Rising Edge)
    if (lastButtonState == LOW && currentButtonState == HIGH) {
        unsigned long duration = millis() - buttonPressStart;
        if (duration >= 10000) {
            // Held for >= 10 seconds -> Enter AP setup
            Serial.println("[Button] Held 10s -> Resetting credentials and entering AP setup mode...");
            clearWiFi();
            startAP();
        } else if (duration >= 50) {
            // Normal short press -> Generate Token
            Serial.println("[Button] Short press -> Generating token...");
            generateToken();
        }
        delay(50);
    }

    lastButtonState = currentButtonState;
}
