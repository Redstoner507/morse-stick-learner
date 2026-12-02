#include <M5Unified.h>

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Lcd.setRotation(1);
    M5.Lcd.setTextSize(2);
    M5.Lcd.fillScreen(TFT_BLACK);
    M5.Lcd.setCursor(4, 4);

    if (!M5.Imu.isEnabled()) {
        M5.Lcd.print("Erreur IMU");
        Serial.println("Erreur : IMU non initialisee");
        while (true) { delay(1000); }
    }

    M5.Lcd.print("MorseSL V0.1");
}

void loop() {

}
