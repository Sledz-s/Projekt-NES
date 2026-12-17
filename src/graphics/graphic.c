#include "graphic.h"
#include "../mapper.h"
#include <nestype.h>

#define MAPPER MMC3

void graphics_chr_set_mode(u8 mode) {
    if (mode > 1) return;
    MMC3_bank_select.chr_mode = mode;
    MMC3_BANK_SELECT = MMC3_bank_select.value;
}

void graphics_chr_set_bank_1k(u8 slot, u8 bank) {
    if (slot < 4) {
        MMC3_bank_select.bank_select = 2 + slot;
        MMC3_BANK_SELECT = MMC3_bank_select.value;
        MMC3_BANK_DATA = bank;
    }
}

void graphics_chr_set_bank_2k(u8 slot, u8 bank) {
    if (slot < 2) {
        MMC3_bank_select.bank_select = slot;
        MMC3_BANK_SELECT = MMC3_bank_select.value;
        MMC3_BANK_DATA = bank & 0xFE;
    }
}