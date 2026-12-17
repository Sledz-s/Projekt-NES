#include "tile.h"
#include "metatile.h"
#include "../../lib/nes.h"
#include "../../lib/stdnes.h"
#include <stdint.h>

// test
const metatile_graphics_t metatile_graphics[] = {
    {{0, 0, 0, 0}},
    {{1, 1, 1, 1}},
    {{2, 4, 3, 5}},
};

const metatile_properties_t metatile_properties[] = {
    {0},
    {0},
    {0}
};

const uint8_t DEBUG_map[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x01, 0x02, 0x00,
    0x00, 0x02, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0xFF
};

#define MAP_WIDTH  16
#define MAP_HEIGHT 15

void load_screen(void) {
    (void)PPU_STATUS;

    uint8_t map_index = 0;
    uint8_t map_ended = 0;

    uint8_t x;
    uint8_t y;

    uint8_t row[MAP_WIDTH];

    for (y = 0; y < MAP_HEIGHT; y++) {

        // Odczyt identyfikatorów wiersza
        for (x = 0; x < MAP_WIDTH; x++) {
            uint8_t id = 0;

            if (!map_ended) {
                id = DEBUG_map[map_index];

                if (id == 0xFF) {
                    map_ended = 1;
                    id = 0;
                } else {
                    map_index++;
                }
            }

            row[x] = id;
        }

        // Górna połowa
        ppu_set_address(0x2000 + (uint16_t)y * 64);

        const metatile_graphics_t *graphics;

        for (x = 0; x < MAP_WIDTH; x++) {
            graphics = &metatile_graphics[row[x]];

            PPU_DATA = graphics->tiles[0];
            PPU_DATA = graphics->tiles[1];
        }

        // Dolna połowa
        ppu_set_address(0x2020 + (uint16_t)y * 64);

        for (x = 0; x < MAP_WIDTH; x++) {
            graphics = &metatile_graphics[row[x]];

            PPU_DATA = graphics->tiles[2];
            PPU_DATA = graphics->tiles[3];
        }
    }
}