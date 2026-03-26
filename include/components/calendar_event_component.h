#ifndef CALENDAR_EVENT_COMPONENT_H
#define CALENDAR_EVENT_COMPONENT_H

#include <Adafruit_GFX.h>
#include "models.h"

enum class EventColPlacement { Full, LeftHalf, RightHalf };

namespace CalendarEventComponent {
void draw(Adafruit_GFX& gfx, const Evento& ev, int boxX, int y1, int boxW, int boxH, uint16_t corFundo, uint16_t corTexto,
          EventColPlacement placement);
}

#endif
