// DOL unit .text 0x80156308: libpng 1.0.8 pngrtran.c, png_do_unshift.
#include "png/png_priv.h"

extern "C" void fn_80156308(png_row_info* row_info, u8* row, png_color_8* sig_bits) {
    if (row_info->color_type != PNG_COLOR_TYPE_PALETTE) {
        int shift[4];
        int channels = 0;
        int c;
        u16 value = 0;
        u32 row_width = row_info->width;

        if (row_info->color_type & PNG_COLOR_MASK_COLOR) {
            shift[channels++] = row_info->bit_depth - sig_bits->red;
            shift[channels++] = row_info->bit_depth - sig_bits->green;
            shift[channels++] = row_info->bit_depth - sig_bits->blue;
        } else {
            shift[channels++] = row_info->bit_depth - sig_bits->gray;
        }
        if (row_info->color_type & PNG_COLOR_MASK_ALPHA) {
            shift[channels++] = row_info->bit_depth - sig_bits->alpha;
        }

        for (c = 0; c < channels; c++) {
            if (shift[c] <= 0) {
                shift[c] = 0;
            } else {
                value = 1;
            }
        }
        if (!value) {
            return;
        }

        switch (row_info->bit_depth) {
            case 2: {
                u8* bp;
                u32 i;
                u32 istop = row_info->rowbytes;
                for (bp = row, i = 0; i < istop; i++) {
                    *bp >>= 1;
                    *bp++ &= 0x55;
                }
                break;
            }
            case 4: {
                u8* bp = row;
                u32 i;
                u32 istop = row_info->rowbytes;
                u8 mask = (u8)((((int)0xf0 >> shift[0]) & (int)0xf0) | (u8)((int)0xf >> shift[0]));
                for (i = 0; i < istop; i++) {
                    *bp >>= shift[0];
                    *bp++ &= mask;
                }
                break;
            }
            case 8: {
                u8* bp = row;
                u32 i;
                u32 istop = row_width * channels;
                for (i = 0; i < istop; i++) {
                    *bp++ >>= shift[i % channels];
                }
                break;
            }
            case 16: {
                u8* bp = row;
                u32 i;
                u32 istop = channels * row_width;
                for (i = 0; i < istop; i++) {
                    value = (u16)((*bp << 8) + *(bp + 1));
                    value >>= shift[i % channels];
                    *bp++ = (u8)(value >> 8);
                    *bp++ = (u8)(value & 0xff);
                }
                break;
            }
        }
    }
}
