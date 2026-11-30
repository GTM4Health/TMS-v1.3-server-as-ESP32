# GTM4Health Token Management System (TMS) — Standalone Local Server

A fully offline, independent Token Management System running directly on an **ESP32-S3 N16R8** microcontroller.

---

## 🌟 Why This Architecture?

| Cloud Architecture (Old) | Standalone ESP32-S3 Server (New) |
| :--- | :--- |
| Dependent on Render (backend) & Vercel (frontend) | **100% self-hosted on ESP32-S3 N16R8** |
| Requires continuous internet connectivity | **Zero internet required (Fully Offline)** |
| Requires hospital/home Wi-Fi router setup | **ESP32-S3 creates its own private Wi-Fi network** |
| Susceptible to cloud downtime / network lag | **< 10ms local response latency** |
| Monthly hosting and domain maintenance | **Plug-and-play hardware appliance** |

---

## 📁 Repository Structure

```
c:\Users\Hi\Desktop\GTM4Health\Server\
├── TMS_Server_ESP32S3\                  <-- Main Server Arduino Project
│   ├── TMS_Server_ESP32S3.ino           <-- Main sketch file
│   ├── Config.h                         <-- Wi-Fi credentials & server settings
│   ├── QueueManager.h                   <-- N:N Token & Multi-Counter engine
│   ├── WebRoutes.h                      <-- REST API routes
│   ├── WebSocketHandler.h               <-- Native WebSocket broadcaster
│   ├── HtmlTemplates.h                  <-- Offline PROGMEM HTML templates
│   └── data\                            <-- Clean HTML files (LittleFS)
│       ├── display.html                 <-- Waiting Room TV screen (+ offline speech)
│       ├── admin.html                   <-- Device registry & queue admin
│       ├── kiosk.html                   <-- Touchscreen token dispenser
│       ├── operator.html                <-- Doctor / Receptionist virtual keypad
│       └── print.html                   <-- Printable thermal slip
│
└── Clients\                             <-- Client Unit Sketches
    ├── unit1_token_dispenser\
    │   └── unit1_token_dispenser.ino    <-- Push-button dispenser (GPIO 4)
    └── unit2_operator_keypad\
        └── unit2_operator_keypad.ino    <-- Doctor keypad (Next: 15, Again: 13, Reset: 5)
```

---

## 🛠️ Arduino IDE Setup

### 1. Board Package
Install the official ESP32 core in Arduino IDE:
1. Open **Tools** > **Board** > **Boards Manager...**
2. Search for `esp32` by **Espressif Systems** and install (v2.0.14 or later, v3.x supported).

### 2. Required Libraries
Install the following via **Sketch** > **Include Library** > **Manage Libraries...**:
1. **`ArduinoJson`** (by Benoit Blanchon) — version 6.x or 7.x
2. **`ESPAsyncWebServer`** (by lacamera / me-no-dev / mathieucarbou)
3. **`AsyncTCP`** (by me-no-dev / mathieucarbou)

### 3. Board Settings for ESP32-S3 N16R8
Select the following settings under the **Tools** menu:
* **Board:** `"ESP32S3 Dev Module"`
* **USB CDC On Boot:** `"Enabled"` (enables Serial output via USB)
* **CPU Frequency:** `"240MHz (WiFi)"`
* **Flash Size:** `"16MB (128Mb)"`
* **Partition Scheme:** `"16M Flash (3MB APP/9.9MB FATFS)"` or `"Default 4MB with spiffs"`
* **PSRAM:** `"OPI PSRAM"` *(Crucial for the N16R8 module)*
* **Upload Speed:** `921600`

---

## 🚀 How to Run the System

### Step 1: Flash the ESP32-S3 Server
1. Connect your **ESP32-S3 N16R8** board via USB-C.
2. Open `TMS_Server_ESP32S3/TMS_Server_ESP32S3.ino` in Arduino IDE.
3. Select your board and COM port, then click **Upload**.
4. Open the Serial Monitor at `115200` baud. You will see:
   ```
   [WiFi AP] SoftAP started successfully!
             SSID:        GTM-TMS-SERVER
             Password:    Password@123
             Server IP:   192.168.4.1
   ```

### Step 2: Open the Waiting Room Display (TV / Tablet / PC)
1. On your Smart TV, Android Box, iPad, Laptop, or Phone, connect to the Wi-Fi network:
   * **Wi-Fi SSID:** `GTM-TMS-SERVER`
   * **Password:** `12345678`
2. Open your web browser and navigate to:
   * **Main Display:** `http://192.168.4.1/display` (or `http://192.168.4.1`)
3. The display will load instantly with:
   * **Real-time Token Announcement:** Large visual token flash.
   * **Multi-Counter Grid:** Live list of what all doctor rooms are serving.
   * **Waiting Queue List:** Live upcoming patient tokens.
   * **Offline Voice Announcements:** The browser announces *"Token 0 4 2, please proceed to Room 1"* using built-in offline Web Speech synthesis.

### Step 3: Flash and Turn On Peripheral Units
1. **Unit 1 (Token Dispenser):**
   * Open `Clients/unit1_token_dispenser/unit1_token_dispenser.ino`.
   * Click **Upload**.
   * When powered on, it connects to `GTM-TMS-SERVER` within 2 seconds.
   * Press the physical button on **GPIO 4** to generate token `001`, `002`, `003`...
2. **Unit 2 (Doctor Calling Unit):**
   * Open `Clients/unit2_operator_keypad/unit2_operator_keypad.ino`.
   * Click **Upload**.
   * It auto-registers with the server via MAC address as `Calling Unit 1` / `Room 1`.
   * Press **GPIO 15** (Call Next), **GPIO 13** (Repeat Call), or hold **GPIO 5** for 5 seconds to reset the queue.

---

## 🌐 Web Endpoints Overview

| URL | Purpose |
| :--- | :--- |
| `http://192.168.4.1/display` | **Main TV Display Screen** with audio chime and voice announcements |
| `http://192.168.4.1/operator` | **Virtual Doctor Calling Keypad** (can be opened on a doctor's phone/tablet) |
| `http://192.168.4.1/kiosk` | **Touchscreen Patient Kiosk** (generates token with auto-print popup) |
| `http://192.168.4.1/admin` | **Device & Counter Manager** (rename rooms, view active units, reset queue) |
| `http://192.168.4.1/print/042` | **Thermal Receipt Slip** (formatted for 58mm / 80mm printers) |
| `http://192.168.4.1/health` | **Server Diagnostic API** (uptime, free RAM, PSRAM statistics) |

---

## 🔁 Multi-Counter (N:N) Ecosystem

- **Multiple Token Dispensers:** Multiple physical button dispensers or touch kiosks can be placed at different doors. Every button press generates a clean, sequential token into the unified central queue.
- **Multiple Doctor Units:** Multiple calling units (e.g., Room 1, Room 2, Room 3...) can operate simultaneously. The server ensures each doctor pulls the next patient in line without race conditions.
- **Power-Outage Resilience:** All token state is automatically saved into the ESP32's non-volatile NVS flash memory. If power is interrupted, the system resumes numbering from where it left off.
