#include <Arduino.h>
#include "config.h"

volatile int16_t counter = 0;
volatile bool buttonFlag = false;

void IRAM_ATTR reaction() {
    counter++;
    buttonFlag = true;
}

void setup() {
    pinMode(PIN_18, INPUT_PULLUP); //BUTTON
    Serial.begin(115200);
    attachInterrupt(digitalPinToInterrupt(PIN_18), reaction, FALLING);
}

void loop() {
    if (buttonFlag) {
        buttonFlag = false;
        Serial.println("\nLEFT Button Pressed! Count: " + String(counter));
    }
}