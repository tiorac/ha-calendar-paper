#include "components/no_home_assistant_settings_page.h"
#include "models.h"
#include "components/display_text_utils.h"
#include "fonts/DejaVuSans12pt8b.h"
#include "fonts/DejaVuSans9pt8b.h"
#include <GxEPD2_7C.h>

void NoHomeAssistantSettingsPage::draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const {
    (void)left;
    (void)top;
    gfx.setFont(&DejaVuSans12pt8b);
    gfx.setTextColor(GxEPD_BLACK);
    gfx.setCursor(10, 28);
    gfx.print("Home Assistant");
    gfx.setFont(&DejaVuSans9pt8b);
    int y = 56;
    const char* raw = params.configErrorMessage.length() > 0 ? params.configErrorMessage.c_str()
                                                              : "Defina URL, token e HOME_ASSISTANT_CALENDAR_ENTITIES em settings_private.h";
    const String msgDisp = utf8ToLatin1ForDisplay(String(raw));
    printFooterWrapped(gfx, msgDisp.c_str(), 10, y, gfx.width() - 20, 20);
}
