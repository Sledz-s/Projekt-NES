#ifndef RNG_H
#define RNG_H

#include <nestype.h>

typedef union {
    u16 full;
    struct {
        u8 low;
        u8 high; 
    };
} rng_state_t;

extern volatile rng_state_t random __attribute__((section(".zp.bss")));

void init_rand(void);
void rng(void);

#endif