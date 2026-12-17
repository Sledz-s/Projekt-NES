#ifndef PALETTE_H
#define PALETTE_H

#include <stdint.h>
#include <nes.h>
#include "lib/nes.h"

#define PALETTE_SIZE 32

#define PALETTE_SIZE_HALF 16

#define PACKET_INDEX(index) ((index) * 4)

#define WRITE_PALETTE \
    (void)PPU_STATUS; \
    PPU_ADDR = 0x3F;  \
    PPU_ADDR = 0x00;

#define WRITE_SPR_PALETTE   \
    (void)PPU_STATUS;       \
    PPU_ADDR = 0x3F;        \
    PPU_ADDR = 0x10;

typedef struct {
    uint8_t colors[PALETTE_SIZE];
} Palette;

extern volatile Palette current_palette;

#define PALETTE_UPDATE_BG   0x01
#define PALETTE_UPDATE_SPR  0x02
#define PALETTE_FADE_IN     0x04
#define PALETTE_FADE_OUT    0x08

typedef union{
    uint8_t flags;
    struct {
        uint8_t update_bg  : 1;
        uint8_t update_spr : 1;
        uint8_t fade_in    : 1;
        uint8_t fade_out   : 1;
        uint8_t reserved   : 4;
    };
} PaletteFlag;


extern volatile PaletteFlag palette_flag;

extern const Palette palette_default;

void color_fade();

void palette_load(const Palette *palette);
void palette_update(void);
void spr_palette_update(void);
void bg_palette_update(void);
uint8_t palette_get_color(uint8_t index);
void palette_set_color_packet(uint8_t index, uint8_t *packet);

#define PALETTE_SET_COLOR(index, color)         \
    do {                                        \
        current_palette.colors[index] = color;  \
    } while(0)

#endif