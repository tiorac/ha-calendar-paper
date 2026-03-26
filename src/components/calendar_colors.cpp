#include "components/calendar_colors.h"

const uint16_t kCalendarColors[][2] = {
    {GxEPD_BLUE, GxEPD_WHITE},
    {GxEPD_RED, GxEPD_WHITE},
    {GxEPD_GREEN, GxEPD_BLACK},
    {GxEPD_YELLOW, GxEPD_BLACK},
    {GxEPD_ORANGE, GxEPD_BLACK},
};
const int kNCalendarColors = sizeof(kCalendarColors) / sizeof(kCalendarColors[0]);

int colorIndexForCalendarName(const std::vector<Evento>& eventos, const String& calName) {
    std::vector<String> calendarios;
    for (const auto& ev : eventos) {
        bool found = false;
        for (const auto& nome : calendarios) {
            if (ev.calendario == nome) {
                found = true;
                break;
            }
        }
        if (!found) {
            calendarios.push_back(ev.calendario);
        }
    }
    for (size_t c = 0; c < calendarios.size(); ++c) {
        if (calendarios[c] == calName) {
            return static_cast<int>(c % static_cast<size_t>(kNCalendarColors));
        }
    }
    return static_cast<int>(calendarios.size() % static_cast<size_t>(kNCalendarColors));
}
