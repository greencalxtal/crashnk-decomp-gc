// DOL unit .text 0x80157704: libpng 1.0.8 pngrtran.c, png_do_read_filler.
#include "png/png_priv.h"

// The 16 bit paths size sp/dp for 8 bit samples, as retail does.
extern "C" void fn_80157704(png_row_info* row_info, u8* row, u32 filler, u32 flags) {
    u32 i;
    u32 row_width = row_info->width;
    u8 hi_filler = (u8)((filler >> 8) & 0xff);
    u8 lo_filler = (u8)(filler & 0xff);

    if (row_info->color_type == PNG_COLOR_TYPE_GRAY) {
        if (row_info->bit_depth == 8) {
            if (flags & 0x80) {  // PNG_FLAG_FILLER_AFTER
                u8* sp = row + row_width;
                u8* dp = sp + row_width;
                for (i = 1; i < row_width; i++) {
                    *(--dp) = lo_filler;
                    *(--dp) = *(--sp);
                }
                *(--dp) = lo_filler;
                row_info->channels = 2;
                row_info->pixel_depth = 16;
                row_info->rowbytes = row_width * 2;
            } else {
                u8* sp = row + row_width;
                u8* dp = sp + row_width;
                for (i = 0; i < row_width; i++) {
                    *(--dp) = *(--sp);
                    *(--dp) = lo_filler;
                }
                row_info->channels = 2;
                row_info->pixel_depth = 16;
                row_info->rowbytes = row_width * 2;
            }
        } else if (row_info->bit_depth == 16) {
            if (flags & 0x80) {  // PNG_FLAG_FILLER_AFTER
                u8* sp = row + row_width;
                u8* dp = sp + row_width;
                for (i = 1; i < row_width; i++) {
                    *(--dp) = hi_filler;
                    *(--dp) = lo_filler;
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                }
                *(--dp) = hi_filler;
                *(--dp) = lo_filler;
                row_info->channels = 2;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
            } else {
                u8* sp = row + row_width;
                u8* dp = sp + row_width;
                for (i = 0; i < row_width; i++) {
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = hi_filler;
                    *(--dp) = lo_filler;
                }
                row_info->channels = 2;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
            }
        }
    } else if (row_info->color_type == PNG_COLOR_TYPE_RGB) {
        if (row_info->bit_depth == 8) {
            if (flags & 0x80) {  // PNG_FLAG_FILLER_AFTER
                u8* sp = row + row_width * 3;
                u8* dp = sp + row_width;
                for (i = 1; i < row_width; i++) {
                    *(--dp) = lo_filler;
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                }
                *(--dp) = lo_filler;
                row_info->channels = 4;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
            } else {
                u8* sp = row + row_width * 3;
                u8* dp = sp + row_width;
                for (i = 0; i < row_width; i++) {
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = lo_filler;
                }
                row_info->channels = 4;
                row_info->pixel_depth = 32;
                row_info->rowbytes = row_width * 4;
            }
        } else if (row_info->bit_depth == 16) {
            if (flags & 0x80) {  // PNG_FLAG_FILLER_AFTER
                u8* sp = row + row_width * 3;
                u8* dp = sp + row_width;
                for (i = 1; i < row_width; i++) {
                    *(--dp) = hi_filler;
                    *(--dp) = lo_filler;
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                }
                *(--dp) = hi_filler;
                *(--dp) = lo_filler;
                row_info->channels = 4;
                row_info->pixel_depth = 64;
                row_info->rowbytes = row_width * 8;
            } else {
                u8* sp = row + row_width * 3;
                u8* dp = sp + row_width;
                for (i = 0; i < row_width; i++) {
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = *(--sp);
                    *(--dp) = hi_filler;
                    *(--dp) = lo_filler;
                }
                row_info->channels = 4;
                row_info->pixel_depth = 64;
                row_info->rowbytes = row_width * 8;
            }
        }
    }
}
