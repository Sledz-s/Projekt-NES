#include <stdint.h>
#include "graphic.h"
#include "../mapper.h"

#define MAPPER MMC3

void graphics_chr_set_mode(uint8_t mode) {
    if (mode > 1) return;
    MMC3_bank_select.chr_mode = mode;
    MMC3_BANK_SELECT = MMC3_bank_select.value;
}

void graphics_chr_set_bank_1k(uint8_t slot, uint8_t bank) {
    if (slot < 4) {
        MMC3_bank_select.bank_select = 2 + slot;
        MMC3_BANK_SELECT = MMC3_bank_select.value;
        MMC3_BANK_DATA = bank;
    }
}

void graphics_chr_set_bank_2k(uint8_t slot, uint8_t bank) {
    if (slot < 2) {
        MMC3_bank_select.bank_select = slot;
        MMC3_BANK_SELECT = MMC3_bank_select.value;
        MMC3_BANK_DATA = bank & 0xFE;
    }
}