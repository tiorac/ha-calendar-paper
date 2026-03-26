#ifndef CALENDAR_PAGE_H
#define CALENDAR_PAGE_H

#include "components/component.h"
#include "components/calendar_header_component.h"
#include "components/calendar_hour_event_component.h"
#include "components/calendar_footer_component.h"

class CalendarPage : public Component {
public:
    void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const override;

private:
    CalendarHeaderComponent header_;
    CalendarHourEventComponent hourEvents_;
    CalendarFooterComponent footer_;
};

#endif
