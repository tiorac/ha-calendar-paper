#ifndef WIFI_CONNECTION_H
#define WIFI_CONNECTION_H

#include <WiFi.h>
#include "models.h"
#include "settings.h"


class WiFiConnection {
public:
    WiFiConnection() {}

    void connect() {
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        int retries = 0;
        while (WiFi.status() != WL_CONNECTED && retries < 20) {
            delay(500);
            retries++;
        }
    }


    WiFiStatus status() {
        if (WiFi.status() != WL_CONNECTED) {
            return WiFiStatus::None;
        }
        int rssi = WiFi.RSSI();
        if (rssi >= -50) return WiFiStatus::Excellent;
        if (rssi >= -60) return WiFiStatus::Good;
        if (rssi >= -70) return WiFiStatus::Fair;
        return WiFiStatus::Poor;
    }

    bool isConnected() {
        return WiFi.status() == WL_CONNECTED;
    }

    String localIP() {
        return WiFi.localIP().toString();
    }
    
};

#endif // WIFI_CONNECTION_H
