#if __has_include("settings_private.h")
#include "settings_private.h"
#endif

#define CS_PIN   2
#define DC_PIN   22
#define RST_PIN  21
#define BUSY_PIN 13

#define GMT_OFFSET -3

// --- Testes de hardware (descomente um de cada vez; não defina os dois) ---
// #define TEST_WIFI
// #define TEST_SCREEN

#ifndef AGENDA_WIFI_LOST_AFTER_MINUTES
#define AGENDA_WIFI_LOST_AFTER_MINUTES 5
#endif
/// Fallback (segundos de espera) se o relógio NTP não estiver disponível; com hora válida usa HH:01.
#ifndef AGENDA_REFRESH_MINUTES
#define AGENDA_REFRESH_MINUTES 60
#endif

#ifndef MY_SETTINGS_H
#define MY_SETTINGS_H

#define WIFI_SSID "MySSID"
#define WIFI_PASSWORD "MyPassword"

// URL base do Home Assistant (sem barra final). Exemplo público:
#define HOME_ASSISTANT_BASE_URL "https://automacao.toquinha.com.br"
// Token de longa duração (Perfil → tokens). Substitua no settings_private.h
#define HOME_ASSISTANT_TOKEN "your_long_lived_access_token"
// Entity IDs dos calendários, separados por vírgula (Integrações → Calendário)
#define HOME_ASSISTANT_CALENDAR_ENTITIES "calendar.exemplo"

// JSON com "frase" e "autor" (rodapé). Vazio = usa texto padrão. Pode sobrescrever em settings_private.h
#ifndef FOOTER_QUOTE_URL
#define FOOTER_QUOTE_URL ""
#endif

#endif
