#ifndef COMPONENT_H
#define COMPONENT_H

#include <Adafruit_GFX.h>

class DisplayParams;

/// Componente de UI: origem em (left, top) quando aplicável (muitas telas usam 0,0).
class Component {
public:
    virtual ~Component() = default;

    virtual void draw(Adafruit_GFX& gfx, const DisplayParams& params, int left, int top) const = 0;
};

#endif
