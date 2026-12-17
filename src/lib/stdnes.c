#include "stdnes.h"
#include "nes.h"

#include <nestype.h>

volatile u8 controller;
volatile u8 controller_prev;

// DPCM can corrupt this. REMEMBER
void read_controller_1(void) {
    controller = 0;

    CONTROLLER_STROBE = 1;
    CONTROLLER_STROBE = 0;

    u8 mask = 1;

    for (u8 i = 0; i < 8; i++) {
        if (JOY1 & 1) {
            controller |= mask;
        }

        mask <<= 1;
    }
}