#include <Arduino.h>
#include <WiFi.h>
#include "test_wifi.h"
#include "wifi_connection.h"

static WiFiConnection wifi;

void test_wifi_setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n=== TEST_WIFI ===");
    Serial.println("[TEST_WIFI] A ligar ao AP...");
    wifi.connect();
    if (wifi.isConnected()) {
        Serial.printf("[TEST_WIFI] SUCESSO  IP=%s  RSSI=%d dBm\n", wifi.localIP().c_str(), WiFi.RSSI());
    } else {
        Serial.println("[TEST_WIFI] FALHOU  (sem ligacao WiFi)");
    }
    Serial.println("=== fim TEST_WIFI ===\n");
}

void test_wifi_loop() {
    delay(10000);
}
