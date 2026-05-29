#include "mbed.h"
#include "HTS221Sensor.h"
#include "DFRobot_RGBLCD1602\DFRobot_RGBLCD1602.h"

InterruptIn button(D4,PullUp);
DigitalOut led(LED1);

DevI2C i2c(PB_11, PB_10);
HTS221Sensor hts(&i2c);
DFRobot_RGBLCD1602 lcd( D13,D14, D15);
 enum DisplayMode {
    DISPLAY_TEMPERATURE,
    DISPLAY_HUMIDITY
};

volatile DisplayMode display_mode = DISPLAY_TEMPERATURE;

void toggle_display_mode() {
    display_mode = (display_mode == DISPLAY_TEMPERATURE) ? DISPLAY_HUMIDITY : DISPLAY_TEMPERATURE;
}

int main() {
    button.rise(&toggle_display_mode);

    hts.init(NULL);
    hts.enable();

    lcd.init();
    lcd.setRGB(0, 0, 0);

    while (1) {
        float temperature, humidity;

        hts.get_temperature(&temperature);
        hts.get_humidity(&humidity);

        lcd.clear();

        if (display_mode == DISPLAY_TEMPERATURE) {
            lcd.printf("Temp: %.2f C", temperature);

            if (temperature < 20.0) {
                lcd.setRGB(4, 180, 255); // Blue
            } else if (temperature <= 24.0) {
                lcd.setRGB(255, 172, 4); // Orange
            } else {
                lcd.setRGB(255, 4, 4); // Red
            }
        } else {
            lcd.printf("Humidity: %.1f %%\n", humidity);

            int blue = (int)(humidity * 255.0 / 100.0);
            lcd.setRGB(255 - blue, 255 - blue, 255);
        }

        ThisThread::sleep_for(1s);
    }
}