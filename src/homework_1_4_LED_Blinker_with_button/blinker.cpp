#include <Arduino.h>
#include "Config.h"
#include "blinker.h"

int state = 0;
int pressedButton;
unsigned long interval;

void programSetup () {
    Serial.begin(115200);
    pinMode(PIN_4, OUTPUT); // RED
    pinMode(PIN_5, OUTPUT); // BLUE
    pinMode(PIN_18, INPUT_PULLUP); // EXTERNAL BUTTON
    pinMode(PIN_0, INPUT_PULLUP); // BOOT BUTTON
}

bool checkButtonPressed(int pin) {
    unsigned long currentValue = millis();

    if (digitalRead(pin) == LOW) {
        delay(DEBOUNCE_DELAY);
        if (digitalRead(pin) == LOW) {
            while (digitalRead(pin) == LOW) {}

            if ((millis() - currentValue) >= PRESSED_BUTTON_DELAY) { // 2000 ms
                pressedButton = pin;
            }
            return true;
        }
    }
    return false;
}

bool bothButtonsPressed() {
    bool extButtonPreesed = false;

    if (digitalRead(PIN_18) == LOW) {
        delay(DEBOUNCE_DELAY);
        if (digitalRead(PIN_18) == LOW) {
            extButtonPreesed = true;
        }
    }

    bool bootButtonPreesed = false;

    if (digitalRead(PIN_0) == LOW) {
        delay(DEBOUNCE_DELAY);
        if (digitalRead(PIN_0) == LOW) {
            bootButtonPreesed = true;
        }
    }

    return extButtonPreesed == true && bootButtonPreesed == true;
}

void blinkLogic(int state) {
    switch (state) {
        case 0:
            digitalWrite(PIN_4, HIGH);
            digitalWrite(PIN_5, LOW);
            delay(SLOW_BLINK);

            digitalWrite(PIN_4, LOW);
            digitalWrite(PIN_5, HIGH);
            delay(SLOW_BLINK);
            break;
        case 1:
            digitalWrite(PIN_4, HIGH);
            digitalWrite(PIN_5, LOW);
            delay(FAST_BLINK);

            digitalWrite(PIN_4, LOW);
            digitalWrite(PIN_5, HIGH);
            delay(FAST_BLINK);
            break;
        case 2:
            digitalWrite(PIN_4, HIGH);
            digitalWrite(PIN_5, HIGH);
            delay(FAST_BLINK);

            digitalWrite(PIN_4, LOW);
            digitalWrite(PIN_5, LOW);
            delay(FAST_BLINK);
            break;
    }
}

void programLoop () {
    // pressedButton = 1000;

    // if (bothButtonsPressed()) {
    //     state = 2;
    // } else if (checkButtonPressed(PIN_18)) {
    //     state = 1;
    //     if (pressedButton == PIN_18) {
    //         state = 2;
    //     }
    // } else if (checkButtonPressed(PIN_0)) {
    //     state = 0;
    //     if (pressedButton == PIN_0) {
    //         state = 2;
    //     }
    // }

    unsigned long  currentValue = millis();

    if (!interval) {
        interval = currentValue;
    }

    if ((currentValue -  interval) >= CHANGING_INTERVAL) {
        state = state + 1;

        if (state > 2) {
            state = 0;
        }

        interval = interval = currentValue;
    }

    Serial.printf("state: %d\n", state);
    blinkLogic(state);
}