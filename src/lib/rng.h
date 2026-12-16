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

#endif