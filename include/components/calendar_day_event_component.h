#ifndef CALENDAR_DAY_EVENT_COMPONENT_H
#define CALENDAR_DAY_EVENT_COMPONENT_H

#include "components/component.h"

/// Rodapé: até 3 faixas com eventos de dia inteiro.
class CalendarDayEventComponent : public Component {
public:
    void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const override;
};

#endif
