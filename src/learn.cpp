#include "learn.h"

#include <M5Unified.h>

namespace {

constexpr unsigned long LONG_PRESS_MS = 700;
unsigned long buttonBPressTime = 0;
bool buttonBLongPressHandled = false;
constexpr char LEARN_KEYS[] = "1234567890QWERTYUIOPASDFGHJKLZXCVBNM";
constexpr int KEY_COUNT = sizeof(LEARN_KEYS) - 1;
bool unlockedKeys[KEY_COUNT] = {};
bool progressInitialized = false;
int selectedKey = 12; // E

void initializeProgress() {
    if (progressInitialized) {
        return;
    }

    unlockedKeys[12] = true; // E
    unlockedKeys[14] = true; // T
    progressInitialized = true;
}

int unlockedCount() {
    int count = 0;
    for (int i = 0; i < KEY_COUNT; ++i) {
        if (unlockedKeys[i]) {
            ++count;
        }
    }
    return count;
}

void drawLearnScreen() {
    const int width = M5.Lcd.width();
    const int height = M5.Lcd.height();
    M5.Lcd.fillScreen(0x0000);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x07FF, 0x0000);
    M5.Lcd.drawString("MORSE STICK LEARNER", 6, 4);
    M5.Lcd.drawLine(5, 19, width - 5, 19, 0x7BEF);
    M5.Lcd.setTextColor(0xFFFF, 0x0000);
    M5.Lcd.drawString("APPRENDRE", 6, 30);
    M5.Lcd.setTextColor(0x7BEF, 0x0000);

    constexpr int ROW_COUNTS[] = {10, 10, 9, 7};
    constexpr int ROWS = sizeof(ROW_COUNTS) / sizeof(ROW_COUNTS[0]);
    constexpr int TOP = 51; // Garde un espace sous le titre.
    constexpr int SIDE = 5;
    constexpr int GAP = 2;

    const int footerTop = height - 18;
    constexpr int COLUMNS = 10;
    const int keyWidth = (width - 2 * SIDE - (COLUMNS - 1) * GAP) / COLUMNS;
    const int keyHeight = (footerTop - TOP - (ROWS - 1) * GAP) / ROWS;

    int keyIndex = 0;
    for (int row = 0; row < ROWS; ++row) {
        const int rowKeyCount = ROW_COUNTS[row];
        const int rowWidth = rowKeyCount * keyWidth + (rowKeyCount - 1) * GAP;
        const int rowOffset = (width - rowWidth) / 2;
        const int y = TOP + row * (keyHeight + GAP);

        for (int col = 0; col < rowKeyCount; ++col, ++keyIndex) {
            const int x = rowOffset + col * (keyWidth + GAP);
            const bool unlocked = unlockedKeys[keyIndex];
            const bool selected = keyIndex == selectedKey;
            const uint16_t color = selected ? 0x07FF : (unlocked ? 0xFFFF : 0x39E7);

            if (selected) {
                M5.Lcd.fillRoundRect(x, y, keyWidth, keyHeight, 2, color);
            } else {
                M5.Lcd.drawRoundRect(x, y, keyWidth, keyHeight, 2, color);
            }
            M5.Lcd.setTextColor(selected ? 0x0000 : color, selected ? color : 0x0000);
            M5.Lcd.drawCentreString(String(LEARN_KEYS[keyIndex]), x + keyWidth / 2,
                                    y + (keyHeight - 8) / 2, 1);
        }
    }

    M5.Lcd.drawLine(5, height - 17, width - 5, height - 17, 0x7BEF);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString("A : SUIVANT  B long : MENU", 6, height - 13);
}

} // namespace

void learnBegin() {
    buttonBPressTime = 0;
    buttonBLongPressHandled = false;
    initializeProgress();
    drawLearnScreen();
}

bool learnUnlockCharacter(char character) {
    initializeProgress();
    if (character >= 'a' && character <= 'z') {
        character = static_cast<char>(character - 'a' + 'A');
    }

    for (int i = 0; i < KEY_COUNT; ++i) {
        if (LEARN_KEYS[i] == character) {
            if (unlockedKeys[i]) {
                return false;
            }
            unlockedKeys[i] = true;
            return true;
        }
    }
    return false;
}

bool learnUpdate() {
    if (M5.BtnA.wasPressed()) {
        for (int step = 1; step <= KEY_COUNT; ++step) {
            const int candidate = (selectedKey + step) % KEY_COUNT;
            if (unlockedKeys[candidate]) {
                selectedKey = candidate;
                break;
            }
        }
        drawLearnScreen();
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

    return false;
}
