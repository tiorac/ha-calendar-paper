#ifndef NO_HOME_ASSISTANT_SETTINGS_PAGE_H
#define NO_HOME_ASSISTANT_SETTINGS_PAGE_H

#include "components/component.h"

class NoHomeAssistantSettingsPage : public Component {
public:
    void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const override;
};

#endif
