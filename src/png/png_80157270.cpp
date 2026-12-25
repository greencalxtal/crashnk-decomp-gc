// DOL unit .text 0x80157270: libpng 1.0.8 pngrtran.c, png_do_read_invert_alpha.
#include "png/png_priv.h"

extern "C" void fn_80157270(png_row_info* row_info, u8* row) {
    u32 row_width = row_info->width;
    if (row_info->color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
        if (row_info->bit_depth == 8) {
            u8* sp = row + row_info->rowbytes;
            u8* dp = sp;
            u32 i;
            for (i = 0; i < row_width; i++) {
                *(--dp) = (u8)(255 - *(--sp));
                sp -= 3;
                dp = sp;
            }
        } else {
            u8* sp = row + row_info->rowbytes;
            u8* dp = sp;
            u32 i;
            for (i = 0; i < row_width; i++) {
                *(--dp) = (u8)(255 - *(--sp));
                *(--dp) = (u8)(255 - *(--sp));
                sp -= 6;
                dp = sp;
            }
        }
    } else if (row_info->color_type == 4) {  // PNG_COLOR_TYPE_GRAY_ALPHA
        if (row_info->bit_depth == 8) {
            u8* sp = row + row_info->rowbytes;
            u8* dp = sp;
            u32 i;
            for (i = 0; i < row_width; i++) {
                *(--dp) = (u8)(255 - *(--sp));
                *(--dp) = *(--sp);
            }
        } else {
            u8* sp = row + row_info->rowbytes;
            u8* dp = sp;
            u32 i;
            for (i = 0; i < row_width; i++) {
                *(--dp) = (u8)(255 - *(--sp));
                *(--dp) = (u8)(255 - *(--sp));
                sp -= 2;
                dp = sp;
            }
        }
    }
}
