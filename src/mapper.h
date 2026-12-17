#ifndef MAPPER_H
#define MAPPER_H

#include <nestype.h>

//  ============================================================
//                             MAPPER
//  ============================================================

extern volatile u8 mmc3_previous_bank;
extern volatile u8 mmc3_current_bank;

void mmc3_restore_bank(void);
void mmc3_switch_bank(void);

//  ============================================================ 
//                             MMC3
//  ============================================================

#define MMC3_BANK_SELECT        (*(volatile u8 *)0x8000)
#define MMC3_BANK_DATA          (*(volatile u8 *)0x8001)
#define MMC3_NAMETABLE_STYLE    (*(volatile u8 *)0xA000)
#define MMC3_PRG_RAM_PROCECT    (*(volatile u8 *)0xA001)
#define MMC3_IRQ_LATCH          (*(volatile u8 *)0xC000)
#define MMC3_IRQ_RELOAD         (*(volatile u8 *)0xC001)
#define MMC3_IRQ_DISABLE        (*(volatile u8 *)0xE000)
#define MMC3_IRQ_ENABLE         (*(volatile u8 *)0xE001)

union MMC3_bank_select_t {
    u8 value;
    struct {
        u8 bank_select : 3;
        u8 unused : 3;
        u8 prg_mode : 1;
        u8 chr_mode : 1;
    };
};

extern volatile union MMC3_bank_select_t MMC3_bank_select;

union MMC3_bank_data_t {
    u8 value;
    struct {
        u8 bank_data : 8;
    } chr_1k;
    struct {
        u8 bank_data : 8;
    } chr_2k;
    struct {
        u8 bank_data : 8;
    } prg_8k;
};

extern volatile union MMC3_bank_data_t MMC3_bank_data;

void setup_mmc3_scanline_irq(u8 scanline);
void mmc3_init(void);

#endif