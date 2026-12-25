// DOL unit .text 0x80156BC0: libpng 1.0.8 pngrtran.c, png_do_read_swap_alpha.
#include "png/png_priv.h"

extern "C" void fn_80156BC0(png_row_info* row_info, u8* row) {
    u32 row_width = row_info->width;
    if (row_info->color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
        // RGBA to ARGB
        if (row_info->bit_depth == 8) {
            u8* sp = row + row_info->rowbytes;
            u8* dp = sp;
            u8 save;
            u32 i;
            for (i = 0; i < row_width; i++) {
                save = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = save;
            }
        } else {
            u8* sp = row + row_info->rowbytes;
            u8* dp = sp;
            u8 save[2];
            u32 i;
            for (i = 0; i < row_width; i++) {
                save[0] = *(--sp);
                save[1] = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = save[0];
                *(--dp) = save[1];
            }
        }
    } else if (row_info->color_type == 4) {  // PNG_COLOR_TYPE_GRAY_ALPHA
        if (row_info->bit_depth == 8) {
            u8* sp = row + row_info->rowbytes;
            u8* dp = sp;
            u8 save;
            u32 i;
            for (i = 0; i < row_width; i++) {
                save = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = save;
            }
        } else {
            u8* sp = row + row_info->rowbytes;
            u8* dp = sp;
            u8 save[2];
            u32 i;
            for (i = 0; i < row_width; i++) {
                save[0] = *(--sp);
                save[1] = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = *(--sp);
                *(--dp) = save[0];
                *(--dp) = save[1];
            }
        }
    }
}
