#include "rng.h"

#include <nestype.h>

volatile rng_state_t random zeropage;


inline void init_rand(void) {
    // hardcoded for now
    random.full = 0x7CEA;
}

void rng(void) {
    __asm__ volatile (
         "lda random+1\n\t"
        "lsr\n\t"
        "sta random+1\n\t"

        "lda random\n\t"
        "ror\n\t"
        "sta random\n\t"

        "lda random\n\t"
        "eor random+1\n\t"
        "sta random\n\t"

        "lda random+1\n\t"
        "eor random\n\t"
        "sta random+1\n\t"

        :
        :
        : "a", "memory"
    );
}