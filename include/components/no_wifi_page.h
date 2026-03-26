#ifndef NO_WIFI_PAGE_H
#define NO_WIFI_PAGE_H

#include "components/component.h"

class NoWifiPage : public Component {
public:
    void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const override;
};

#endif
