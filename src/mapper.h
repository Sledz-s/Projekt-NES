#ifndef MAPPER_H
#define MAPPER_H

#include <stdint.h>

//  ============================================================
//                             MAPPER
//  ============================================================

extern volatile uint8_t mmc3_previous_bank;
extern volatile uint8_t mmc3_current_bank;

void mmc3_restore_bank(void);
void mmc3_switch_bank(void);

//  ============================================================ 
//                             MMC3
//  ============================================================

#define MMC3_BANK_SELECT        (*(volatile uint8_t *)0x8000)
#define MMC3_BANK_DATA          (*(volatile uint8_t *)0x8001)
#define MMC3_NAMETABLE_STYLE    (*(volatile uint8_t *)0xA000)
#define MMC3_PRG_RAM_PROCECT    (*(volatile uint8_t *)0xA001)
#define MMC3_IRQ_LATCH          (*(volatile uint8_t *)0xC000)
#define MMC3_IRQ_RELOAD         (*(volatile uint8_t *)0xC001)
#define MMC3_IRQ_DISABLE        (*(volatile uint8_t *)0xE000)
#define MMC3_IRQ_ENABLE         (*(volatile uint8_t *)0xE001)

union MMC3_bank_select_t {
    uint8_t value;
    struct {
        uint8_t bank_select : 3;
        uint8_t unused : 3;
        uint8_t prg_mode : 1;
        uint8_t chr_mode : 1;
    };
};

extern volatile union MMC3_bank_select_t MMC3_bank_select;

union MMC3_bank_data_t {
    uint8_t value;
    struct {
        uint8_t bank_data : 8;
    } chr_1k;
    struct {
        uint8_t bank_data : 8;
    } chr_2k;
    struct {
        uint8_t bank_data : 8;
    } prg_8k;
};

extern volatile union MMC3_bank_data_t MMC3_bank_data;

void setup_mmc3_scanline_irq(uint8_t scanline);
void mmc3_init(void);

#endif