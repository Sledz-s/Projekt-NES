#include "tile.h"
#include "metatile.h"

// test
const metatile_t metatiles[] = {
    {
        {0, 0, 0, 0},
        0,
        COLLISION_NONE
    },

    {
        {1, 2, 3, 4},
        0,
        COLLISION_SOLID
    },

    {   // DEBUG
        {0xFF, 0xEF, 0xDF, 0xDF},
        0,
        COLLISION_SOLID
    }
};

const uint8_t metatile_count = sizeof(metatiles) / sizeof(metatiles[0]);