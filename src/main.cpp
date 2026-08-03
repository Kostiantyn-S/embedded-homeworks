#include <Arduino.h>
#include <led/Led.h>
#include <Config.h>

Led* red_led;
unsigned long red_led_timer;

Led* blue_led;
unsigned long blue_led_timer;

Led* yellow_led;
unsigned long yellow_led_timer;

void setup() {
    unsigned long currentValue = millis();

    red_led = new Led(RED_LED_PIN_4);
    red_led_timer = currentValue;

    blue_led = new Led(BLUE_PIN_5);
    blue_led_timer = currentValue;

    yellow_led = new Led(YELLOW_PIN_6);
    yellow_led_timer = currentValue;
}

void loop() {
    unsigned long currentValue = millis();

    if (currentValue - red_led_timer >= RED_LED_BLINK_INTERVAL) {
        red_led -> toggle();
        red_led_timer = currentValue;
    }

    if (currentValue - blue_led_timer >= BLUE_LED_BLINK_INTERVAL) {
        blue_led -> toggle();
        blue_led_timer = currentValue;
    }

    if (currentValue - yellow_led_timer >= YELLOW_LED_BLINK_INTERVAL) {
        yellow_led -> toggle();
        yellow_led_timer = currentValue;
    }
}