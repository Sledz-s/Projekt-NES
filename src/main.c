#include <stdint.h>
#include <nes.h>
#include "lib/stdnes.h"
#include "main.h"

#include "mapper.h"
#include "palette.h"
#include "graphics/graphic.h"
#include "graphics/tile/metatile.h"

#include "lib/rng.h" 

//  ===================================================
//                      zero page
//  ===================================================

uint16_t camera_x __attribute__((section(".zp.bss")));
uint16_t camera_y __attribute__((section(".zp.bss")));
uint8_t camera_scroll_x __attribute__((section(".zp.bss")));
uint8_t camera_scroll_y __attribute__((section(".zp.bss")));

uint16_t player_x __attribute__((section(".zp.bss")));
uint16_t player_y __attribute__((section(".zp.bss")));

uint8_t player_sub_x __attribute__((section(".zp.bss")));
uint8_t player_sub_y __attribute__((section(".zp.bss")));

int8_t player_y_speed __attribute__((section(".zp.bss")));
int8_t player_x_speed __attribute__((section(".zp.bss")));

//  ===================================================

uint8_t grounded = 0;

volatile uint8_t nmi_ready = 0;
volatile uint8_t current_color = 0x2A;

uint8_t oam_used = 0;

uint8_t oam_buffer[256] __attribute__((aligned(256)));
sprite_data_t *oam = (sprite_data_t *)oam_buffer;

const sprite_data_t metasprite[] = {
    {.x=0, .y=0, .attribute=0, .tile_ID=0x02},
    {.x=0, .y=8, .attribute=0, .tile_ID=0x03},
    {.x=8, .y=0, .attribute=0, .tile_ID=0x04},
    {.x=8, .y=8, .attribute=0, .tile_ID=0x05}
};

void draw_metasprite(uint16_t x, uint16_t y, const sprite_data_t *parts, uint8_t count) {
    const sprite_data_t *part = parts;

    while (count--) {

        if (oam_used >= 64)
            return;

        uint16_t sprite_x = x + part->x;
        uint16_t sprite_y = y + part->y;

        if (sprite_x <= 255 && sprite_y >= 1 && sprite_y <= 240) {
            sprite_data_t *dst = &oam[oam_used];

            dst->y = (uint8_t)(sprite_y - 1);
            dst->tile_ID = part->tile_ID;
            dst->attribute = part->attribute;
            dst->x = (uint8_t)sprite_x;

            oam_used++;
        }

        part++;
    }
}

//  ===================================================
// PPU stuff

inline void ppu_wait_vblank_poll(void) {
    while (!(PPU_STATUS & 0x80));
}

void ppu_clear_nametable(void) {
    ppu_set_address(0x2000);
    for (uint16_t i = 0; i < 1024; i++) {
        PPU_DATA = 0;
    }
}

void ppu_draw_test_tile(void) {
    uint16_t address = 0x2000 + TILE_Y * 32 + TILE_X;
    ppu_set_address(address);
    PPU_DATA = 1;
}

void oam_clear(void) {
    for (uint8_t i = 0; i < 64; i++) {
        oam[i].y = 0xFF;
    }
}

//  ===================================================

void Reset(void) {
    PPU_CTRL = 0; 
    PPU_MASK = 0; 

    ppu_wait_vblank_poll();
    ppu_wait_vblank_poll();

    mmc3_init();
    MMC3_IRQ_DISABLE = 0;

    ppu_clear_nametable();
    load_screen();

    // DEBUG
    for(uint8_t i = 0; i < PALETTE_SIZE; i++) current_palette.colors[i] = palette_default.colors[i];

    PALETTE_SET_COLOR(0x01, 0x2A);  // BG
    PALETTE_SET_COLOR(0x11, 0x2A);  // SPRITE
    PALETTE_SET_COLOR(0x13, 0x2A);  // SPRITE

    palette_flag = PALETTE_FLAG_UPDATE;

    // var reset
    camera_x = 0;
    camera_y = 0;
    camera_scroll_x = 0x02;
    camera_scroll_y = 0x02;

    player_x = 40;
    player_y = 40;
    player_sub_x = 0;
    player_sub_y = 0;

    player_y_speed = 0;
    grounded = 0;

    player_x_speed = 0;

    graphics_chr_set_mode(0);
    graphics_chr_set_bank_1k(0, 0);

    init_rand();

    PPU_CTRL = 0x80 | PPU_CTRL_NAMETABLE_0;
}

NMI {
    // Skip if not ready
    if (nmi_ready) {
    OAM_ADDR = 0;
    OAM_DMA = ((uint16_t)oam_buffer) >> 8;

    if (palette_flag == PALETTE_FLAG_UPDATE) {
        palette_update();
    } else if (palette_flag == PALETTE_FLAG_ONLY_BG) {
        bg_palette_update();
    } else if (palette_flag == PALETTE_FLAG_ONLY_SPR) {
        spr_palette_update();
    }
    
    (void)PPU_STATUS;
    PPU_SCROLL = camera_x >> 2;
    PPU_SCROLL = camera_y >> 2;

    PPU_CTRL = (0x88 | PPU_CTRL_NAMETABLE_0);
    PPU_MASK = 0x1E;
    
    nmi_ready = 0;
    // setup_mmc3_scanline_irq(79);
    }
}

IRQ_NONR void irq(void) {
    MMC3_IRQ_DISABLE = 0;

    (void)PPU_STATUS; 
    PPU_SCROLL++;
    PPU_SCROLL++;
}

#define GRAVITY 1
#define JUMP_SPEED 16
#define X_SPEED 16
#define FLOOR_Y 0xAA

#define WALK_SPEED 4
#define MAX_WALK_SPEED 4
#define WALK_ACCEL 1
#define WALK_FRICTION 1

void player_move(void) {
    if (PRESS_RIGHT) {
        player_x_speed += WALK_ACCEL;

        if (player_x_speed > MAX_WALK_SPEED)
            player_x_speed = MAX_WALK_SPEED;
    }
    else if (PRESS_LEFT) {
        player_x_speed -= WALK_ACCEL;

        if (player_x_speed < -MAX_WALK_SPEED)
            player_x_speed = -MAX_WALK_SPEED;
    }
    else {
        // Tarcie
        if (player_x_speed > 0) {
            player_x_speed -= WALK_FRICTION;

            if (player_x_speed < 0)
                player_x_speed = 0;
        }
        else if (player_x_speed < 0) {
            player_x_speed += WALK_FRICTION;

            if (player_x_speed > 0)
                player_x_speed = 0;
        }
    }

    int8_t sub_x = (int8_t)player_sub_x + player_x_speed;

    while (sub_x < 0) {
        player_x--;
        sub_x += 4;
    }

    while (sub_x >= 4) {
        player_x++;
        sub_x -= 4;
    }

    player_sub_x = (uint8_t)sub_x;

    // SKOK
    if (PRESSED_A && grounded) {
        player_y_speed = JUMP_SPEED;
        grounded = 0;
    }

    // RUCH PIONOWY
    if (!grounded) {

        player_y_speed -= GRAVITY;

        if (player_y_speed < -8) player_y_speed = -8;
        

        int8_t sub_y = (int8_t)player_sub_y - player_y_speed;

        while (sub_y < 0) {
            player_y--;
            sub_y += 4;
        }

        while (sub_y >= 4) {
            player_y++;
            sub_y -= 4;
        }

        player_sub_y = (uint8_t)sub_y;
    }   

    // PODŁOGA
    if (player_y >= FLOOR_Y) {
        player_y = FLOOR_Y;
        player_sub_y = 0;
        player_y_speed = 0;
        grounded = 1;
    }
}

//  ===================================================

enum game_state_t: uint8_t {
    TITLE_STATE,
    INTRO_STATE,
    DEMO_STATE
} GAME_STATE;

void title_update(void);
void intro_update(void);
void demo_update(void);

const GameStateFunc game_states[] = {
    title_update,
    intro_update,
    demo_update
};

void title_update(void){
    if (PRESSED_START)  GAME_STATE = DEMO_STATE;
}

void demo_update(void) {
    player_move();

        static uint8_t previous_grounded = 255;

    if (grounded != previous_grounded) {

        current_color = grounded ? 0x2B : 0x2A;

        PALETTE_SET_COLOR(0x01, current_color);

        palette_flag = PALETTE_FLAG_ONLY_BG;
        previous_grounded = grounded;
    }

    oam_clear();
    oam_used = 0;
    draw_metasprite(player_x, player_y, metasprite, 4);
}

void intro_update(void) {
    return; // placeholder
}

//  ===================================================

// REMEMBER, sprites takes grahpics from second 4KB of CHR-ROM
int main(void) {
    Reset();

    // SEI;
    // FRAME_COUNTER = 0x40;   
    // APU_STATUS = 0x00;
    // CLI;
    
    controller = 0;
    controller_prev = 0;

    GAME_STATE = DEMO_STATE;

    palette_flag = PALETTE_FLAG_UPDATE;
    
    while (1) {
        while (nmi_ready);

        rng();

        read_controller_1();
        game_states[GAME_STATE]();
        controller_prev = controller;

        // frame is ready
        nmi_ready = 1;
    }

    return 0;
}