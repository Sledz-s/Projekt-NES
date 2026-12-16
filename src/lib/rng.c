#include <stdint.h>
#include "rng.h"

rng_state_t random __attribute__((section(".zp.bss")));


void init_rand() {
    // hardcoded for now
    random.full = 0x050F;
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
        : [lo] "+Zp" (random.low),
          [hi] "+Zp" (random.high)
        :
        : "a"
    );
}
