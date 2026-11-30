#pragma once
#include <Arduino.h>
#include <IPAddress.h>

// ============================================================
//  GTM4Health TMS Standalone Server Configuration
// ============================================================

// ── SoftAP Network Settings ──────────────────────────────────
#define AP_SSID         "GTM-TMS-SERVER"
#define AP_PASSWORD     "12345678"       // Clean 8-char WPA2 password (easy for TV/tablets)
#define AP_CHANNEL      1
#define AP_HIDDEN       0
#define AP_MAX_CLIENTS  10

// ── Static IP Configuration ──────────────────────────────────
const IPAddress AP_IP(192, 168, 4, 1);
const IPAddress AP_GATEWAY(192, 168, 4, 1);
const IPAddress AP_SUBNET(255, 255, 255, 0);

// ── Ports ────────────────────────────────────────────────────
#define HTTP_PORT       80
#define DNS_PORT        53
#define WS_ENDPOINT     "/ws"

// ── Hardware / Status Indicator ──────────────────────────────
#define STATUS_LED_PIN  -1     // Set to -1 to avoid pin conflicts with onboard RGB (WS2812) LED

// ── Queue Limits ─────────────────────────────────────────────
#define MAX_TOKEN_NUM   999
#define TOKEN_PAD_LEN   3      // e.g. "001"
