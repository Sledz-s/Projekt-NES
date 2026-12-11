#ifndef CHR_H
#define CHR_H

#define TILE_SIZE 16
#define TILE_OFFSET(index) ((index) * TILE_SIZE)

#define CHR_PAGE_SIZE 4096
#define CHR_TILES_PER_PAGE 256

extern const uint8_t chr_page_0[CHR_PAGE_SIZE];
extern const uint8_t chr_page_1[CHR_PAGE_SIZE];

#endif