#include <Arduino.h>
#include "test_screen.h"
#include "display_manager.h"

void test_screen_setup() {
    Serial.begin(115200);
    delay(300);
    Serial.println("\n=== TEST_SCREEN ===");
    DisplayManager::init();
    DisplayManager::runScreenColorTest();
    Serial.println("=== fim TEST_SCREEN ===\n");
}

void test_screen_loop() {
    delay(60000);
}
