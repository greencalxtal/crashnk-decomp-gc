// DOL unit .text 0x80156194: libpng 1.0.8 pngrtran.c, png_do_unpack.
#include "png/png_priv.h"

extern "C" void fn_80156194(png_row_info* row_info, u8* row) {
    if (row_info->bit_depth < 8) {
        u32 i;
        u32 row_width = row_info->width;
        switch (row_info->bit_depth) {
            case 1: {
                u8* sp = row + ((row_width - 1) >> 3);
                u8* dp = row + row_width - 1;
                u32 shift = 7 - (int)((row_width + 7) & 7);
                for (i = 0; i < row_width; i++) {
                    *dp = (u8)((*sp >> shift) & 0x1);
                    if (shift == 7) {
                        shift = 0;
                        sp--;
                    } else {
                        shift++;
                    }
                    dp--;
                }
                break;
            }
            case 2: {
                u8* sp = row + ((row_width - 1) >> 2);
                u8* dp = row + row_width - 1;
                u32 shift = (int)((3 - ((row_width + 3) & 3)) << 1);
                for (i = 0; i < row_width; i++) {
                    *dp = (u8)((*sp >> shift) & 0x3);
                    if (shift == 6) {
                        shift = 0;
                        sp--;
                    } else {
                        shift += 2;
                    }
                    dp--;
                }
                break;
            }
            case 4: {
                u8* sp = row + ((row_width - 1) >> 1);
                u8* dp = row + row_width - 1;
                u32 shift = (int)((1 - ((row_width + 1) & 1)) << 2);
                for (i = 0; i < row_width; i++) {
                    *dp = (u8)((*sp >> shift) & 0xf);
                    if (shift == 4) {
                        shift = 0;
                        sp--;
                    } else {
                        shift = 4;
                    }
                    dp--;
                }
                break;
            }
        }
        row_info->bit_depth = 8;
        row_info->pixel_depth = (u8)(8 * row_info->channels);
        row_info->rowbytes = row_width * row_info->channels;
    }
}
