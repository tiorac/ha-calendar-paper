#ifndef DATETIME_HELPER_H
#define DATETIME_HELPER_H

#include <Arduino.h>
#include <time.h>
#include "models.h"
#include "settings.h"


class DateTimeHelper {
public:
    static void init(); // configura NTP
    static DateTimeInfo now(); // retorna struct com data/hora atual
    /// Segundos até o próximo HH:01:00 (estritamente depois do instante atual). Usado para refresco da agenda.
    static unsigned long secondsUntilNextHourAtMinute1();
};

#endif // DATETIME_HELPER_H
