#ifndef PALETTE_H
#define PALETTE_H

#include <nes.h>
#include "lib/nes.h"
#include <nestype.h>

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
    u8 colors[PALETTE_SIZE];
} Palette;

extern volatile Palette current_palette;

#define PALETTE_UPDATE_BG   0x01
#define PALETTE_UPDATE_SPR  0x02
#define PALETTE_FADE_IN     0x04
#define PALETTE_FADE_OUT    0x08

typedef union{
    u8 flags;
    struct {
        u8 update_bg  : 1;
        u8 update_spr : 1;
        u8 fade_in    : 1;
        u8 fade_out   : 1;
        u8 reserved   : 4;
    };
} PaletteFlag;


extern volatile PaletteFlag palette_flag;

extern const Palette palette_default;

void color_fade();

void palette_load(const Palette *palette);
void palette_update(void);
void spr_palette_update(void);
void bg_palette_update(void);
u8 palette_get_color(u8 index);
void palette_set_color_packet(u8 index, u8 *packet);

#define PALETTE_SET_COLOR(index, color)         \
    do {                                        \
        current_palette.colors[index] = color;  \
    } while(0)

#endif