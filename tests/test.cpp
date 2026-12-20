#include "Deck.h"
#include <cassert>
#include <cstring>
#include <cstdio>
#include <profile.h>

int main() {
    Deck d;
    assert(d.poll(2, 0) == -1);
    assert(d.poll(2, 1000) == -1); // held through startup
    for (int i = 0; i < 4; ++i) {
        uint32_t t = 1100 + i * 500;
        uint8_t mask = 1 << i;
        assert(d.poll(0, t) == -1);
        assert(d.poll(0, t+20) == -1);
        assert(d.poll(mask, t+21) == -1);
        assert(d.poll(0, t+23) == -1);
        assert(d.poll(mask, t+27) == -1);
        assert(d.poll(mask, t+46) == -1);
        assert(d.poll(mask, t+47) == i);
        assert(d.poll(mask, t+300) == -1);
        assert(strlen(labels[i]) >= 1 && strlen(labels[i]) <= 12);
        assert(strspn(labels[i], "abcdefghijklmnopqrstuvwxyz0123456789") == strlen(labels[i]));
        printf("GP%d -> %s\n", i + 2, labels[i]);
    }
    d.poll(0, 4000);
    d.poll(0, 4020);
    assert(d.poll(3, 4100) == -1);
    assert(d.poll(3, 4130) == -1);
    assert(d.poll(1, 4140) == -1);
    assert(d.poll(1, 4160) == -1);
    d.poll(0, 4200);
    d.poll(0, 4220);
    d.poll(8, UINT32_MAX-9);
    assert(d.poll(8, 9) == -1);
    assert(d.poll(8, 10) == 3);
}
