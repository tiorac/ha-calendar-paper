#include "components/calendar_hour_event_component.h"
#include "models.h"
#include "components/calendar_grid.h"
#include "fonts/DejaVuSans12pt8b.h"
#include <GxEPD2_7C.h>
#include <cstdio>

namespace {

void drawCalendarHours(Adafruit_GFX& gfx, int calX, int calY, int calW, int calH, int hourColW, int nRows, int rowH, int hourX,
                       const char* horas[]) {
    for (int i = 0; i < nRows; ++i) {
        int y = calY + i * rowH + 26;
        gfx.setCursor(hourX, y);
        gfx.print(horas[i]);

        int lineY = calY + i * rowH;
        gfx.drawLine(calX, lineY, calX + calW, lineY, GxEPD_BLACK);

        int dashY = lineY + rowH / 2;
        const int dashLen = 6;
        const int gap = 4;
        for (int x = calX; x < calX + calW; x += dashLen + gap) {
            int x2 = x + dashLen;
            if (x2 > calX + calW) x2 = calX + calW;
            gfx.drawLine(x, dashY, x2, dashY, GxEPD_BLACK);
        }
    }

    gfx.drawLine(calX, calY + nRows * rowH, calX + calW, calY + nRows * rowH, GxEPD_BLACK);
    gfx.drawLine(calX + hourColW, calY, calX + hourColW, calY + calH, GxEPD_BLACK);
}

} // namespace

void CalendarHourEventComponent::draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const {
    int calX = left + 10;
    int calW = gfx.width() - 20;
    int msgH = 90;
    int msgMargin = 10;
    int calH = gfx.height() - top - msgH - msgMargin - 10;
    gfx.setFont(&DejaVuSans12pt8b);
    gfx.setTextColor(GxEPD_BLACK);
    gfx.fillRect(calX, top, calW, calH, GxEPD_WHITE);
    gfx.drawRect(calX, top, calW, calH, GxEPD_BLACK);

    int hourColW = 40;
    int eventColX = calX + hourColW + 10;
    int nRows = 4;
    int rowH = calH / nRows;
    int hourX = calX + 4;

    char horas[4][3];
    int h = params.dateTime.hour;
    for (int i = 0; i < 4; ++i) {
        snprintf(horas[i], sizeof(horas[i]), "%02d", (h + i) % 24);
    }
    const char* horasPtr[4] = {horas[0], horas[1], horas[2], horas[3]};

    drawCalendarHours(gfx, calX, top, calW, calH, hourColW, nRows, rowH, hourX, horasPtr);
    drawCalendarEventBoxes(gfx, calX, top, calW, calH, eventColX, nRows, params.eventos, params.dateTime.hour);
}
