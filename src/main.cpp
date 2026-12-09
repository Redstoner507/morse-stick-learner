#include <M5Unified.h>
#include "menu.h"

void setup() {

    auto cfg = M5.config();

    M5.begin(cfg);

    M5.Lcd.setRotation(3);

    menuBegin();
}

void loop() {

    M5.update();

    menuUpdate();
}