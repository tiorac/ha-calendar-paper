#ifndef DISPLAY_TEXT_UTILS_H
#define DISPLAY_TEXT_UTILS_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <vector>
#include <cstring>
#include <cstdio>

String utf8ToLatin1ForDisplay(const String& in);

String ellipsizeLatin1LineToWidth(Adafruit_GFX& gfx, const String& latin1, int maxW);
String ellipsizeTitleToWidth(Adafruit_GFX& gfx, const String& text, int maxW);

void buildEventTitleLines(Adafruit_GFX& gfx, const String& latin1, int maxWidth, std::vector<String>& outLines);

void drawEventTitleInBox(Adafruit_GFX& gfx, const String& utf8Nome, int boxX, int y1, int boxW, int boxH, int padLeft);

template<typename DisplayT>
void printFooterWrapped(DisplayT& display, const char* text, int x, int y, int maxWidth, int lineHeight) {
    char buffer[256];
    strncpy(buffer, text, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    int cursorY = y;
    char* saveptr = nullptr;
    char* word = strtok_r(buffer, " ", &saveptr);
    char line[256] = "";
    while (word) {
        char testLine[256];
        if (line[0] != '\0') {
            snprintf(testLine, sizeof(testLine), "%s %s", line, word);
        } else {
            snprintf(testLine, sizeof(testLine), "%s", word);
        }
        int16_t tbx, tby;
        uint16_t tbw, tbh;
        display.getTextBounds(testLine, x, cursorY, &tbx, &tby, &tbw, &tbh);
        if (tbw > maxWidth && line[0] != '\0') {
            display.getTextBounds(line, x, cursorY, &tbx, &tby, &tbw, &tbh);
            int cx = x + (maxWidth - tbw) / 2 - tbx;
            if (cx < x) cx = x;
            display.setCursor(cx, cursorY);
            display.print(line);
            cursorY += lineHeight;
            snprintf(line, sizeof(line), "%s", word);
        } else {
            snprintf(line, sizeof(line), "%s", testLine);
        }
        word = strtok_r(nullptr, " ", &saveptr);
    }
    if (line[0] != '\0') {
        int16_t tbx, tby;
        uint16_t tbw, tbh;
        display.getTextBounds(line, x, cursorY, &tbx, &tby, &tbw, &tbh);
        int cx = x + (maxWidth - tbw) / 2 - tbx;
        if (cx < x) cx = x;
        display.setCursor(cx, cursorY);
        display.print(line);
    }
}

#endif
