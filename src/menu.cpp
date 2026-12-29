#include "menu.h"

#include <M5Unified.h>

namespace {

constexpr const char* MENU_ITEMS[] = {"TESTER", "APPRENDRE", "DICTIONNAIRE"};
constexpr AppMode MENU_MODES[] = {AppMode::TEST, AppMode::LEARN, AppMode::DICTIONARY};
constexpr uint8_t MENU_COUNT = sizeof(MENU_ITEMS) / sizeof(MENU_ITEMS[0]);
constexpr int ITEM_HEIGHT = 22;

uint8_t selectedItem = 0;
bool ignoreNextBRelease = false;

void drawMenu() {
    const int width = M5.Lcd.width();
    const int height = M5.Lcd.height();

    M5.Lcd.fillScreen(0x0000);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x07FF, 0x0000);
    M5.Lcd.drawString("MORSE STICK LEARNER", 6, 4);
    M5.Lcd.drawLine(5, 19, width - 5, 19, 0x7BEF);

    M5.Lcd.setTextColor(0xFFFF, 0x0000);
    M5.Lcd.drawString("MENU PRINCIPAL", 6, 24);

    constexpr int listTop = 42;
    const int footerY = height - 17;
    const int listBottom = footerY - 5;
    const int itemStep =
        MENU_COUNT > 1 ? (listBottom - listTop - ITEM_HEIGHT) / (MENU_COUNT - 1) : 0;

    for (uint8_t i = 0; i < MENU_COUNT; ++i) {
        const int y = listTop + i * itemStep;
        if (i == selectedItem) {
            M5.Lcd.fillRoundRect(4, y, width - 8, ITEM_HEIGHT, 3, 0x07FF);
            M5.Lcd.setTextColor(0x0000, 0x07FF);
            M5.Lcd.drawString(String("> ") + MENU_ITEMS[i], 10, y + 6);
        } else {
            M5.Lcd.setTextColor(0xFFFF, 0x0000);
            M5.Lcd.drawString(MENU_ITEMS[i], 10, y + 6);
        }
    }

    M5.Lcd.drawLine(5, height - 17, width - 5, height - 17, 0x7BEF);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString("A : SUIVANT  B : OUVRIR", 6, height - 13);
}

} // namespace

void menuBegin() {
    selectedItem = 0;
    // Evite que le relachement de l'appui long de retour ouvre une option.
    ignoreNextBRelease = M5.BtnB.isPressed();
    drawMenu();
}

bool menuUpdate(AppMode& selectedMode) {
    if (M5.BtnA.wasPressed()) {
        selectedItem = (selectedItem + 1) % MENU_COUNT;
        drawMenu();
    }

    if (!M5.BtnB.wasReleased()) {
        return false;
    }

    if (ignoreNextBRelease) {
        ignoreNextBRelease = false;
        return false;
    }

    selectedMode = MENU_MODES[selectedItem];
    return true;
}
