#ifndef CALENDAR_GRID_H
#define CALENDAR_GRID_H

#include <Adafruit_GFX.h>
#include <vector>
#include "models.h"
#include "components/calendar_event_component.h"

bool clipEventToGridWindow(int gridStartHour, int evS, int evE, int& outRelStart, int& outRelEnd);

bool intervalsOverlapInWindow(int s1, int e1, int s2, int e2);

void drawCalendarEventBoxes(Adafruit_GFX& gfx, int calX, int calY, int calW, int calH, int eventColX, int nRows,
                            const std::vector<Evento>& eventos, int gridStartHour);

#endif
