#include <nestype.h>
#include "chr.h"

const u8 chr_page_0[CHR_PAGE_SIZE_2K]
__attribute__((used, section(".chr_rom.0"))) = {
    #embed "test.chr"
};