#ifndef CALENDAR_COLORS_H
#define CALENDAR_COLORS_H

#include <Arduino.h>
#include <vector>
#include "models.h"

#include <GxEPD2_7C.h>

extern const uint16_t kCalendarColors[][2];
extern const int kNCalendarColors;

int colorIndexForCalendarName(const std::vector<Evento>& eventos, const String& calName);

#endif
