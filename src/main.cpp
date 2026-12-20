#include <Arduino.h>
#include <tusb-hid.h>
#include <Keyboard.h>
#include "Deck.h"
#include <profile.h>

constexpr uint8_t pins[] = {2, 3, 4, 5};
static_assert(sizeof(labels) / sizeof(labels[0]) == 4, "Expected four keys");
Deck deck;

void setup() {
    for (auto pin : pins) pinMode(pin, INPUT_PULLUP);
    Keyboard.begin();
    Keyboard.releaseAll();
}

void loop() {
    uint8_t mask = 0;
    for (unsigned i = 0; i < 4; ++i)
        if (digitalRead(pins[i]) == LOW) mask |= 1u << i;
    const int key = deck.poll(mask, millis());
    if (key >= 0) {
        Keyboard.print(labels[key]);
        Keyboard.releaseAll();
    }
    delay(1);
}
