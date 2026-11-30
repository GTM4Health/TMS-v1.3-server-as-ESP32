#pragma once
#include <Arduino.h>
#include <vector>
#include <Preferences.h>
#include <ArduinoJson.h>
#include "Config.h"

// ============================================================
//  Token & Device Data Structures
// ============================================================

struct TokenItem {
    int id;
    String token;          // "001"
    String status;         // "Waiting", "Serving", "Completed"
    String counter;        // "Room 1"
    unsigned long timestamp;
};

struct DeviceItem {
    String deviceId;       // MAC or ID
    String deviceType;     // "calling_unit" or "dispenser"
    int unitNumber;
    String unitName;       // "Calling Unit 1"
    String proceedText;    // "Room 1"
    unsigned long lastSeen;
};

// ============================================================
//  QueueManager Class (Thread-safe FreeRTOS Mutex, NVS Persisted)
// ============================================================

class QueueManager {
private:
    std::vector<TokenItem> tokens;
    std::vector<DeviceItem> devices;
    int lastIssuedNumber;
    int nextId;
    Preferences prefs;
    SemaphoreHandle_t queueMutex;

    String formatTokenNumber(int num) {
        char buf[8];
        snprintf(buf, sizeof(buf), "%03d", num);
        return String(buf);
    }

    void saveState() {
        prefs.putInt("last_tok", lastIssuedNumber);
    }

    void resolveCounter(const String &deviceId, const String &explicitCounter, String &outCounter, String &outUnitName) {
        // 1. Check if deviceId matches a registered device
        if (deviceId.length() > 0) {
            for (auto &d : devices) {
                if (d.deviceId.equalsIgnoreCase(deviceId)) {
                    d.lastSeen = millis();
                    outCounter = d.proceedText;
                    outUnitName = d.unitName;
                    return;
                }
            }
            // Auto-register if not found
            bool isNew = false;
            DeviceItem newDev;
            registerDevice(deviceId, "calling_unit", isNew, newDev);
            outCounter = newDev.proceedText;
            outUnitName = newDev.unitName;
            return;
        }

        // 2. Check if explicitCounter matches unit_name or proceed_text
        if (explicitCounter.length() > 0) {
            for (auto &d : devices) {
                if (d.unitName.equalsIgnoreCase(explicitCounter) || d.proceedText.equalsIgnoreCase(explicitCounter)) {
                    d.lastSeen = millis();
                    outCounter = d.proceedText;
                    outUnitName = d.unitName;
                    return;
                }
            }
            outCounter = explicitCounter;
            outUnitName = explicitCounter;
            return;
        }

        // 3. Fallback
        outCounter = "Room 1";
        outUnitName = "Calling Unit 1";
    }

public:
    QueueManager() : lastIssuedNumber(0), nextId(1) {
        queueMutex = xSemaphoreCreateMutex();
    }

    void begin() {
        if (!queueMutex) {
            queueMutex = xSemaphoreCreateMutex();
        }
        prefs.begin("tms_data", false);
        lastIssuedNumber = prefs.getInt("last_tok", 0);
        Serial.printf("[QueueManager] Initialized. Last token in NVS: %d\n", lastIssuedNumber);

        // Pre-register default virtual counter
        DeviceItem defUnit;
        defUnit.deviceId = "DEFAULT-01";
        defUnit.deviceType = "calling_unit";
        defUnit.unitNumber = 1;
        defUnit.unitName = "Calling Unit 1";
        defUnit.proceedText = "Room 1";
        defUnit.lastSeen = millis();
        devices.push_back(defUnit);
    }

    // ── Generate Token (Dispensers / Kiosks) ──────────────────────
    String generateToken(const String &deviceId = "") {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        
        lastIssuedNumber++;
        if (lastIssuedNumber > MAX_TOKEN_NUM) {
            lastIssuedNumber = 1;
        }
        String tokStr = formatTokenNumber(lastIssuedNumber);

        TokenItem item;
        item.id = nextId++;
        item.token = tokStr;
        item.status = "Waiting";
        item.counter = "";
        item.timestamp = millis();

        tokens.push_back(item);
        saveState();

        if (queueMutex) xSemaphoreGive(queueMutex);

        // Touch dispenser last seen
        if (deviceId.length() > 0) {
            bool isNew = false;
            DeviceItem dev;
            registerDevice(deviceId, "dispenser", isNew, dev);
        }

        Serial.printf("[QueueManager] Token issued: %s (Queue size: %d)\n", tokStr.c_str(), (int)tokens.size());
        return tokStr;
    }

    // ── Call Next Token (Doctor / Counter Units) ─────────────────
    bool callNext(const String &deviceId, const String &explicitCounter, String &outToken, String &outCounter, String &outUnitName, bool &hasWaiting) {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        resolveCounter(deviceId, explicitCounter, outCounter, outUnitName);

        // 1. Find oldest waiting token
        int waitingIdx = -1;
        for (size_t i = 0; i < tokens.size(); i++) {
            if (tokens[i].status == "Waiting") {
                waitingIdx = (int)i;
                break;
            }
        }

        if (waitingIdx == -1) {
            hasWaiting = false;
            outToken = "---";
            for (int i = (int)tokens.size() - 1; i >= 0; i--) {
                if (tokens[i].counter == outCounter) {
                    outToken = tokens[i].token;
                    break;
                }
            }
            if (queueMutex) xSemaphoreGive(queueMutex);
            return false;
        }

        hasWaiting = true;
        // 2. Mark previous serving token for this counter as Completed
        for (auto &t : tokens) {
            if (t.status == "Serving" && t.counter == outCounter) {
                t.status = "Completed";
            }
        }

        // 3. Promote oldest waiting token to Serving
        tokens[waitingIdx].status = "Serving";
        tokens[waitingIdx].counter = outCounter;
        tokens[waitingIdx].timestamp = millis();
        outToken = tokens[waitingIdx].token;

        if (queueMutex) xSemaphoreGive(queueMutex);
        Serial.printf("[QueueManager] Token %s called by %s (%s)\n", outToken.c_str(), outUnitName.c_str(), outCounter.c_str());
        return true;
    }

    // ── Call Again (Repeat Announcement) ─────────────────────────
    bool callAgain(const String &deviceId, const String &explicitCounter, String &outToken, String &outCounter, String &outUnitName) {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        resolveCounter(deviceId, explicitCounter, outCounter, outUnitName);

        outToken = "---";
        for (int i = (int)tokens.size() - 1; i >= 0; i--) {
            if (tokens[i].status == "Serving" && tokens[i].counter == outCounter) {
                outToken = tokens[i].token;
                tokens[i].timestamp = millis();
                if (queueMutex) xSemaphoreGive(queueMutex);
                return true;
            }
        }

        for (int i = (int)tokens.size() - 1; i >= 0; i--) {
            if (tokens[i].counter == outCounter) {
                outToken = tokens[i].token;
                tokens[i].status = "Serving";
                tokens[i].timestamp = millis();
                if (queueMutex) xSemaphoreGive(queueMutex);
                return true;
            }
        }

        if (queueMutex) xSemaphoreGive(queueMutex);
        return false;
    }

    // ── Call Specific Token ──────────────────────────────────────
    bool callSpecific(const String &tokenStr, const String &deviceId, const String &explicitCounter, String &outCounter, String &outUnitName) {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        resolveCounter(deviceId, explicitCounter, outCounter, outUnitName);

        int targetIdx = -1;
        for (size_t i = 0; i < tokens.size(); i++) {
            if (tokens[i].token == tokenStr) {
                targetIdx = (int)i;
                break;
            }
        }

        if (targetIdx == -1) {
            TokenItem adHoc;
            adHoc.id = nextId++;
            adHoc.token = tokenStr;
            adHoc.status = "Serving";
            adHoc.counter = outCounter;
            adHoc.timestamp = millis();
            tokens.push_back(adHoc);
        } else {
            for (auto &t : tokens) {
                if (t.status == "Serving" && t.counter == outCounter) {
                    t.status = "Completed";
                }
            }
            tokens[targetIdx].status = "Serving";
            tokens[targetIdx].counter = outCounter;
            tokens[targetIdx].timestamp = millis();
        }

        if (queueMutex) xSemaphoreGive(queueMutex);
        return true;
    }

    // ── Reset Entire Queue ───────────────────────────────────────
    void resetQueue() {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        tokens.clear();
        lastIssuedNumber = 0;
        nextId = 1;
        saveState();
        if (queueMutex) xSemaphoreGive(queueMutex);
        Serial.println("[QueueManager] Queue reset successfully to 000.");
    }

    // ── Queries ──────────────────────────────────────────────────
    String getLatestToken() {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        String tok = (lastIssuedNumber > 0) ? formatTokenNumber(lastIssuedNumber) : "000";
        if (queueMutex) xSemaphoreGive(queueMutex);
        return tok;
    }

    void getCurrentServing(const String &counterFilter, String &outToken, String &outCounter) {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        outToken = "---";
        outCounter = counterFilter.length() > 0 ? counterFilter : "Room 1";

        if (counterFilter.length() > 0) {
            for (int i = (int)tokens.size() - 1; i >= 0; i--) {
                if (tokens[i].counter == counterFilter && tokens[i].status == "Serving") {
                    outToken = tokens[i].token;
                    outCounter = tokens[i].counter;
                    if (queueMutex) xSemaphoreGive(queueMutex);
                    return;
                }
            }
            for (int i = (int)tokens.size() - 1; i >= 0; i--) {
                if (tokens[i].counter == counterFilter) {
                    outToken = tokens[i].token;
                    outCounter = tokens[i].counter;
                    if (queueMutex) xSemaphoreGive(queueMutex);
                    return;
                }
            }
        } else {
            for (int i = (int)tokens.size() - 1; i >= 0; i--) {
                if (tokens[i].status == "Serving") {
                    outToken = tokens[i].token;
                    outCounter = tokens[i].counter;
                    if (queueMutex) xSemaphoreGive(queueMutex);
                    return;
                }
            }
            for (int i = (int)tokens.size() - 1; i >= 0; i--) {
                if (tokens[i].status == "Completed") {
                    outToken = tokens[i].token;
                    outCounter = tokens[i].counter;
                    if (queueMutex) xSemaphoreGive(queueMutex);
                    return;
                }
            }
        }
        if (queueMutex) xSemaphoreGive(queueMutex);
    }

    String getWaitingJson() {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        JsonDocument doc;
        JsonArray arr = doc.to<JsonArray>();
        for (const auto &t : tokens) {
            if (t.status == "Waiting") {
                arr.add(t.token);
            }
        }
        String out;
        serializeJson(doc, out);
        if (queueMutex) xSemaphoreGive(queueMutex);
        return out;
    }

    String getServingAllJson() {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        JsonDocument doc;
        JsonArray arr = doc.to<JsonArray>();

        for (int i = (int)tokens.size() - 1; i >= 0; i--) {
            if (tokens[i].status == "Serving") {
                JsonObject obj = arr.add<JsonObject>();
                obj["token"] = tokens[i].token;
                obj["counter"] = tokens[i].counter;
            }
        }
        String out;
        serializeJson(doc, out);
        if (queueMutex) xSemaphoreGive(queueMutex);
        return out;
    }

    // ── Device Management (N:N Ecosystem) ────────────────────────
    void registerDevice(const String &deviceId, const String &deviceType, bool &isNew, DeviceItem &outDev) {
        String devId = deviceId;
        devId.trim();
        devId.toUpperCase();
        if (devId.length() == 0) return;

        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);

        for (auto &d : devices) {
            if (d.deviceId.equalsIgnoreCase(devId)) {
                d.lastSeen = millis();
                isNew = false;
                outDev = d;
                if (queueMutex) xSemaphoreGive(queueMutex);
                return;
            }
        }

        // New device
        isNew = true;
        int countType = 0;
        for (const auto &d : devices) {
            if (d.deviceType == deviceType) countType++;
        }
        int unitNum = countType + 1;

        outDev.deviceId = devId;
        outDev.deviceType = deviceType;
        outDev.unitNumber = unitNum;
        if (deviceType == "calling_unit") {
            outDev.unitName = "Calling Unit " + String(unitNum);
            outDev.proceedText = "Room " + String(unitNum);
        } else {
            outDev.unitName = "Dispenser " + String(unitNum);
            outDev.proceedText = "Entrance " + String(unitNum);
        }
        outDev.lastSeen = millis();

        devices.push_back(outDev);
        if (queueMutex) xSemaphoreGive(queueMutex);

        Serial.printf("[QueueManager] New %s registered: %s as '%s' / '%s'\n",
                      deviceType.c_str(), devId.c_str(), outDev.unitName.c_str(), outDev.proceedText.c_str());
    }

    bool updateDevice(const String &deviceId, const String &unitName, const String &proceedText) {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        for (auto &d : devices) {
            if (d.deviceId.equalsIgnoreCase(deviceId)) {
                if (unitName.length() > 0) d.unitName = unitName;
                if (proceedText.length() > 0) d.proceedText = proceedText;
                d.lastSeen = millis();
                if (queueMutex) xSemaphoreGive(queueMutex);
                return true;
            }
        }
        if (queueMutex) xSemaphoreGive(queueMutex);
        return false;
    }

    bool deleteDevice(const String &deviceId) {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        for (auto it = devices.begin(); it != devices.end(); ++it) {
            if (it->deviceId.equalsIgnoreCase(deviceId)) {
                devices.erase(it);
                if (queueMutex) xSemaphoreGive(queueMutex);
                return true;
            }
        }
        if (queueMutex) xSemaphoreGive(queueMutex);
        return false;
    }

    String getDevicesJson() {
        if (queueMutex) xSemaphoreTake(queueMutex, portMAX_DELAY);
        JsonDocument doc;
        JsonArray arr = doc.to<JsonArray>();

        for (const auto &d : devices) {
            JsonObject obj = arr.add<JsonObject>();
            obj["device_id"] = d.deviceId;
            obj["device_type"] = d.deviceType;
            obj["unit_number"] = d.unitNumber;
            obj["unit_name"] = d.unitName;
            obj["proceed_text"] = d.proceedText;
            obj["last_seen_sec"] = (millis() - d.lastSeen) / 1000;
        }
        String out;
        serializeJson(doc, out);
        if (queueMutex) xSemaphoreGive(queueMutex);
        return out;
    }
};

extern QueueManager queueMgr;
