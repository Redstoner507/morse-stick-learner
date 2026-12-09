#include "menu.h"
#include <M5Unified.h>

static const char* menuItems[] = {
    "TEST",
    "DICTIONNAIRE",
};

static const AppMode menuModes[] = {
    AppMode::TEST,
    AppMode::DICTIONNAIRE,
};

static const uint8_t MENU_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);
static const unsigned long LONG_PRESS_MS = 700;

static uint8_t selectedItem = 0;
static AppMode currentMode = AppMode::MENU;

static unsigned long btnBPressTime = 0;
static bool btnBLongPressHandled = false;

// --------------------------------------------------
// Affichage du menu principal
// --------------------------------------------------

static void drawMenu() {

    int w = M5.Lcd.width();
    int h = M5.Lcd.height();

    M5.Lcd.fillScreen(0x0000);
    M5.Lcd.setTextSize(1);

    // Bandeau supérieur
    M5.Lcd.setTextColor(0x07FF, 0x0000);
    M5.Lcd.drawString("MORSE STICK LEARNER", 6, 4);

    M5.Lcd.drawLine(5, 19, w - 5, 19, 0x7BEF);

    // Titre
    M5.Lcd.setTextColor(0xFFFF, 0x0000);
    M5.Lcd.drawString("MENU PRINCIPAL", 6, 24);

    // Calcul de la hauteur des lignes
    int rowHeight = (h - 52) / MENU_COUNT;
    int startY = 40;

    // Affichage des options
    for (uint8_t i = 0; i < MENU_COUNT; i++) {

        int y = startY + i * rowHeight;

        if (i == selectedItem) {

            M5.Lcd.fillRoundRect(4, y, w - 8, rowHeight - 1, 3, 0x07FF);

            M5.Lcd.setTextColor(0x0000, 0x07FF);

            M5.Lcd.drawString(String("> ") + menuItems[i], 10, y + 3);
        } else {

            M5.Lcd.setTextColor(0xFFFF, 0x0000);

            M5.Lcd.drawString(menuItems[i], 10, y + 3);
        }
    }

    // Bandeau inférieur
    M5.Lcd.drawLine(5, h - 17, w - 5, h - 17, 0x7BEF);

    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString("A: SUIVANT  B: OUVRIR", 6, h - 13);
}

// --------------------------------------------------
// Affichage temporaire des modes
// --------------------------------------------------

static void drawModeScreen() {

    const char* title = "";

    switch (currentMode) {

    case AppMode::TEST:
        title = "TEST";
        break;

    case AppMode::DICTIONNAIRE:
        title = "DICTIONNAIRE";
        break;

    default:
        return;
    }

    int w = M5.Lcd.width();
    int h = M5.Lcd.height();

    M5.Lcd.fillScreen(0x0000);
    M5.Lcd.setTextSize(1);

    M5.Lcd.setTextColor(0x07FF, 0x0000);
    M5.Lcd.drawString("MORSE STICK LEARNER", 6, 4);

    M5.Lcd.drawLine(5, 19, w - 5, 19, 0x7BEF);

    M5.Lcd.setTextColor(0xFFFF, 0x0000);
    M5.Lcd.drawString(title, 6, 35);

    M5.Lcd.setTextColor(0x7BEF, 0x0000);
    M5.Lcd.drawString("Fonction a venir...", 6, 60);

    M5.Lcd.drawLine(5, h - 17, w - 5, h - 17, 0x7BEF);

    M5.Lcd.drawString("Maintenir B : MENU", 6, h - 13);
}

// --------------------------------------------------
// Initialisation
// --------------------------------------------------

void menuBegin() {

    selectedItem = 0;
    currentMode = AppMode::MENU;

    btnBPressTime = 0;
    btnBLongPressHandled = false;

    drawMenu();
}

// --------------------------------------------------
// Mise a jour du menu
// --------------------------------------------------

void menuUpdate() {

    // Détection du début d'appui sur B
    if (M5.BtnB.wasPressed()) {
        btnBPressTime = millis();
        btnBLongPressHandled = false;
    }

    // Détection de l'appui long sur B
    if (M5.BtnB.isPressed() && !btnBLongPressHandled && millis() - btnBPressTime >= LONG_PRESS_MS) {

        btnBLongPressHandled = true;

        if (currentMode != AppMode::MENU) {

            currentMode = AppMode::MENU;
            drawMenu();
        }
    }

    // Relâchement de B : sélection si appui court
    if (M5.BtnB.wasReleased()) {

        if (!btnBLongPressHandled && currentMode == AppMode::MENU && selectedItem < MENU_COUNT) {

            currentMode = menuModes[selectedItem];
            drawModeScreen();
        }
    }

    // Navigation avec A
    if (currentMode == AppMode::MENU && M5.BtnA.wasPressed()) {

        selectedItem++;

        if (selectedItem >= MENU_COUNT) {
            selectedItem = 0;
        }

        drawMenu();
    }
}

// --------------------------------------------------
// Récupération du mode actuel
// --------------------------------------------------

AppMode menuGetMode() {
    return currentMode;
}