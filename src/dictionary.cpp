#include "dictionary.h"

#include <M5Unified.h>

#include "morse.h"

namespace {

constexpr uint8_t ROWS_PER_PAGE = 4;
constexpr unsigned long LONG_PRESS_MS = 700;

size_t firstEntryIndex = 0;
unsigned long buttonBPressTime = 0;
bool buttonBLongPressHandled = false;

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
        const size_t index = firstEntryIndex + row;
        if (index >= MORSE_ENTRY_COUNT) {
            break;
        }

        const int y = 44 + row * 18;
        const MorseEntry& entry = MORSE_ENTRIES[index];
        M5.Lcd.setTextColor(0x07FF, 0x0000);
        M5.Lcd.drawString(String(entry.character), 18, y);
        M5.Lcd.setTextColor(0xFFFF, 0x0000);
        M5.Lcd.drawString(entry.morseCode, 74, y);
    }

    const size_t page = firstEntryIndex / ROWS_PER_PAGE + 1;
    const size_t pageCount = (MORSE_ENTRY_COUNT + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE;
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString(String(page) + "/" + String(pageCount), width - 37, 25);
    M5.Lcd.drawLine(5, height - 17, width - 5, height - 17, 0x7BEF);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString("A : SUIVANT  B : PRECEDENT", 6, height - 13);
}

} // namespace

void dictionaryBegin() {
    firstEntryIndex = 0;
    buttonBPressTime = 0;
    buttonBLongPressHandled = false;
    drawDictionary();
}

bool dictionaryUpdate() {
    if (M5.BtnA.wasPressed()) {
        firstEntryIndex = firstEntryIndex + ROWS_PER_PAGE >= MORSE_ENTRY_COUNT
                              ? 0
                              : firstEntryIndex + ROWS_PER_PAGE;
        drawDictionary();
    }

    if (M5.BtnB.wasPressed()) {
        buttonBPressTime = millis();
        buttonBLongPressHandled = false;
    }

    if (M5.BtnB.isPressed() && !buttonBLongPressHandled &&
        millis() - buttonBPressTime >= LONG_PRESS_MS) {
        buttonBLongPressHandled = true;
        return true;
    }

    if (M5.BtnB.wasReleased() && !buttonBLongPressHandled) {
        const size_t lastPage = ((MORSE_ENTRY_COUNT - 1) / ROWS_PER_PAGE) * ROWS_PER_PAGE;
        firstEntryIndex = firstEntryIndex == 0 ? lastPage : firstEntryIndex - ROWS_PER_PAGE;
        drawDictionary();
    }

    return false;
}
