#pragma once

constexpr int DEBOUNCE_DELAY = 50;
constexpr int FAST_BLINK = 100;
constexpr int SLOW_BLINK = 800;
constexpr int PRESSED_BUTTON_DELAY = 2000;
constexpr int CHANGING_INTERVAL = 5000;

void programSetup();
bool checkButtonPressed (int pin);
void programLoop();