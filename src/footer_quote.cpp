#include "footer_quote.h"
#include "settings.h"
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

void fetchFooterQuote(String& outFrase, String& outAutor) {
    static const char kDefaultFrase[] =
        "Você nunca sabe que resultados virão da sua ação. Mas se você não fizer nada, não existirão resultados";
    static const char kDefaultAutor[] = "Mahatma Gandhi";
    outFrase = kDefaultFrase;
    outAutor = kDefaultAutor;

    const char* urlC = FOOTER_QUOTE_URL;
    if (!urlC || urlC[0] == '\0') {
        Serial.println("[FooterQuote] URL vazia");
        return;
    }
    String url(urlC);
    url.trim();
    if (url.isEmpty()) {
        return;
    }

    HTTPClient http;
    // Cliente precisa viver ate http.end(); senao GET() usa ponteiro invalido e pode mandar HTTP puro na 443.
    WiFiClientSecure clientTls;
    WiFiClient clientHttp;
    if (url.startsWith("https://")) {
        clientTls.setInsecure();
        http.begin(clientTls, url);
    } else if (url.startsWith("http://")) {
        http.begin(clientHttp, url);
    } else {
        Serial.println("[FooterQuote] URL deve comecar com http:// ou https://");
        return;
    }
    http.setTimeout(15000);
    const int code = http.GET();
    const String body = http.getString();

    if (code != 200) {
        http.end();
        return;
    }
    http.end();

    DynamicJsonDocument doc(4096);
    const DeserializationError err = deserializeJson(doc, body);
    if (err) {
        Serial.printf("[FooterQuote] JSON: %s\n", err.c_str());
        return;
    }

    if (doc["frase"].is<const char*>()) {
        const char* f = doc["frase"].as<const char*>();
        if (f && f[0] != '\0') {
            outFrase = f;
        }
    }
    if (doc["autor"].is<const char*>()) {
        const char* a = doc["autor"].as<const char*>();
        if (a && a[0] != '\0') {
            outAutor = a;
        }
    }
}
