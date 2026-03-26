#include "components/calendar_quote_component.h"
#include "models.h"
#include "components/display_text_utils.h"
#include "fonts/DejaVuSans9pt8b.h"
#include <GxEPD2_7C.h>

void CalendarQuoteComponent::draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const {
    (void)top;
    static const char kDefaultFrase[] =
        "Você nunca sabe que resultados virão da sua ação. Mas se você não fizer nada, não existirão resultados";
    static const char kDefaultAutor[] = "Mahatma Gandhi";
    const char* f =
        (params.footerFrase.length() > 0 && params.footerFrase[0]) ? params.footerFrase.c_str() : kDefaultFrase;
    const char* a =
        (params.footerAutor.length() > 0 && params.footerAutor[0]) ? params.footerAutor.c_str() : kDefaultAutor;
    const String fraseDisp = utf8ToLatin1ForDisplay(String(f));
    const String autorDisp = utf8ToLatin1ForDisplay(String(a));

    int footerX = left + 10;
    int footerH = 90;
    int footerW = gfx.width() - 20;
    int footerY = gfx.height() - footerH - 10;
    gfx.fillRect(footerX, footerY, footerW, footerH, GxEPD_BLACK);
    gfx.drawRect(footerX, footerY, footerW, footerH, GxEPD_WHITE);

    gfx.setFont(&DejaVuSans9pt8b);
    gfx.setTextColor(GxEPD_WHITE);
    int margin = 10;
    int wrapX = footerX + margin;
    int wrapY = footerY + 24;
    int wrapW = footerW - 2 * margin;
    int lineH = 20;
    printFooterWrapped(gfx, fraseDisp.c_str(), wrapX, wrapY, wrapW, lineH);

    gfx.setFont(&DejaVuSans9pt8b);
    int16_t tbx, tby;
    uint16_t tbw, tbh;
    gfx.getTextBounds(autorDisp.c_str(), 0, 0, &tbx, &tby, &tbw, &tbh);
    int autorX = footerX + footerW - tbw - 10;
    int autorY = footerY + footerH - 12;
    gfx.setCursor(autorX, autorY);
    gfx.print(autorDisp);
    gfx.setTextColor(GxEPD_BLACK);
}
