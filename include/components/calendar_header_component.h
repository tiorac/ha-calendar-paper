#ifndef CALENDAR_HEADER_COMPONENT_H
#define CALENDAR_HEADER_COMPONENT_H

#include "components/component.h"

class CalendarHeaderComponent : public Component {
public:
    void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const override;
};

#endif
