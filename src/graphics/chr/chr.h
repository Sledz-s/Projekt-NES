#ifndef CHR_H
#define CHR_H

#include <nestype.h>

#define TILE_SIZE 16
#define TILE_OFFSET(index) ((index) * TILE_SIZE)

#define CHR_PAGE_SIZE_4K    4096
#define CHR_PAGE_SIZE_2K    2048
#define CHR_PAGE_SIZE_1K    1024

#define CHR_TILES_PER_PAGE  256

extern const u8 chr_page_0[CHR_PAGE_SIZE_2K];
extern const u8 chr_page_1[CHR_PAGE_SIZE_2K];

#endif