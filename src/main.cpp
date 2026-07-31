#include <Arduino.h>
#include <led/Led.h>
#include <Config.h>

Led* led;
unsigned long interval;
int counter;
unsigned long counterInterval;

void setup() {
    Serial.begin(115200);
    led = new Led(LED_PIN_4);
    counter = 0;
}

void ledLogic(unsigned long currentValue) {
    if ((currentValue -  interval) >= BLINK_DURATION) {
        led -> toggle();

        interval = currentValue;
    }
}

void counterLogic(unsigned long currentValue) {
    counter++;

    if (counter >= PRINT_INTERVAL) {
        Serial.printf("1000 iteration = %lu μs\n", (currentValue - counterInterval));
        Serial.printf("1 iteration = %lu μs\n", (currentValue - counterInterval) / PRINT_INTERVAL);

        counterInterval = currentValue;
        counter = 0;
    }
}

void loop() {
    unsigned long  currentValue = micros();

    if (!interval) {
        interval = currentValue;
    }

    ledLogic(currentValue);

    if (!counterInterval) {
        counterInterval = currentValue;
    }

    counterLogic(currentValue);
}