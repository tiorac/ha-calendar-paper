#ifndef HOME_ASSISTANT_HELPER_H
#define HOME_ASSISTANT_HELPER_H

#include <Arduino.h>
#include <vector>
#include "models.h"
#include "settings.h"

class HomeAssistantHelper {
public:
    static void init();
    static bool isConfigured();
    static std::vector<Evento> getEvents(const DateTimeInfo& now, int maxEventos);
    /// Eventos de dia inteiro que incluam hoje (start/end em `date`), até `maxCount` (ex.: 3), ordem das entidades em settings.
    static void getTodayAllDayEvents(const DateTimeInfo& now, std::vector<Evento>& out, int maxCount);
};

#endif
