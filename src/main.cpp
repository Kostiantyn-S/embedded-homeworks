#include <Arduino.h>
#include "config.h"
#include "driver/adc.h"

int mode = 0;
bool lastButtonState = HIGH;
int SHADOW_VALUE = 1800;

void setup() {
    Serial.begin(115200);

    analogReadResolution(12);
    analogSetPinAttenuation(PIN_4, ADC_11db); // ADC

    pinMode(PIN_5, OUTPUT); //RED LED
    pinMode(PIN_6, INPUT_PULLUP); //BUTTON
}

void loop() {
    bool currentButtonState = digitalRead(PIN_6);

    if (currentButtonState == LOW && lastButtonState == HIGH) {
        if (mode == 0) {
            mode = 1;
        }

        if (mode == 2) {
            mode = 0;
        }
    
        Serial.print("Режим змінено на: ");
        Serial.println(mode);
    }

    lastButtonState = currentButtonState;

    if (mode == 1) {
        uint16_t raw = analogRead(PIN_4);
        // float volts = raw * 3.3 / 4096.0;
        // uint32_t mvolts = analogReadMilliVolts(PIN_4);
        // Serial.printf("raw: %d, voltage: %.3f, miliVolts: %u mV\n", raw, volts, mvolts);

        if (raw < SHADOW_VALUE) {
            mode = 2;
        }
    }

    if (mode == 2) {
        digitalWrite(PIN_5, HIGH);
        delay(100);
        digitalWrite(PIN_5, LOW);
        delay(100);
    }

    if (mode == 0) {
        digitalWrite(PIN_5, LOW);
    }
}