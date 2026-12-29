#include <M5Unified.h>

#include "app_mode.h"
#include "dictionary.h"
#include "learn.h"
#include "menu.h"
#include "test_mode.h"

namespace {

AppMode currentMode = AppMode::MENU;

void enterMode(AppMode mode) {
    currentMode = mode;

    switch (currentMode) {
    case AppMode::MENU:
        menuBegin();
        break;
    case AppMode::TEST:
        testModeBegin();
        break;
    case AppMode::LEARN:
        learnBegin();
        break;
    case AppMode::DICTIONARY:
        dictionaryBegin();
        break;
    }
}

} // namespace

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Lcd.setRotation(3);
    enterMode(AppMode::MENU);
}

void loop() {
    M5.update();

    switch (currentMode) {
    case AppMode::MENU: {
        AppMode selectedMode = AppMode::MENU;
        if (menuUpdate(selectedMode)) {
            enterMode(selectedMode);
        }
        break;
    }
    case AppMode::TEST:
        if (testModeUpdate()) {
            enterMode(AppMode::MENU);
        }
        break;
    case AppMode::LEARN:
        if (learnUpdate()) {
            enterMode(AppMode::MENU);
        }
        break;
    case AppMode::DICTIONARY:
        if (dictionaryUpdate()) {
            enterMode(AppMode::MENU);
        }
        break;
    }
}
