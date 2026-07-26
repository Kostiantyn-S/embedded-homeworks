#include "Config.h"
#include "simpleBlinker.h"

bool toggleValue;
unsigned long lastToggleTime;

void programSetup () {
    pinMode(PIN_4, OUTPUT); //RED
    pinMode(PIN_5, OUTPUT); //BLUE and YELLOW
}

int sineBrightness (float phase) {
    float angle = (millis() / PERIOD_MS) * 2 * PI + phase;
    float value = (sin(angle) + 1) / 2 * 255;
    return (int)value;
}

int checkInterval (unsigned long interval) {
    const unsigned long currnetTime = millis();

    if (!lastToggleTime) {
        lastToggleTime = currnetTime;
    }

    if (currnetTime - lastToggleTime >= interval) {
        toggleValue = !toggleValue;
        lastToggleTime = currnetTime;
    }

    if (toggleValue) {
        return HIGH;
    } else {
        return LOW;
    }
}

void programLoop () {
    analogWrite(PIN_4,   sineBrightness(PHASE_RED));
    digitalWrite(PIN_5, checkInterval(BLINK_INTERVAL_MS)); //1000мс

    delay(15);
}