#ifndef RNG_H
#define RNG_H

#include <stdint.h>

typedef union {
    uint16_t full;
    struct {
        uint8_t low;
        uint8_t high; 
    };
} rng_state_t;

extern volatile rng_state_t random __attribute__((section(".zp.bss")));

void init_rand(void);
void rng(void);

#endif