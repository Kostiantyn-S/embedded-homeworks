#include <Arduino.h>
#include <led/Led.h>
#include <Config.h>

Led* led;
unsigned long interval;

void setup() {
    Serial.begin(115200);
    led = new Led(LED_PIN_4);
}

void loop() {
    unsigned long  currentValue = millis();

    if (!interval) {
        interval = currentValue;
    }

    if ((currentValue -  interval) >= BLINK_DURATION) {
        led -> toggle();

        interval = currentValue;
    }
}