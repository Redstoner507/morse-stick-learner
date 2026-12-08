#include <M5Unified.h>

#include "morse.h"

// Global Variable
unsigned long lastInput = 0;

int lineHeight;

std::string morseCode = "";

// Setup

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Lcd.setRotation(1);
    M5.Lcd.setTextSize(2);
    M5.Lcd.fillScreen(TFT_BLACK);
    M5.Lcd.setCursor(4, 4);

    lineHeight = M5.Lcd.fontHeight();

    if (!M5.Imu.isEnabled()) {
        M5.Lcd.print("Erreur IMU");
        Serial.println("Erreur : IMU non initialisee");
        while (true) {
            delay(1000);
        }
    }

    M5.Lcd.print("MorseSL V0.1");
    M5.Lcd.setCursor(4, 4 + lineHeight);
}

// Main Loop

void loop() {
    M5.update();

    if (M5.BtnA.wasPressed()) {
        lastInput = millis();
        morseCode += ".";
    }

    if (M5.BtnA.wasReleased()) {
    }

    if (M5.BtnB.wasPressed()) {
        lastInput = millis();
        morseCode += "-";
    }

    if (M5.BtnB.wasReleased()) {
    }

    if (millis() - lastInput > 500) {
        M5.Lcd.print(morseToChar(morseCode));
        morseCode = "";
    }
}
