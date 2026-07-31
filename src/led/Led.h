#pragma once
#include <Arduino.h>

enum class LedState { 
    ON = HIGH,
    OFF = LOW
};

class Led {
    public:
        Led(uint8_t pin);
        void init();
        void set(LedState state);
        void toggle();

    private:
        uint8_t _pin;
        bool _state;
};