#pragma once
#include <Arduino.h>

constexpr float PERIOD_MS = 3000;
constexpr float PHASE_RED = 0;
constexpr float PHASE_BLUE = 2 * PI / 3;
constexpr float PHASE_YELLOW = 4 * PI / 3;
constexpr unsigned long BLINK_INTERVAL_MS = 1000;

void programSetup();
int sineBrightness (float phase);
void programLoop();