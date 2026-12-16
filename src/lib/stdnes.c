#include "stdnes.h"
#include "nes.h"
#include <stdint.h>

volatile uint8_t controller;
volatile uint8_t controller_prev;

// DPCM can corrupt this. REMEMBER
void read_controller_1(void) {
    controller = 0;

    CONTROLLER_STROBE = 1;
    CONTROLLER_STROBE = 0;

    uint8_t mask = 1;

    for (uint8_t i = 0; i < 8; i++) {
        if (JOY1 & 1) {
            controller |= mask;
        }

        mask <<= 1;
    }
}