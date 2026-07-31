#include <Arduino.h>
#include <led/Led.h>
#include <Config.h>

Led* led;
unsigned long interval;
int counter;
unsigned long counterInterval;
volatile bool buttonPressed;

void IRAM_ATTR onChange() {
    buttonPressed = digitalRead(BUTTON_PIN_5) == LOW ? true : false;
}

void setup() {
    Serial.begin(115200);
    led = new Led(LED_PIN_4);
    counter = 0;
    
    pinMode(BUTTON_PIN_5, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN_5), onChange, CHANGE);
    buttonPressed = false;

    unsigned long  currentValue = micros();
    interval = currentValue;
    counterInterval = currentValue;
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

    if (buttonPressed) {
        return led -> set(LedState::ON);
    } else {
        ledLogic(currentValue);
    }

    counterLogic(currentValue);
}