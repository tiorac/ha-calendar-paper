#include "components/calendar_grid.h"
#include "components/calendar_colors.h"
#include <Arduino.h>

bool clipEventToGridWindow(int gridStartHour, int evS, int evE, int& outRelStart, int& outRelEnd) {
    if (evE <= evS) {
        evE += 1440;
    }
    const int W = gridStartHour * 60;
    const int Wend = W + 240;

    if (Wend <= 1440) {
        const int cs = evS > W ? evS : W;
        const int ce = evE < Wend ? evE : Wend;
        if (ce <= cs) {
            return false;
        }
        outRelStart = cs - W;
        outRelEnd = ce - W;
        return true;
    }

    const int wrapEnd = Wend - 1440;
    int rs = 240;
    int re = 0;
    bool ok = false;

    const int cs1 = evS > W ? evS : W;
    const int ce1 = evE < 1440 ? evE : 1440;
    if (ce1 > cs1) {
        rs = cs1 - W;
        re = ce1 - W;
        ok = true;
    }

    if (evE > 1440) {
        const int cs2 = evS > 1440 ? evS : 1440;
        const int ce2 = evE < Wend ? evE : Wend;
        if (ce2 > cs2) {
            const int rrs = cs2 - W;
            const int rre = ce2 - W;
            if (!ok) {
                rs = rrs;
                re = rre;
                ok = true;
            } else {
                if (rrs < rs) {
                    rs = rrs;
                }
                if (rre > re) {
                    re = rre;
                }
            }
        }
    }

    if (evE <= 1440 && evS < wrapEnd) {
        const int cs3 = evS > 0 ? evS : 0;
        const int ce3 = evE < wrapEnd ? evE : wrapEnd;
        if (ce3 > cs3) {
            const int rrs = 1440 - W + cs3;
            const int rre = 1440 - W + ce3;
            if (!ok) {
                rs = rrs;
                re = rre;
                ok = true;
            } else {
                if (rrs < rs) {
                    rs = rrs;
                }
                if (rre > re) {
                    re = rre;
                }
            }
        }
    }

    if (!ok || re <= rs) {
        return false;
    }
    outRelStart = rs;
    outRelEnd = re;
    return true;
}

bool intervalsOverlapInWindow(int s1, int e1, int s2, int e2) {
    if (e1 <= s1 || e2 <= s2) {
        return false;
    }
    const int a = s1 > s2 ? s1 : s2;
    const int b = e1 < e2 ? e1 : e2;
    return a < b;
}

void drawCalendarEventBoxes(Adafruit_GFX& gfx, int calX, int calY, int calW, int calH, int eventColX, int nRows,
                            const std::vector<Evento>& eventos, int gridStartHour) {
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

    constexpr int windowMin = 240;

    struct ClipInfo {
        const Evento* ev;
        int relStart;
        int relEnd;
        int y1;
        int y2;
        int boxH;
        int corIdx;
        EventColPlacement placement;
    };

    std::vector<ClipInfo> clips;
    clips.reserve(eventos.size());

    for (const auto& ev : eventos) {
        int evS = ev.inicio_hora * 60 + ev.inicio_min;
        int evE = ev.fim_hora * 60 + ev.fim_min;

        int relStart = 0;
        int relEnd = 0;
        if (!clipEventToGridWindow(gridStartHour, evS, evE, relStart, relEnd)) {
            continue;
        }

        int corIdx = 0;
        for (size_t c = 0; c < calendarios.size(); ++c) {
            if (ev.calendario == calendarios[c]) {
                corIdx = static_cast<int>(c % static_cast<size_t>(kNCalendarColors));
                break;
            }
        }

        int y1 = calY + (relStart * calH) / windowMin;
        int y2 = calY + (relEnd * calH) / windowMin;
        int boxH = y2 - y1;
        const int minBoxH = (20 * calH) / windowMin;
        if (boxH < minBoxH) {
            boxH = minBoxH;
        }

        ClipInfo ci;
        ci.ev = &ev;
        ci.relStart = relStart;
        ci.relEnd = relEnd;
        ci.y1 = y1;
        ci.y2 = y2;
        ci.boxH = boxH;
        ci.corIdx = corIdx;
        ci.placement = EventColPlacement::Full;
        clips.push_back(ci);
    }

    for (size_t i = 0; i < clips.size(); ++i) {
        for (size_t j = 0; j < i; ++j) {
            if (intervalsOverlapInWindow(clips[i].relStart, clips[i].relEnd, clips[j].relStart, clips[j].relEnd)) {
                clips[j].placement = EventColPlacement::LeftHalf;
                clips[i].placement = EventColPlacement::RightHalf;
                break;
            }
        }
    }

    const int fullW = calW - (eventColX - calX) - 5;
    const int eventRight = eventColX + fullW;
    int splitX = gfx.width() / 2;
    if (splitX <= eventColX || splitX >= eventRight) {
        splitX = eventColX + fullW / 2;
    }

    for (const auto& c : clips) {
        const Evento& ev = *c.ev;
        uint16_t corFundo = kCalendarColors[c.corIdx][0];
        uint16_t corTexto = kCalendarColors[c.corIdx][1];
        const int y1 = c.y1;
        const int boxH = c.boxH;

        int boxX = eventColX;
        int boxW = fullW;
        switch (c.placement) {
            case EventColPlacement::Full:
                break;
            case EventColPlacement::LeftHalf:
                boxX = eventColX;
                boxW = splitX - eventColX;
                break;
            case EventColPlacement::RightHalf:
                boxX = splitX;
                boxW = eventRight - splitX;
                break;
        }

        CalendarEventComponent::draw(gfx, ev, boxX, y1, boxW, boxH, corFundo, corTexto, c.placement);
    }
}
