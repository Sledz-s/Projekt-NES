#ifndef MAPPER_H
#define MAPPER_H

#include <stdint.h>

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

void setup_mmc3_scanline_irq(uint8_t scanline);
void mmc3_init(void);

#endif