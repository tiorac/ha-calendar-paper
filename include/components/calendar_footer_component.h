#ifndef CALENDAR_FOOTER_COMPONENT_H
#define CALENDAR_FOOTER_COMPONENT_H

#include "components/component.h"
#include "components/calendar_day_event_component.h"
#include "components/calendar_quote_component.h"

class CalendarFooterComponent : public Component {
public:
    void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const override;

private:
    CalendarDayEventComponent dayEvents_;
    CalendarQuoteComponent quote_;
};

#endif
