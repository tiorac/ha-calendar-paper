#ifndef CALENDAR_HOUR_EVENT_COMPONENT_H
#define CALENDAR_HOUR_EVENT_COMPONENT_H

#include "components/component.h"

/// Grelha de horas + eventos (área branca do calendário).
class CalendarHourEventComponent : public Component {
public:
    void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const override;
};

#endif
