#ifndef METATILE_H
#define METATILE_H

#include <nestype.h>
#include "tile.h"

extern const metatile_properties_t metatile_properties[];
extern const metatile_graphics_t metatile_graphics[];
extern const u8 DEBUG_map[];

void load_screen(void);

static inline u8 map_read(uint8_t *index, uint8_t *ended) {
    if (*ended)
        return 0;

    u8 id = DEBUG_map[*index];

    if (id == 0xFF) {
        *ended = 1;
        return 0;
    }

    (*index)++;

    return id;
}

#endif