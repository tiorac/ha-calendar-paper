#include "components/calendar_footer_component.h"
#include "models.h"

void CalendarFooterComponent::draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const {
    if (!params.footerAllDayRows.empty()) {
        dayEvents_.draw(gfx, params, left, top);
    } else {
        quote_.draw(gfx, params, left, top);
    }
}
