#pragma once
#include <stdint.h>

// Bits 0..3 represent pressed switches. Sample continuously in milliseconds.
// One event per complete, individual press. Ignore startup holds and chords.
class Deck {
    uint8_t candidate = 0;
    uint32_t changed = 0;
    bool started = false;
    bool armed = false;
public:
    static constexpr uint32_t debounceMs = 20;
    int poll(uint8_t mask, uint32_t now) {
        if (!started || mask != candidate) {
            started = true;
            candidate = mask;
            changed = now;
            if (mask & (mask - 1)) armed = false;
            return -1;
        }
        if (uint32_t(now - changed) < debounceMs) return -1;
        if (!mask) {
            armed = true;
            return -1;
        }
        if (!armed) return -1;
        armed = false;
        for (int i = 0; i < 4; ++i)
            if (mask == (1u << i)) return i;
        return -1;
    }
};
