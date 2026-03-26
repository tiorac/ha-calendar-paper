#include <Arduino.h>
#include <vector>

#ifndef MODELS_H
#define MODELS_H


enum class WiFiStatus {
    None,
    Excellent,
    Good,
    Fair,
    Poor
};

enum class AppState {
    Disconnected,
    HomeAssistantConfigError,
    Agenda
};

struct Evento {
    String nome;
    int inicio_hora;
    int inicio_min;
    int fim_hora;
    int fim_min;
    String calendario;
};

struct DateTimeInfo {
    int day;
    int month;
    int year;
    int hour;
    int minute;
    int weekday;


    String getDay() const {
        char buf[3];
        snprintf(buf, sizeof(buf), "%02d", day);
        return String(buf);
    }

    String getMonthName() const {
        static const char* names[] = {"Janeiro", "Fevereiro", "Março", "Abril", "Maio", "Junho", "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"};
        if (month >= 1 && month <= 12) return String(names[month - 1]);
        return String("");
    }

    String getYear() const {
        char buf[5];
        snprintf(buf, sizeof(buf), "%04d", year);
        return String(buf);
    }

    String getWeekdayName() const {
        static const char* names[] = {"Domingo", "Segunda-feira", "Terça-feira", "Quarta-feira", "Quinta-feira", "Sexta-feira", "Sábado"};
        if (weekday >= 0 && weekday <= 6) return String(names[weekday]);
        return String("");
    }
};

class DisplayParams {
public:
    AppState state = AppState::Disconnected;
    WiFiStatus wifiStatus = WiFiStatus::None;
    DateTimeInfo dateTime{};
    std::vector<Evento> eventos;
    bool agendaStale = false;
    String configErrorMessage;
    /// Rodapé (citação + autor); preenchidos por fetchFooterQuote em app_loop
    String footerFrase;
    String footerAutor;
    /// Até 3 eventos de dia inteiro (hoje): `nome` = título, `calendario` = cor na grelha. Vazio = citação.
    std::vector<Evento> footerAllDayRows;

    DisplayParams() = default;

    DisplayParams(AppState appState, WiFiStatus status, const DateTimeInfo& dt, const std::vector<Evento>& evts)
        : state(appState), wifiStatus(status), dateTime(dt), eventos(evts) {}
};

#endif // MODELS_H
