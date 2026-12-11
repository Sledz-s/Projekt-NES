#include <stdint.h>
#include "mapper.h"
#include "graphics/graphic.h"

volatile uint8_t mmc3_previous_bank = 0;
volatile uint8_t mmc3_current_bank = 0;

volatile union MMC3_bank_select_t MMC3_bank_select;
volatile union MMC3_bank_data_t MMC3_bank_data;

void setup_mmc3_scanline_irq(uint8_t scanline) {
    MMC3_IRQ_DISABLE = 0;
    MMC3_IRQ_LATCH = scanline;   
    MMC3_IRQ_RELOAD = 0;         
    MMC3_IRQ_ENABLE = 0;         
}

void mmc3_init(void) {
    graphics_chr_set_mode(0); 

    MMC3_NAMETABLE_STYLE = 0;       
    MMC3_PRG_RAM_PROCECT = 0x80; 

    MMC3_BANK_SELECT = 0; MMC3_BANK_DATA = 0; // $0000-$07FF (2KB)
    MMC3_BANK_SELECT = 1; MMC3_BANK_DATA = 2; // $0800-$0FFF (2KB)
    MMC3_BANK_SELECT = 2; MMC3_BANK_DATA = 4; // $1000-$13FF (1KB)
    MMC3_BANK_SELECT = 3; MMC3_BANK_DATA = 5; // $1400-$17FF (1KB)
    MMC3_BANK_SELECT = 4; MMC3_BANK_DATA = 6; // $1800-$1BFF (1KB)
    MMC3_BANK_SELECT = 5; MMC3_BANK_DATA = 7; // $1C00-$1FFF (1KB)
}

