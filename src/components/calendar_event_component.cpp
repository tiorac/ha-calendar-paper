#include "components/calendar_event_component.h"
#include "components/display_text_utils.h"
#include "fonts/DejaVuSans9pt8b.h"
#include "fonts/DejaVuSans12pt8b.h"
#include <GxEPD2_7C.h>

namespace CalendarEventComponent {

void draw(Adafruit_GFX& gfx, const Evento& ev, int boxX, int y1, int boxW, int boxH, uint16_t corFundo, uint16_t corTexto,
          EventColPlacement placement) {
    gfx.fillRect(boxX, y1 + 2, boxW, boxH - 4, corFundo);
    gfx.drawRect(boxX, y1 + 2, boxW, boxH - 4, GxEPD_BLACK);
    gfx.setFont(&DejaVuSans9pt8b);
    gfx.setTextColor(corTexto);
    const int padLeft = (placement == EventColPlacement::RightHalf) ? 3 : 5;
    drawEventTitleInBox(gfx, ev.nome, boxX, y1, boxW, boxH, padLeft);
    gfx.setFont(&DejaVuSans12pt8b);
    gfx.setTextColor(GxEPD_BLACK);
}

} // namespace CalendarEventComponent
