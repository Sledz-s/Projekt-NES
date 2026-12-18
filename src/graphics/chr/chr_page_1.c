#include <nestype.h>
#include "chr.h"

const u8 chr_page_1[CHR_PAGE_SIZE_2K]
__attribute__((used, section(".chr_rom.1"))) = {
    #embed "test.chr"
};