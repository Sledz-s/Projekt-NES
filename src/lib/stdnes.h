#ifndef STDNES_H
#define STDNES_H

#include "nes.h"
#include <nestype.h>

extern volatile u8 controller;
extern volatile u8 controller_prev;

static inline void ppu_set_address(u16 address) {
    PPU_ADDR = (u8)(address >> 8);
    PPU_ADDR = (u8)address;
}

void read_controller_1(void);

#endif