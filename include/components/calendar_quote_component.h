#ifndef CALENDAR_QUOTE_COMPONENT_H
#define CALENDAR_QUOTE_COMPONENT_H

#include "components/component.h"

/// Rodapé: citação + autor (fundo preto).
class CalendarQuoteComponent : public Component {
public:
    void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const override;
};

#endif
