#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <cstring>
#include <time.h>
#include "home_assistant_helper.h"

static String g_baseUrl;

static bool tokenLooksConfigured(const String& t) {
    if (t.isEmpty()) return false;
    if (t.indexOf("your_") >= 0) return false;
    if (t.indexOf("COLOQUE_") >= 0) return false;
    return true;
}

static void normalizeBaseUrl(String& base) {
    while (base.length() && base.endsWith("/")) {
        base.remove(base.length() - 1);
    }
}

static String urlEncodeQuery(const char* s) {
    String out;
    for (const char* p = s; *p; ++p) {
        unsigned char c = static_cast<unsigned char>(*p);
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
            out += static_cast<char>(c);
        } else if (c == ' ') {
            out += '+';
        } else {
            char buf[4];
            snprintf(buf, sizeof(buf), "%%%02X", c);
            out += buf;
        }
    }
    return out;
}

static String toIsoLocal(const DateTimeInfo& dt) {
    char buf[40];
    int absOff = GMT_OFFSET < 0 ? -GMT_OFFSET : GMT_OFFSET;
    char sign = GMT_OFFSET >= 0 ? '+' : '-';
    snprintf(buf, sizeof(buf), "%04d-%02d-%02dT%02d:%02d:00%c%02d:00",
             dt.year, dt.month, dt.day, dt.hour, dt.minute, sign, absOff);
    return String(buf);
}

static void addHours(DateTimeInfo& dt, int hours) {
    int total = dt.hour + hours;
    while (total >= 24) {
        total -= 24;
        dt.day += 1;
    }
    dt.hour = total;
}

static bool parseHaDateTime(const char* iso, int& outH, int& outM) {
    if (!iso) return false;
    const char* t = strchr(iso, 'T');
    if (!t) return false;
    if (sscanf(t + 1, "%2d:%2d", &outH, &outM) != 2) return false;
    return true;
}

static void splitEntityList(const char* spec, std::vector<String>& out) {
    String s(spec);
    int start = 0;
    while (start < static_cast<int>(s.length())) {
        int comma = s.indexOf(',', start);
        String part = comma < 0 ? s.substring(start) : s.substring(start, comma);
        part.trim();
        if (part.length()) {
            out.push_back(part);
        }
        if (comma < 0) break;
        start = comma + 1;
    }
}

static String friendlyCalendarName(const String& entityId) {
    int dot = entityId.lastIndexOf('.');
    if (dot >= 0 && dot + 1 < static_cast<int>(entityId.length())) {
        return entityId.substring(dot + 1);
    }
    return entityId;
}

static DateTimeInfo dayPlusOne(const DateTimeInfo& d) {
    struct tm t = {};
    t.tm_sec = 0;
    t.tm_min = 0;
    t.tm_hour = 0;
    t.tm_mday = d.day;
    t.tm_mon = d.month - 1;
    t.tm_year = d.year - 1900;
    t.tm_isdst = -1;
    time_t sec = mktime(&t);
    if (sec == (time_t)-1) {
        DateTimeInfo r = d;
        r.hour = 0;
        r.minute = 0;
        r.day += 1;
        return r;
    }
    sec += 86400;
    struct tm* n = localtime(&sec);
    DateTimeInfo r;
    r.day = n->tm_mday;
    r.month = n->tm_mon + 1;
    r.year = n->tm_year + 1900;
    r.hour = 0;
    r.minute = 0;
    r.weekday = n->tm_wday;
    return r;
}

/// iCal: end.date é exclusivo; hoje está no evento se start <= hoje < end (strings ISO YYYY-MM-DD).
static bool allDayIsTodayInRange(const char* startDate, const char* endDate, const DateTimeInfo& now) {
    if (!startDate || !endDate) return false;
    char today[12];
    snprintf(today, sizeof(today), "%04d-%02d-%02d", now.year, now.month, now.day);
    return strcmp(today, startDate) >= 0 && strcmp(today, endDate) < 0;
}

static void appendAllDayEventsForToday(const String& entityId, const String& displayName, const DateTimeInfo& now, std::vector<Evento>& out, int maxTotal) {
    if (static_cast<int>(out.size()) >= maxTotal) return;

    DateTimeInfo dayStart = now;
    dayStart.hour = 0;
    dayStart.minute = 0;
    DateTimeInfo dayEndExcl = dayPlusOne(now);
    dayEndExcl.hour = 0;
    dayEndExcl.minute = 0;

    String startIso = toIsoLocal(dayStart);
    String endIso = toIsoLocal(dayEndExcl);
    String path = String("/api/calendars/") + entityId + "?start=" + urlEncodeQuery(startIso.c_str()) + "&end=" + urlEncodeQuery(endIso.c_str());
    String url = g_baseUrl + path;

    HTTPClient http;
    WiFiClientSecure client;
    client.setInsecure();
    http.begin(client, url);
    http.addHeader("Authorization", String("Bearer ") + String(HOME_ASSISTANT_TOKEN));
    http.addHeader("Content-Type", "application/json");
    int code = http.GET();
    String body = http.getString();
    http.end();

    if (code != 200) {
        Serial.printf("[HA] all-day GET %s -> %d\n", entityId.c_str(), code);
        return;
    }

    DynamicJsonDocument doc(16384);
    DeserializationError err = deserializeJson(doc, body);
    if (err) {
        Serial.printf("[HA] all-day JSON: %s\n", err.c_str());
        return;
    }

    JsonArray arr;
    if (doc.is<JsonArray>()) {
        arr = doc.as<JsonArray>();
    } else if (doc["events"].is<JsonArray>()) {
        arr = doc["events"].as<JsonArray>();
    } else {
        return;
    }

    for (JsonObject ev : arr) {
        if (static_cast<int>(out.size()) >= maxTotal) return;

        const char* sd = ev["start"]["date"];
        const char* ed = ev["end"]["date"];
        if (!sd || !ed) continue;
        if (!allDayIsTodayInRange(sd, ed, now)) continue;

        const char* summary = ev["summary"] | "(Sem titulo)";
        Evento e;
        e.nome = String(summary);
        e.calendario = displayName;
        e.inicio_hora = 0;
        e.inicio_min = 0;
        e.fim_hora = 0;
        e.fim_min = 0;
        out.push_back(e);
    }
}

static std::vector<Evento> fetchCalendarEvents(const String& entityId, const String& displayName, const DateTimeInfo& now, int maxEventos) {
    std::vector<Evento> eventos;
    if (maxEventos <= 0) return eventos;

    DateTimeInfo endDt = now;
    addHours(endDt, 4);
    String startIso = toIsoLocal(now);
    String endIso = toIsoLocal(endDt);
    String path = String("/api/calendars/") + entityId + "?start=" + urlEncodeQuery(startIso.c_str()) + "&end=" + urlEncodeQuery(endIso.c_str());
    String url = g_baseUrl + path;

    HTTPClient http;
    WiFiClientSecure client;
    client.setInsecure();
    http.begin(client, url);
    http.addHeader("Authorization", String("Bearer ") + String(HOME_ASSISTANT_TOKEN));
    http.addHeader("Content-Type", "application/json");
    int code = http.GET();
    String body = http.getString();
    http.end();

    if (code != 200) {
        Serial.printf("[HA] GET %s -> %d\n", entityId.c_str(), code);
        return eventos;
    }

    DynamicJsonDocument doc(16384);
    DeserializationError err = deserializeJson(doc, body);
    if (err) {
        Serial.printf("[HA] JSON erro: %s\n", err.c_str());
        return eventos;
    }

    JsonArray arr;
    if (doc.is<JsonArray>()) {
        arr = doc.as<JsonArray>();
    } else if (doc["events"].is<JsonArray>()) {
        arr = doc["events"].as<JsonArray>();
    } else {
        return eventos;
    }

    for (JsonObject ev : arr) {
        if (static_cast<int>(eventos.size()) >= maxEventos) break;

        const char* summary = ev["summary"] | "(Sem titulo)";
        const char* startStr = nullptr;
        if (ev["start"]["dateTime"]) {
            startStr = ev["start"]["dateTime"];
        } else if (ev["start"]["date"]) {
            continue;
        } else if (ev["start"].is<const char*>()) {
            startStr = ev["start"].as<const char*>();
        }
        if (!startStr) continue;

        const char* endStr = nullptr;
        if (ev["end"]["dateTime"]) {
            endStr = ev["end"]["dateTime"];
        } else if (ev["end"]["date"]) {
            continue;
        } else if (ev["end"].is<const char*>()) {
            endStr = ev["end"].as<const char*>();
        }
        if (!endStr) continue;

        int sh = 0, sm = 0, eh = 0, em = 0;
        if (!parseHaDateTime(startStr, sh, sm) || !parseHaDateTime(endStr, eh, em)) continue;

        Evento e;
        e.nome = String(summary);
        e.inicio_hora = sh;
        e.inicio_min = sm;
        e.fim_hora = eh;
        e.fim_min = em;
        e.calendario = displayName;
        eventos.push_back(e);
    }

    return eventos;
}

void HomeAssistantHelper::init() {
    g_baseUrl = String(HOME_ASSISTANT_BASE_URL);
    normalizeBaseUrl(g_baseUrl);
    Serial.printf("[HA] init baseUrl len=%u configured=%d\n", static_cast<unsigned>(g_baseUrl.length()), isConfigured() ? 1 : 0);
}

bool HomeAssistantHelper::isConfigured() {
    if (!tokenLooksConfigured(String(HOME_ASSISTANT_TOKEN))) return false;
    String base = String(HOME_ASSISTANT_BASE_URL);
    normalizeBaseUrl(base);
    if (base.isEmpty()) return false;
    String ents(HOME_ASSISTANT_CALENDAR_ENTITIES);
    ents.trim();
    if (ents.isEmpty()) return false;
    if (ents == "calendar.exemplo") return false;
    std::vector<String> list;
    splitEntityList(HOME_ASSISTANT_CALENDAR_ENTITIES, list);
    return !list.empty();
}

std::vector<Evento> HomeAssistantHelper::getEvents(const DateTimeInfo& now, int maxEventos) {
    std::vector<Evento> all;
    if (!isConfigured()) return all;

    std::vector<String> entities;
    splitEntityList(HOME_ASSISTANT_CALENDAR_ENTITIES, entities);
    if (entities.empty()) return all;

    for (const String& entityId : entities) {
        if (static_cast<int>(all.size()) >= maxEventos) break;
        String name = friendlyCalendarName(entityId);
        auto part = fetchCalendarEvents(entityId, name, now, maxEventos - static_cast<int>(all.size()));
        for (const auto& e : part) {
            all.push_back(e);
            if (static_cast<int>(all.size()) >= maxEventos) break;
        }
    }
    return all;
}

void HomeAssistantHelper::getTodayAllDayEvents(const DateTimeInfo& now, std::vector<Evento>& out, int maxCount) {
    out.clear();
    if (!isConfigured() || maxCount <= 0) return;

    std::vector<String> entities;
    splitEntityList(HOME_ASSISTANT_CALENDAR_ENTITIES, entities);
    for (const String& entityId : entities) {
        if (static_cast<int>(out.size()) >= maxCount) break;
        String name = friendlyCalendarName(entityId);
        appendAllDayEventsForToday(entityId, name, now, out, maxCount);
    }
}
