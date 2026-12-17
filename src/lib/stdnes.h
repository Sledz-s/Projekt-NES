#ifndef STDNES_H
#define STDNES_H

#include "nes.h"
#include <stdint.h>

extern volatile uint8_t controller;
extern volatile uint8_t controller_prev;

static inline void ppu_set_address(uint16_t address) {
    PPU_ADDR = (uint8_t)(address >> 8);
    PPU_ADDR = (uint8_t)address;
}

void read_controller_1(void);

#endif