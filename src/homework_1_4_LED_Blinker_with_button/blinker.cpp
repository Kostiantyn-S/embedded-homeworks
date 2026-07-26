#include <Arduino.h>
#include "Config.h"
#include "blinker.h"

int blinkDelay = 500; // current blink delay

void programSetup () {
    pinMode(PIN_4, OUTPUT); // RED
    pinMode(PIN_5, OUTPUT); // BLUE
    pinMode(PIN_18, INPUT_PULLUP); // EXTERNAL BUTTON
    pinMode(PIN_0, INPUT_PULLUP); // BOOT BUTTON
}

bool checkButtonPressed(int pin) {
    if (digitalRead(pin) == LOW) {   // button pressed (pull-up logic)
        delay(DEBOUNCE_DELAY);         // waiting debounce
        if (digitalRead(pin) == LOW) { // approve pressed button
            while (digitalRead(pin) == LOW) {
                // waiting for button release
            }
            return true;
        }
    }
    return false;
}

void programLoop () {
    // button check
    if (checkButtonPressed(PIN_18)) {
        blinkDelay = FAST_BLINK;
    }

    if (checkButtonPressed(PIN_0)) {
        blinkDelay = SLOW_BLINK;
    }

    // blink logic
    digitalWrite(PIN_4, HIGH);
    digitalWrite(PIN_5, LOW);
    delay(blinkDelay);

    digitalWrite(PIN_4, LOW);
    digitalWrite(PIN_5, HIGH);
    delay(blinkDelay);
}