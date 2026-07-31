#include "Led.h"

Led::Led(uint8_t pin) : _pin(pin), _state(false) {
    init();
}

void Led::init() {
    pinMode(_pin, OUTPUT);
}

void Led::set(LedState state) {
    switch (state) {
        case LedState::ON:
            _state = true;
            digitalWrite(_pin, static_cast<int>(LedState::ON));
            break;
        case LedState::OFF:
            _state = false;
            digitalWrite(_pin, static_cast<int>(LedState::OFF));
            break;
    }
}

void Led::toggle() {
    _state = !_state;
    set(static_cast<LedState>(_state));
}