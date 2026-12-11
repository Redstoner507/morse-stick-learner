#include "dictionary.h"

#include <M5Unified.h>

#include "morse.h"

namespace {

constexpr uint8_t ROWS_PER_PAGE = 5;
constexpr unsigned long LONG_PRESS_MS = 700;

size_t firstEntry = 0;
unsigned long btnBPressTime = 0;
bool btnBLongPressHandled = false;

void drawDictionary() {
    const int width = M5.Lcd.width();
    const int height = M5.Lcd.height();

    M5.Lcd.fillScreen(0x0000);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x07FF, 0x0000);
    M5.Lcd.drawString("MORSE STICK LEARNER", 6, 4);
    M5.Lcd.drawLine(5, 19, width - 5, 19, 0x7BEF);

    M5.Lcd.setTextColor(0xFFFF, 0x0000);
    M5.Lcd.drawString("DICTIONNAIRE", 6, 25);

    for (uint8_t row = 0; row < ROWS_PER_PAGE; ++row) {
        const size_t index = firstEntry + row;
        if (index >= MORSE_ENTRY_COUNT) {
            break;
        }

        const int y = 48 + row * 30;
        const MorseEntry& entry = morseTable[index];
        M5.Lcd.setTextColor(0x07FF, 0x0000);
        M5.Lcd.drawString(String(entry.letter), 18, y);
        M5.Lcd.setTextColor(0xFFFF, 0x0000);
        M5.Lcd.drawString(entry.morse, 74, y);
    }

    const size_t page = firstEntry / ROWS_PER_PAGE + 1;
    const size_t pageCount = (MORSE_ENTRY_COUNT + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE;
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString(String(page) + "/" + String(pageCount), width - 37, 25);
    M5.Lcd.drawString("A: SUIVANT  B: PRECEDENT", 6, height - 13);
}

} // namespace

void dictionaryBegin() {
    firstEntry = 0;
    btnBPressTime = 0;
    btnBLongPressHandled = false;
    drawDictionary();
}

bool dictionaryUpdate() {
    if (M5.BtnA.wasPressed()) {
        firstEntry = firstEntry + ROWS_PER_PAGE >= MORSE_ENTRY_COUNT
                         ? 0
                         : firstEntry + ROWS_PER_PAGE;
        drawDictionary();
    }

    if (M5.BtnB.wasPressed()) {
        btnBPressTime = millis();
        btnBLongPressHandled = false;
    }

    if (M5.BtnB.isPressed() && !btnBLongPressHandled && millis() - btnBPressTime >= LONG_PRESS_MS) {
        btnBLongPressHandled = true;
        return true;
    }

    if (M5.BtnB.wasReleased() && !btnBLongPressHandled) {
        const size_t lastPage = ((MORSE_ENTRY_COUNT - 1) / ROWS_PER_PAGE) * ROWS_PER_PAGE;
        firstEntry = firstEntry == 0 ? lastPage : firstEntry - ROWS_PER_PAGE;
        drawDictionary();
    }

    return false;
}
