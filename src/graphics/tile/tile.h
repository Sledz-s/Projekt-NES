#ifndef TILE_H
#define TILE_H

#include <stdint.h>

typedef enum: uint8_t {
    COLLISION_NONE = 0,
    COLLISION_SOLID,

    COLLISION_SLOPE_UP,
    COLLISION_SLOPE_DOWN,

    COLLISION_WATER,
    COLLISION_LADDER,

    COLLISION_DAMAGE
} collision_t;

typedef struct {
    uint8_t tiles[4];
} metatile_graphics_t;

typedef struct {
    uint8_t collision;
} metatile_properties_t;
#endif