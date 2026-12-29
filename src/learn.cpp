#include "learn.h"

#include <M5Unified.h>

namespace {

constexpr unsigned long LONG_PRESS_MS = 700;
unsigned long buttonBPressTime = 0;

} // namespace

void learnBegin() {
    buttonBPressTime = 0;

    const int width = M5.Lcd.width();
    const int height = M5.Lcd.height();
    M5.Lcd.fillScreen(0x0000);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x07FF, 0x0000);
    M5.Lcd.drawString("MORSE STICK LEARNER", 6, 4);
    M5.Lcd.drawLine(5, 19, width - 5, 19, 0x7BEF);
    M5.Lcd.setTextColor(0xFFFF, 0x0000);
    M5.Lcd.drawString("APPRENDRE", 6, 30);
    M5.Lcd.drawLine(5, height - 17, width - 5, height - 17, 0x7BEF);
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString("Maintenir B : MENU", 6, height - 13);
}

bool learnUpdate() {
    if (M5.BtnB.wasPressed()) {
        buttonBPressTime = millis();
    }

    return M5.BtnB.isPressed() && millis() - buttonBPressTime >= LONG_PRESS_MS;
}
