#include "components/display_text_utils.h"
#include "fonts/DejaVuSans9pt8b.h"
#include <cstring>
#include <cstdio>

String utf8ToLatin1ForDisplay(const String& in) {
    String out;
    if (in.isEmpty()) {
        return out;
    }
    out.reserve(in.length());
    size_t i = 0;
    while (i < in.length()) {
        const uint8_t c0 = static_cast<uint8_t>(in[i]);
        if (c0 < 0x80) {
            out += static_cast<char>(c0);
            ++i;
            continue;
        }
        if ((c0 & 0xE0) == 0xC0 && i + 1 < in.length()) {
            const uint8_t c1 = static_cast<uint8_t>(in[i + 1]);
            if ((c1 & 0xC0) != 0x80) {
                ++i;
                continue;
            }
            const uint16_t cp = (static_cast<uint16_t>(c0 & 0x1F) << 6) | (c1 & 0x3F);
            i += 2;
            if (cp <= 0xFF) {
                out += static_cast<char>(cp);
            } else if (cp == 0x2013 || cp == 0x2014) {
                out += '-';
            } else {
                out += '?';
            }
            continue;
        }
        if ((c0 & 0xF0) == 0xE0 && i + 2 < in.length()) {
            const uint8_t c1 = static_cast<uint8_t>(in[i + 1]);
            const uint8_t c2 = static_cast<uint8_t>(in[i + 2]);
            if ((c1 & 0xC0) != 0x80 || (c2 & 0xC0) != 0x80) {
                i += 1;
                continue;
            }
            const uint32_t cp =
                (static_cast<uint32_t>(c0 & 0x0F) << 12) | (static_cast<uint32_t>(c1 & 0x3F) << 6) | (c2 & 0x3F);
            i += 3;
            if (cp == 0x2013UL || cp == 0x2014UL) {
                out += '-';
            } else if (cp == 0x2026UL) {
                out += '.';
                out += '.';
                out += '.';
            } else {
                out += '?';
            }
            continue;
        }
        ++i;
    }
    return out;
}

String ellipsizeLatin1LineToWidth(Adafruit_GFX& gfx, const String& latin1, int maxW) {
    gfx.setFont(&DejaVuSans9pt8b);
    int16_t tbx, tby;
    uint16_t tbw, tbh;
    if (latin1.length() == 0) {
        return latin1;
    }
    gfx.getTextBounds(latin1.c_str(), 0, 0, &tbx, &tby, &tbw, &tbh);
    if (tbw <= static_cast<uint16_t>(maxW)) {
        return latin1;
    }
    String tryBase = latin1;
    while (tryBase.length() > 0) {
        const String tryStr = tryBase + "...";
        gfx.getTextBounds(tryStr.c_str(), 0, 0, &tbx, &tby, &tbw, &tbh);
        if (tbw <= static_cast<uint16_t>(maxW)) {
            return tryStr;
        }
        tryBase.remove(tryBase.length() - 1);
    }
    return String("...");
}

String ellipsizeTitleToWidth(Adafruit_GFX& gfx, const String& text, int maxW) {
    return ellipsizeLatin1LineToWidth(gfx, utf8ToLatin1ForDisplay(text), maxW);
}

void buildEventTitleLines(Adafruit_GFX& gfx, const String& latin1, int maxWidth, std::vector<String>& outLines) {
    outLines.clear();
    if (latin1.length() == 0) {
        return;
    }
    char buffer[256];
    strncpy(buffer, latin1.c_str(), sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    char* saveptr = nullptr;
    char* word = strtok_r(buffer, " ", &saveptr);
    String line = "";
    while (word) {
        const String testLine = line.length() ? (line + " " + String(word)) : String(word);
        int16_t tbx, tby;
        uint16_t tbw, tbh;
        gfx.getTextBounds(testLine.c_str(), 0, 0, &tbx, &tby, &tbw, &tbh);
        if (tbw > static_cast<uint16_t>(maxWidth) && line.length()) {
            outLines.push_back(line);
            line = String(word);
            gfx.getTextBounds(line.c_str(), 0, 0, &tbx, &tby, &tbw, &tbh);
            if (tbw > static_cast<uint16_t>(maxWidth)) {
                outLines.push_back(ellipsizeLatin1LineToWidth(gfx, line, maxWidth));
                line = "";
            }
        } else if (tbw > static_cast<uint16_t>(maxWidth) && !line.length()) {
            outLines.push_back(ellipsizeLatin1LineToWidth(gfx, String(word), maxWidth));
            line = "";
        } else {
            line = testLine;
        }
        word = strtok_r(nullptr, " ", &saveptr);
    }
    if (line.length()) {
        outLines.push_back(line);
    }
}

void drawEventTitleInBox(Adafruit_GFX& gfx, const String& utf8Nome, int boxX, int y1, int boxW, int boxH, int padLeft) {
    gfx.setFont(&DejaVuSans9pt8b);
    const int padTop = 10;
    const int padBottom = 4;
    const int padRight = 4;
    const int lineH = 14;
    const int firstBaselineY = y1 + 2 + padTop + 13;
    const int innerBottom = y1 + boxH - 2 - padBottom;
    const int maxWidth = boxW - padLeft - padRight;
    if (maxWidth < 8) {
        return;
    }

    int maxLines = 1;
    if (innerBottom > firstBaselineY) {
        maxLines = 1 + (innerBottom - firstBaselineY) / lineH;
    }
    if (maxLines < 1) {
        maxLines = 1;
    }
    if (maxLines > 12) {
        maxLines = 12;
    }

    const String latin = utf8ToLatin1ForDisplay(utf8Nome);
    if (latin.length() == 0) {
        return;
    }

    const int textX = boxX + padLeft;

    if (maxLines == 1) {
        gfx.setCursor(textX, firstBaselineY);
        gfx.print(ellipsizeLatin1LineToWidth(gfx, latin, maxWidth));
        return;
    }

    std::vector<String> lines;
    buildEventTitleLines(gfx, latin, maxWidth, lines);
    if (lines.empty()) {
        return;
    }

    if (static_cast<int>(lines.size()) <= maxLines) {
        for (size_t i = 0; i < lines.size(); ++i) {
            gfx.setCursor(textX, firstBaselineY + static_cast<int>(i) * lineH);
            gfx.print(lines[i]);
        }
        return;
    }

    for (int i = 0; i < maxLines - 1; ++i) {
        gfx.setCursor(textX, firstBaselineY + i * lineH);
        gfx.print(lines[static_cast<size_t>(i)]);
    }
    String rest = lines[static_cast<size_t>(maxLines - 1)];
    for (size_t j = static_cast<size_t>(maxLines); j < lines.size(); ++j) {
        rest += " ";
        rest += lines[j];
    }
    gfx.setCursor(textX, firstBaselineY + (maxLines - 1) * lineH);
    gfx.print(ellipsizeLatin1LineToWidth(gfx, rest, maxWidth));
}
