#include "components/calendar_page.h"
#include "models.h"

void CalendarPage::draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const {
    header_.draw(gfx, params, left, top);
    const int calY = params.agendaStale ? 132 : 110;
    hourEvents_.draw(gfx, params, left, calY);
    footer_.draw(gfx, params, left, top);
}
