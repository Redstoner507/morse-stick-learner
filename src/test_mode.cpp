#include "test_mode.h"

#include <M5Unified.h>

#include <string>

#include "morse.h"

namespace {

constexpr unsigned long LONG_PRESS_MS = 700;
constexpr unsigned long CHARACTER_GAP_MS = 500;
unsigned long buttonBPressTime = 0;
unsigned long lastInputTime = 0;
std::string morseCode;
std::string decodedText;

void drawInput() {
    const int height = M5.Lcd.height();
    M5.Lcd.fillRect(6, 55, M5.Lcd.width() - 12, height - 90, 0x0000);
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    const std::string morseLabel = "Morse : " + morseCode;
    M5.Lcd.drawString(morseLabel.c_str(), 6, 58);
    M5.Lcd.setTextColor(0xFFFF, 0x0000);
    const std::string textLabel = "Texte : " + decodedText;
    M5.Lcd.drawString(textLabel.c_str(), 6, 82);
}

} // namespace

void testModeBegin() {
    buttonBPressTime = 0;
    lastInputTime = 0;
    morseCode.clear();
    decodedText.clear();

    const int width = M5.Lcd.width();
    const int height = M5.Lcd.height();
    M5.Lcd.fillScreen(0x0000);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x07FF, 0x0000);
    M5.Lcd.drawString("MORSE STICK LEARNER", 6, 4);
    M5.Lcd.drawLine(5, 19, width - 5, 19, 0x7BEF);
    M5.Lcd.setTextColor(0xFFFF, 0x0000);
    M5.Lcd.drawString("TEST", 6, 30);
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString("A : point   B : trait", 6, 43);
    drawInput();
    M5.Lcd.drawLine(5, height - 17, width - 5, height - 17, 0x7BEF);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString("B long : MENU", 6, height - 13);
}

bool testModeUpdate() {
    bool inputChanged = false;
    if (M5.BtnA.wasPressed()) {
        lastInputTime = millis();
        morseCode += ".";
        inputChanged = true;
    }

    if (M5.BtnB.wasPressed()) {
        buttonBPressTime = millis();
        lastInputTime = millis();
        morseCode += "-";
        inputChanged = true;
    }

    if (!morseCode.empty() && millis() - lastInputTime > CHARACTER_GAP_MS) {
        const char decoded = morseToChar(morseCode);
        decodedText += decoded == 0 ? '?' : decoded;
        morseCode.clear();
        inputChanged = true;
    }

    if (inputChanged) {
        drawInput();
    }

    return M5.BtnB.isPressed() && millis() - buttonBPressTime >= LONG_PRESS_MS;
}
