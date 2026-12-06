#include <stdint.h>
#include "mapper.h"


void setup_mmc3_scanline_irq(uint8_t scanline) {
    MMC3_IRQ_DISABLE = 0;
    MMC3_IRQ_LATCH = scanline;   
    MMC3_IRQ_RELOAD = 0;         
    MMC3_IRQ_ENABLE = 0;         
}

void mmc3_init(void) {
    MMC3_NAMETABLE_STYLE = 0;       
    MMC3_PRG_RAM_PROCECT = 0x80; 

    // Ustaw domyślne banki CHR (0..5)
    MMC3_BANK_SELECT = 0; MMC3_BANK_DATA = 0; // $0000-$07FF (2KB)
    MMC3_BANK_SELECT = 1; MMC3_BANK_DATA = 2; // $0800-$0FFF (2KB)
    MMC3_BANK_SELECT = 2; MMC3_BANK_DATA = 4; // $1000-$13FF (1KB)
    MMC3_BANK_SELECT = 3; MMC3_BANK_DATA = 5; // $1400-$17FF (1KB)
    MMC3_BANK_SELECT = 4; MMC3_BANK_DATA = 6; // $1800-$1BFF (1KB)
    MMC3_BANK_SELECT = 5; MMC3_BANK_DATA = 7; // $1C00-$1FFF (1KB)
}
