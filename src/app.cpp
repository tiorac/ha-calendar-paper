#include <Arduino.h>
#include "app.h"
#include "display_manager.h"
#include "wifi_connection.h"
#include "datetime_helper.h"
#include "home_assistant_helper.h"
#include "footer_quote.h"
#include "settings.h"

static WiFiConnection wifi;

static DisplayParams cachedAgenda;
static bool agendaCacheValid = false;
static unsigned long wifiDisconnectedAtMs = 0;
static bool lastWifiConnected = false;

void app_setup() {
    Serial.begin(115200);
    delay(300);
    Serial.println("\n=== SETUP ===");
    Serial.println("[Setup] WiFi...");
    wifi.connect();
    Serial.printf("[Setup] WiFi connected=%d\n", wifi.isConnected() ? 1 : 0);
    Serial.println("[Setup] Display...");
    DisplayManager::init();
    Serial.println("[Setup] NTP...");
    DateTimeHelper::init();
    Serial.println("[Setup] Home Assistant...");
    HomeAssistantHelper::init();
    /*Serial.println("[Setup] drawBootSplash...");
    DisplayManager::drawBootSplash();*/
    Serial.println("=== SETUP fim ===\n");
    delay(200);
}

void app_loop() {
    bool wifiOk = wifi.isConnected();

    if (wifiOk) {
        wifiDisconnectedAtMs = 0;
        lastWifiConnected = true;
    } else {
        if (lastWifiConnected) {
            wifiDisconnectedAtMs = millis();
            lastWifiConnected = false;
        }
        if (wifiDisconnectedAtMs == 0) {
            wifiDisconnectedAtMs = millis();
        }
    }

    const unsigned long graceMs = (unsigned long)AGENDA_WIFI_LOST_AFTER_MINUTES * 60UL * 1000UL;

    if (!wifiOk) {
        if (agendaCacheValid && (millis() - wifiDisconnectedAtMs) < graceMs) {
            DisplayParams p = cachedAgenda;
            p.state = AppState::Agenda;
            p.agendaStale = true;
            p.wifiStatus = WiFiStatus::None;
            DisplayManager::draw(p);
            delay(60000UL);
            return;
        }
        agendaCacheValid = false;
        DisplayParams p;
        p.state = AppState::Disconnected;
        DisplayManager::draw(p);
        wifi.connect();
        delay(5000);
        return;
    }

    if (!HomeAssistantHelper::isConfigured()) {
        DisplayParams p;
        p.state = AppState::HomeAssistantConfigError;
        p.configErrorMessage = "URL, token ou calendarios invalidos. Edite settings_private.h (HOME_ASSISTANT_*).";
        DisplayManager::draw(p);
        delay(30000);
        return;
    }

    DateTimeInfo dt = DateTimeHelper::now();
    WiFiStatus ws = wifi.status();
    auto eventos = HomeAssistantHelper::getEvents(dt, 10);
    DisplayParams params(AppState::Agenda, ws, dt, eventos);
    HomeAssistantHelper::getTodayAllDayEvents(dt, params.footerAllDayRows, 3);
    if (params.footerAllDayRows.empty()) {
        fetchFooterQuote(params.footerFrase, params.footerAutor);
    }
    cachedAgenda = params;
    agendaCacheValid = true;
    DisplayManager::draw(params);
    delay(DateTimeHelper::secondsUntilNextHourAtMinute1() * 1000UL);
}
