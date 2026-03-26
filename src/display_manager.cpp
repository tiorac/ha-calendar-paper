#include <Arduino.h>
#include "display_manager.h"
#include "settings.h"
#include "components/no_wifi_page.h"
#include "components/no_home_assistant_settings_page.h"
#include "components/calendar_page.h"
#include "fonts/DejaVuSans18pt8b.h"
#include <GxEPD2_7C.h>

GxEPD2_7C<GxEPD2_565c, GxEPD2_565c::HEIGHT / 4> display(GxEPD2_565c(CS_PIN, DC_PIN, RST_PIN, BUSY_PIN));

static NoWifiPage g_noWifiPage;
static NoHomeAssistantSettingsPage g_noHaPage;
static CalendarPage g_calendarPage;

void DisplayManager::init() {
    Serial.println("[Display] init: antes display.init()");
    display.init();
    Serial.println("[Display] init: apos display.init(), setRotation + setFullWindow");
    display.setRotation(1);
    display.setFullWindow();
    // Nao fazer aqui um refresh completo extra a branco: no painel 565c isso duplica o custo
    // no boot e, em sequencia com outro draw (ex. TEST_SCREEN), pode deixar o segundo update
    // incorreto (meio branco / teste invisivel). Limpeza visual fica no primeiro draw().
    Serial.printf("[Display] init: fim (w=%d h=%d)\n", display.width(), display.height());
}

void DisplayManager::drawBootSplash() {
    Serial.println("[Display] drawBootSplash: firstPage");
    display.firstPage();
    uint8_t page = 0;
    do {
        Serial.printf("[Display] drawBootSplash: pagina %u\n", static_cast<unsigned>(page++));
        display.fillScreen(GxEPD_WHITE);
        display.setFont(&DejaVuSans18pt8b);
        display.setTextColor(GxEPD_BLACK);
        const char* msg = "Iniciando...";
        int16_t tbx, tby;
        uint16_t tbw, tbh;
        display.getTextBounds(msg, 0, 0, &tbx, &tby, &tbw, &tbh);
        int x = (display.width() - (int)tbw) / 2 - tbx;
        int y = display.height() / 2;
        display.setCursor(x, y);
        display.print(msg);
    } while (display.nextPage());
    Serial.println("[Display] drawBootSplash: fim (todas as paginas)");
}

void DisplayManager::runScreenColorTest() {
    display.setFullWindow();
    static const uint16_t colors[] = {
        GxEPD_WHITE, GxEPD_BLACK, GxEPD_RED, GxEPD_YELLOW, GxEPD_BLUE, GxEPD_GREEN, GxEPD_ORANGE};
    const int n = sizeof(colors) / sizeof(colors[0]);
    Serial.println("[Display] runScreenColorTest: firstPage");
    display.firstPage();
    uint8_t page = 0;
    do {
        Serial.printf("[Display] runScreenColorTest: pagina %u\n", static_cast<unsigned>(page++));
        display.fillScreen(GxEPD_WHITE);
        int bandH = display.height() / n;
        for (int i = 0; i < n; i++) {
            int y0 = i * bandH;
            int h = (i == n - 1) ? (display.height() - y0) : bandH;
            display.fillRect(0, y0, display.width(), h, colors[i]);
        }
        for (int i = 0; i <= n; i++) {
            int y = (i == n) ? display.height() - 1 : i * bandH;
            display.drawLine(0, y, display.width(), y, GxEPD_BLACK);
        }
        display.drawRect(0, 0, display.width() - 1, display.height() - 1, GxEPD_BLACK);
    } while (display.nextPage());
    Serial.println("[Display] runScreenColorTest: fim");
}

void DisplayManager::draw(const DisplayParams& params) {
    const char* stateName = "?";
    switch (params.state) {
        case AppState::Disconnected: stateName = "Disconnected"; break;
        case AppState::HomeAssistantConfigError: stateName = "HomeAssistantConfigError"; break;
        case AppState::Agenda: stateName = "Agenda"; break;
    }
    Serial.printf("[Display] draw: estado=%s firstPage\n", stateName);
    display.firstPage();
    uint8_t page = 0;
    // GxEPD2 envia o frame em varias faixas (HEIGHT/4 etc.): cada nextPage() redesenha a tela inteira
    // naquele buffer — e normal repetir o desenho por pagina; nao e busca duplicada ao Home Assistant.
    do {
        Serial.printf("[Display] draw: estado=%s pagina %u\n", stateName, static_cast<unsigned>(page++));
        display.fillScreen(GxEPD_WHITE);
        switch (params.state) {
            case AppState::Disconnected:
                g_noWifiPage.draw(display, params, 0, 0);
                break;
            case AppState::HomeAssistantConfigError:
                g_noHaPage.draw(display, params, 0, 0);
                break;
            case AppState::Agenda:
                g_calendarPage.draw(display, params, 0, 0);
                break;
        }
    } while (display.nextPage());
    Serial.printf("[Display] draw: estado=%s fim\n", stateName);
}
