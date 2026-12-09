#pragma once

#include <Arduino.h>

enum class AppMode : uint8_t {
    MENU,
    TEST,
    DICTIONNAIRE
};

void menuBegin();
void menuUpdate();

AppMode menuGetMode();