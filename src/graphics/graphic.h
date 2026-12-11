#ifndef GRAPHIC_H
#define GRAPHIC_H

#include <stdint.h>

void graphics_chr_set_mode(uint8_t mode);
void graphics_chr_set_bank_1k(uint8_t slot, uint8_t bank);
void graphics_chr_set_bank_2k(uint8_t slot, uint8_t bank);


#endif