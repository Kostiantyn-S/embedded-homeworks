#include "Config.h"
#include "simpleBlinker.h"

void programSetup () {
    pinMode(PIN_4, OUTPUT); //RED
    pinMode(PIN_5, OUTPUT); //BLUE
    pinMode(PIN_6, OUTPUT); //YELLOW
}

int sineBrightness (float phase) {
  float angle = (millis() / PERIOD_MS) * 2 * PI + phase;
  float value = (sin(angle) + 1) / 2 * 255;
  return (int)value;
}

void programLoop () {
    analogWrite(PIN_4,   sineBrightness(PHASE_RED));
    analogWrite(PIN_5,  sineBrightness(PHASE_BLUE));
    analogWrite(PIN_6, sineBrightness(PHASE_YELLOW));

    delay(15);
}