#include <Arduino.h>
#include "settings.h"

#if defined(TEST_WIFI) && defined(TEST_SCREEN)
#error Defina apenas um: TEST_WIFI ou TEST_SCREEN (comente o outro em settings.h)
#endif

#if defined(TEST_WIFI)
#include "test_wifi.h"

void setup() {
    test_wifi_setup();
}

void loop() {
    test_wifi_loop();
}

#elif defined(TEST_SCREEN)
#include "test_screen.h"

void setup() {
    test_screen_setup();
}

void loop() {
    test_screen_loop();
}

#else
#include "app.h"

void setup() {
    app_setup();
}

void loop() {
    app_loop();
}

#endif
