#include "components/calendar_header_component.h"
#include "models.h"
#include "components/display_text_utils.h"
#include "fonts/DejaVuSans52pt7b.h"
#include "fonts/DejaVuSans12pt8b.h"
#include "fonts/DejaVuSans9pt8b.h"
#include <GxEPD2_7C.h>

namespace {

void drawWiFiStatus(Adafruit_GFX& gfx, WiFiStatus status) {
    int iconW = 22;
    int iconH = 16;
    int x = gfx.width() - iconW - 6;
    int y = 6;
    int barWidth = 3;
    int barSpacing = 2;
    int barBase = y + iconH;
    int barHeights[4] = {4, 7, 10, 13};

    if (status == WiFiStatus::None) {
        int r = iconH / 2;
        int cx = x + iconW / 2;
        int cy = y + iconH / 2;
        gfx.drawCircle(cx, cy, r, GxEPD_BLACK);
        gfx.drawLine(cx - 6, cy - 6, cx + 6, cy + 6, GxEPD_BLACK);
        gfx.drawLine(cx + 6, cy - 6, cx - 6, cy + 6, GxEPD_BLACK);
        return;
    }

    int barsToDraw = 0;
    switch (status) {
        case WiFiStatus::Excellent:
            barsToDraw = 4;
            break;
        case WiFiStatus::Good:
            barsToDraw = 3;
            break;
        case WiFiStatus::Fair:
            barsToDraw = 2;
            break;
        case WiFiStatus::Poor:
            barsToDraw = 1;
            break;
        default:
            barsToDraw = 0;
    }
    for (int i = 0; i < barsToDraw; ++i) {
        int bx = x + i * (barWidth + barSpacing);
        int by = barBase - barHeights[i];
        gfx.fillRect(bx, by, barWidth, barHeights[i], GxEPD_BLACK);
    }
}

void drawDate(Adafruit_GFX& gfx, int headerX, int headerY, const DateTimeInfo& dateTime) {
    gfx.setFont(&DejaVuSans52pt7b);
    String dayStr = dateTime.getDay();
    int16_t tbx, tby;
    uint16_t tbw, tbh;
    gfx.getTextBounds(dayStr.c_str(), headerX, headerY, &tbx, &tby, &tbw, &tbh);
    int diaBoxW = tbw;
    int diaBoxH = tbh + 24;
    int diaY = headerY + diaBoxH - 10;
    int bgPadX = 10;
    int bgPadY = 6;
    int extraRight = 14;
    int bgX = headerX - bgPadX;
    int bgY = diaY - tbh - bgPadY;
    int bgW = diaBoxW + 2 * bgPadX + extraRight;
    int bgH = tbh + 2 * bgPadY;
    gfx.fillRect(bgX, bgY, bgW, bgH, GxEPD_BLACK);
    gfx.setTextColor(GxEPD_WHITE);
    gfx.setCursor(headerX, diaY);
    gfx.print(dayStr);
    gfx.setTextColor(GxEPD_BLACK);

    gfx.setFont(&DejaVuSans12pt8b);
    int infoX = bgX + bgW + 10;
    int blocoY = headerY + 28;
    gfx.setCursor(infoX, blocoY);
    gfx.print(utf8ToLatin1ForDisplay(dateTime.getWeekdayName()));
    const int gapSemanaMes = 32;
    const int gapMesAno = 32;
    int mesY = blocoY + gapSemanaMes;
    gfx.setCursor(infoX, mesY);
    gfx.print(utf8ToLatin1ForDisplay(dateTime.getMonthName()));
    int anoY = mesY + gapMesAno;
    gfx.setCursor(infoX, anoY);
    gfx.print(dateTime.getYear());
}

} // namespace

void CalendarHeaderComponent::draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const {
    int headerX = left + 10;
    int headerY = top;
    if (params.agendaStale) {
        gfx.setFont(&DejaVuSans9pt8b);
        gfx.setTextColor(GxEPD_RED);
        gfx.setCursor(headerX, top + 16);
        gfx.print(utf8ToLatin1ForDisplay(String("Sem rede — ultima agenda")));
        gfx.setTextColor(GxEPD_BLACK);
        headerY = top + 22;
    }

    drawDate(gfx, headerX, headerY, params.dateTime);
    drawWiFiStatus(gfx, params.wifiStatus);

    int sepY = params.agendaStale ? (top + 122) : (top + 100);
    gfx.drawLine(0, sepY, gfx.width(), sepY, GxEPD_BLACK);
}
