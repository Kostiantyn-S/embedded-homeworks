#include <Arduino.h>
#include <Config.h>

static unsigned long lastPulse;
volatile bool relayReaction;
volatile unsigned long reactionTime;
volatile bool waitingForReaction;

unsigned long commandTime;
unsigned long measurements[10];
int measurementCount = 0;
static bool isOpen = false;

void openTransistor() {
    digitalWrite(TRANSISTOR_BASE_PIN_4, true);
}

void closeTransistor() {
    digitalWrite(TRANSISTOR_BASE_PIN_4, false);
}

void IRAM_ATTR reaction() {
    if (waitingForReaction) {
        reactionTime = millis();
        relayReaction = true;
        waitingForReaction = false;
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(TRANSISTOR_BASE_PIN_4, OUTPUT);
    lastPulse = millis();

    pinMode(RELAY_PIN_5, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(RELAY_PIN_5), reaction, RISING);
    relayReaction = false;
    waitingForReaction = false;
}

void loop() {
    unsigned long now = millis();

    if (now - lastPulse >= PULSE_INTERVAL) {
        commandTime = now;
        openTransistor();
        isOpen = true;
        waitingForReaction = true;
        lastPulse = now;
    } else if (now - lastPulse >= PULSE_INTERVAL / 2 && isOpen) {
        closeTransistor();
        isOpen = false;
    }

    if (relayReaction) {
        relayReaction = false;
        unsigned long delayValue = reactionTime - commandTime;
        Serial.printf("Relay reaction delay - %lu\n", delayValue);
        measurements[measurementCount++] = delayValue;

        if (measurementCount >= 10) {
            double sum = 0.0;
            for (int i = 0; i < measurementCount; ++i) {
                sum += measurements[i];
            }
            double average = sum / measurementCount;
            Serial.printf("Average - %.2f\n", average);
            measurementCount = 0;
        }
    }

    delay(500);
}