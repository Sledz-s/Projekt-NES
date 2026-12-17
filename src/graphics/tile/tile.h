#ifndef TILE_H
#define TILE_H

#include <nestype.h>

typedef enum: u8 {
    COLLISION_NONE = 0,
    COLLISION_SOLID,

    COLLISION_SLOPE_UP,
    COLLISION_SLOPE_DOWN,

    COLLISION_WATER,
    COLLISION_LADDER,

    COLLISION_DAMAGE
} collision_t;

typedef struct {
    u8 tiles[4];
} metatile_graphics_t;

typedef struct {
    u8 collision;
} metatile_properties_t;
#endif