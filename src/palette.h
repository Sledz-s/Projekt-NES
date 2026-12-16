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

typedef enum : uint8_t {
    PALETTE_FLAG_NONE,
    PALETTE_FLAG_UPDATE,
    PALETTE_FLAG_FADE_IN,
    PALETTE_FLAG_FADE_OUT,
    PALETTE_FLAG_ONLY_BG,
    PALETTE_FLAG_ONLY_SPR
} PaletteFlag;

extern volatile PaletteFlag palette_flag;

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