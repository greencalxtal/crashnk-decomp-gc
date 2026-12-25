// DOL unit .text 0x80156AF8: libpng 1.0.8 pngrtran.c, png_do_chop.
#include "png/png_priv.h"

extern "C" void fn_80156AF8(png_row_info* row_info, u8* row) {
    if (row_info->bit_depth == 16) {
        u8* sp = row;
        u8* dp = row;
        u32 i;
        u32 istop = row_info->width * row_info->channels;
        for (i = 0; i < istop; i++, sp += 2, dp++) {
            *dp = *sp;
        }
        row_info->bit_depth = 8;
        row_info->pixel_depth = (u8)(8 * row_info->channels);
        row_info->rowbytes = row_info->width * row_info->channels;
    }
}
