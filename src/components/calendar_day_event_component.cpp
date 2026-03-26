#include "components/calendar_day_event_component.h"
#include "models.h"
#include "components/calendar_colors.h"
#include "components/display_text_utils.h"
#include "fonts/DejaVuSans9pt8b.h"
#include <GxEPD2_7C.h>

void CalendarDayEventComponent::draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const {
    (void)top;
    const int footerX = left + 10;
    const int footerH = 90;
    const int footerW = gfx.width() - 20;
    const int footerY = gfx.height() - footerH - 10;
    const int rowH = footerH / 3;
    const int margin = 8;
    const int textMaxW = footerW - 2 * margin;

    const int n = static_cast<int>(params.footerAllDayRows.size());
    for (int i = 0; i < 3; ++i) {
        const int ry = footerY + i * rowH;
        if (i < n) {
            const Evento& ev = params.footerAllDayRows[static_cast<size_t>(i)];
            const int idx = colorIndexForCalendarName(params.eventos, ev.calendario);
            const uint16_t bg = kCalendarColors[idx][0];
            const uint16_t fg = kCalendarColors[idx][1];
            gfx.fillRect(footerX, ry, footerW, rowH, bg);
            gfx.setFont(&DejaVuSans9pt8b);
            gfx.setTextColor(fg);
            const String line = ellipsizeTitleToWidth(gfx, ev.nome, textMaxW);
            const int textY = ry + rowH - 7;
            gfx.setCursor(footerX + margin, textY);
            gfx.print(line);
        } else {
            gfx.fillRect(footerX, ry, footerW, rowH, GxEPD_WHITE);
        }
    }
    gfx.drawRect(footerX, footerY, footerW, footerH, GxEPD_BLACK);
    gfx.drawLine(footerX, footerY + rowH, footerX + footerW, footerY + rowH, GxEPD_BLACK);
    gfx.drawLine(footerX, footerY + 2 * rowH, footerX + footerW, footerY + 2 * rowH, GxEPD_BLACK);
    gfx.setTextColor(GxEPD_BLACK);
}
