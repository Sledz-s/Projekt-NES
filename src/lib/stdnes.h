#ifndef STDNES_H
#define STDNES_H

#include <stdint.h>

extern volatile uint8_t controller;
extern volatile uint8_t controller_prev;

void read_controller_1(void);

#endif