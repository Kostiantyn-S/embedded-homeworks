#include <Arduino.h>
#include "config.h"
#include "driver/adc.h"

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);
    analogSetPinAttenuation(PIN_4, ADC_11db); // pin 4 - ADC pin
}

void loop() {
    uint16_t raw = analogRead(PIN_4);
    float volts = raw * 3.3 / 4096.0;
    uint32_t mvolts = analogReadMilliVolts(PIN_4);

    Serial.printf("raw: %d, voltage: %.3f, miliVolts: %u mV\n", raw, volts, mvolts);
    delay(100);
}