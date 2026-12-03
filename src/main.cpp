#include <M5Unified.h>

int lineHeight;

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

unsigned long startA = 0;
unsigned long startB = 0;

void loop() {
    M5.update();

    if (M5.BtnA.wasPressed()) {
        startA = millis();
        M5.Lcd.print(".");
    }

    if (M5.BtnA.wasReleased()) {
        unsigned long duration = millis() - startA;
        Serial.printf("Point : %lu ms\n", duration);
    }

    if (M5.BtnB.wasPressed()) {
        startB = millis();
        M5.Lcd.print("-");
    }

    if (M5.BtnB.wasReleased()) {
        unsigned long duration = millis() - startB;
        Serial.printf("Trait : %lu ms\n", duration);
    }
}
