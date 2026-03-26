#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <GxEPD2_7C.h>
#include "models.h"
#include "settings.h"

class DisplayManager {
public:
    static void init();
    static void drawBootSplash();
    static void draw(const DisplayParams& params);
    /// Teste de cores (TEST_SCREEN): faixas horizontais com as cores do painel
    static void runScreenColorTest();
};

#endif
