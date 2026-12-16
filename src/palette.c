#include <stdint.h>
#include <nes.h>
#include "palette.h"

volatile Palette current_palette;

volatile PaletteFlag palette_flag = PALETTE_FLAG_NONE;

const Palette palette_default = {
    .colors = {
        // BG
        0x0F, 0x21, 0x16, 0x30,
        0x0F, 0x12, 0x22, 0x32,
        0x0F, 0x06, 0x16, 0x26,
        0x0F, 0x09, 0x19, 0x29,

        // Sprites
        0x0F, 0x16, 0x27, 0x30,
        0x0F, 0x06, 0x17, 0x28,
        0x0F, 0x11, 0x21, 0x31,
        0x0F, 0x09, 0x19, 0x29
    }
};

void palette_load(const Palette *palette) {
    for(uint8_t i = 0; i < PALETTE_SIZE; i++){
        current_palette.colors[i] = palette->colors[i];
    }
}

void palette_update(void) {
    WRITE_PALETTE
    for(uint8_t i = 0; i < PALETTE_SIZE; i++)PPU_DATA = current_palette.colors[i];
    palette_flag = PALETTE_FLAG_NONE;
}

void spr_palette_update(void) {
    WRITE_SPR_PALETTE
    for(uint8_t i = 0; i < PALETTE_SIZE_HALF; i++)PPU_DATA = current_palette.colors[i];
    palette_flag = PALETTE_FLAG_NONE;
}

void bg_palette_update(void) {
    WRITE_PALETTE
    for(uint8_t i = 0; i < PALETTE_SIZE_HALF; i++)PPU_DATA = current_palette.colors[i];
    palette_flag = PALETTE_FLAG_NONE;
}

// use it on your own risk like in ASM
void palette_set_color_packet(uint8_t index, uint8_t *packet) {
    current_palette.colors[index] = *packet;
    current_palette.colors[index + 1] = *(packet + 1);
    current_palette.colors[index + 2] = *(packet + 2);
    current_palette.colors[index + 3] = *(packet + 3);
}

uint8_t palette_get_color(uint8_t index) {
    return current_palette.colors[index];
}

void color_fade();
