#include <Arduino.h>
#include <Config.h>

static bool pwmState;
static unsigned long lastSwitchTime;

void setup() {
    Serial.begin(115200);

    analogReadResolution(ADC_RESOLUTION);
    analogSetPinAttenuation(ADC_PIN_4, ADC_11db);

    pinMode(BASE_PIN_5, OUTPUT);
    pwmState = LOW;

    lastSwitchTime = micros();
}

float onDuration() {
    return PWM_PERIOD_US * analogRead(ADC_PIN_4) / (float)RANGE;
}

void loop() {
    unsigned long now = micros();
    float pwmDelay = onDuration();
    float difference = now - lastSwitchTime;

    if (difference > PWM_PERIOD_US) {
        lastSwitchTime = now;
        difference = 0;
    }

    pwmState = difference < pwmDelay ? HIGH : LOW;

    digitalWrite(BASE_PIN_5, pwmState);
}