#include "components/no_wifi_page.h"
#include "models.h"
#include "fonts/DejaVuSans24pt8b.h"
#include <GxEPD2_7C.h>

void NoWifiPage::draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const {
    (void)params;
    (void)left;
    (void)top;
    gfx.setFont(&DejaVuSans24pt8b);
    gfx.setTextColor(GxEPD_BLACK);
    const char* msg = ":-( Sem conexao";
    int16_t tbx, tby;
    uint16_t tbw, tbh;
    gfx.getTextBounds(msg, 0, 0, &tbx, &tby, &tbw, &tbh);
    int x = (gfx.width() - (int)tbw) / 2 - tbx;
    int y = gfx.height() / 2;
    gfx.setCursor(x, y);
    gfx.print(msg);
}
