#include "datetime_helper.h"
#include "settings.h"

void DateTimeHelper::init() {
    configTime(GMT_OFFSET * 3600, 0, "pool.ntp.org", "time.nist.gov");
}

DateTimeInfo DateTimeHelper::now() {
    DateTimeInfo info{};
    struct tm timeinfo;
    if (getLocalTime(&timeinfo)) {
        info.day = timeinfo.tm_mday;
        info.month = timeinfo.tm_mon + 1;
        info.year = timeinfo.tm_year + 1900;
        info.hour = timeinfo.tm_hour;
        info.minute = timeinfo.tm_min;
        info.weekday = timeinfo.tm_wday;
    }
    return info;
}

unsigned long DateTimeHelper::secondsUntilNextHourAtMinute1() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        return (unsigned long)AGENDA_REFRESH_MINUTES * 60UL;
    }
    const long nowSec =
        (long)timeinfo.tm_hour * 3600L + (long)timeinfo.tm_min * 60L + (long)timeinfo.tm_sec;
    for (int hour = 0; hour < 24; ++hour) {
        const long t = (long)hour * 3600L + 60L;
        if (t > nowSec) {
            return (unsigned long)(t - nowSec);
        }
    }
    return (unsigned long)(24L * 3600L + 60L - nowSec);
}
