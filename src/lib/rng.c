#include "rng.h"

#include <nestype.h>

volatile rng_state_t random zeropage;


void init_rand(void) {
    // hardcoded for now
    random.full = 0xFFFF;
}

// Xorshift 16
void rng(void) {
    __asm__ volatile (
        "lda %[hi] \n\t"
        "lsr       \n\t"
        "lda %[lo] \n\t"
        "ror       \n\t"
        "eor %[hi] \n\t"
        "sta %[hi] \n\t"
        "ror       \n\t"
        "eor %[lo] \n\t"
        "sta %[lo] \n\t"
        "eor %[hi] \n\t"
        "sta %[hi] \n\t"
        : [lo] "+m" (random.low),
          [hi] "+m" (random.high)
        :
        : "a"
    );
}