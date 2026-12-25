// DOL unit .text 0x8015BC30: libpng 1.0.8 pngrtran.c, png_build_gamma_table.
#include "png/png_priv.h"

// png_struct fields without a named slot in png_priv.h
#define PNG_FIELD(p, type, off) (*(type*)((u8*)(p) + (off)))
#define PNG_GAMMA_SHIFT(p)    PNG_FIELD(p, int, 0x118)
#define PNG_SCREEN_GAMMA(p)   PNG_FIELD(p, float, 0x120)
#define PNG_GAMMA_TABLE(p)    PNG_FIELD(p, u8*, 0x124)
#define PNG_GAMMA_FROM_1(p)   PNG_FIELD(p, u8*, 0x128)
#define PNG_GAMMA_TO_1(p)     PNG_FIELD(p, u8*, 0x12C)
#define PNG_GAMMA_16(p)       PNG_FIELD(p, u16**, 0x130)
#define PNG_GAMMA_16_FROM_1(p) PNG_FIELD(p, u16**, 0x134)
#define PNG_GAMMA_16_TO_1(p)  PNG_FIELD(p, u16**, 0x138)
#define PNG_SIG_BIT(p)        PNG_FIELD(p, png_color_8, 0x13C)

extern "C" {
double pow(double, double);
extern int lbl_80221F40[8];    // png_gamma_shift
}

extern "C" void fn_8015BC30(png_structp png_ptr)
{
    if (png_ptr->gamma != 0.0) {
        if (png_ptr->bit_depth <= 8) {
            int i;
            double g;

            if (PNG_SCREEN_GAMMA(png_ptr) > .000001)
                g = 1.0 / (png_ptr->gamma * PNG_SCREEN_GAMMA(png_ptr));
            else
                g = 1.0;

            PNG_GAMMA_TABLE(png_ptr) = (u8*)fn_8015342C(png_ptr, 256);
            for (i = 0; i < 256; i++)
                PNG_GAMMA_TABLE(png_ptr)[i] = (u8)(pow((double)i / 255.0, g) * 255.0 + .5);

            if (png_ptr->transformations & (PNG_BACKGROUND | PNG_RGB_TO_GRAY)) {
                g = 1.0 / (png_ptr->gamma);

                PNG_GAMMA_TO_1(png_ptr) = (u8*)fn_8015342C(png_ptr, 256);
                for (i = 0; i < 256; i++)
                    PNG_GAMMA_TO_1(png_ptr)[i] = (u8)(pow((double)i / 255.0, g) * 255.0 + .5);

                PNG_GAMMA_FROM_1(png_ptr) = (u8*)fn_8015342C(png_ptr, 256);
                if (PNG_SCREEN_GAMMA(png_ptr) > 0.000001)
                    g = 1.0 / PNG_SCREEN_GAMMA(png_ptr);
                else
                    g = png_ptr->gamma;  // probably doing rgb_to_gray

                for (i = 0; i < 256; i++)
                    PNG_GAMMA_FROM_1(png_ptr)[i] = (u8)(pow((double)i / 255.0, g) * 255.0 + .5);
            }
        } else {
            double g;
            int i, j, shift, num;
            int sig_bit;
            u32 ig;

            if (png_ptr->color_type & PNG_COLOR_MASK_COLOR) {
                sig_bit = (int)PNG_SIG_BIT(png_ptr).red;
                if ((int)PNG_SIG_BIT(png_ptr).green > sig_bit)
                    sig_bit = PNG_SIG_BIT(png_ptr).green;
                if ((int)PNG_SIG_BIT(png_ptr).blue > sig_bit)
                    sig_bit = PNG_SIG_BIT(png_ptr).blue;
            } else {
                sig_bit = (int)PNG_SIG_BIT(png_ptr).gray;
            }

            if (sig_bit > 0)
                shift = 16 - sig_bit;
            else
                shift = 0;

            if (png_ptr->transformations & PNG_16_TO_8) {
                if (shift < (16 - 11))  // PNG_MAX_GAMMA_8
                    shift = (16 - 11);
            }

            if (shift > 8)
                shift = 8;
            if (shift < 0)
                shift = 0;

            PNG_GAMMA_SHIFT(png_ptr) = (u8)shift;
            num = (1 << (8 - shift));

            if (PNG_SCREEN_GAMMA(png_ptr) > .000001)
                g = 1.0 / (png_ptr->gamma * PNG_SCREEN_GAMMA(png_ptr));
            else
                g = 1.0;

            PNG_GAMMA_16(png_ptr) = (u16**)fn_8015342C(png_ptr, num * sizeof(u16*));

            if (png_ptr->transformations & (PNG_16_TO_8 | PNG_BACKGROUND)) {
                double fin, fout;
                u32 last, max;

                for (i = 0; i < num; i++)
                    PNG_GAMMA_16(png_ptr)[i] = (u16*)fn_8015342C(png_ptr, 256 * sizeof(u16));

                g = 1.0 / g;
                last = 0;
                for (i = 0; i < 256; i++) {
                    fout = ((double)i + 0.5) / 256.0;
                    fin = pow(fout, g);
                    max = (u32)(fin * (double)((u32)num << 8));
                    while (last <= max) {
                        PNG_GAMMA_16(png_ptr)[(int)(last & (0xff >> shift))]
                            [(int)(last >> (8 - shift))] = (u16)((u16)i | ((u16)i << 8));
                        last++;
                    }
                }
                while (last < ((u32)num << 8)) {
                    PNG_GAMMA_16(png_ptr)[(int)(last & (0xff >> shift))]
                        [(int)(last >> (8 - shift))] = (u16)65535L;
                    last++;
                }
            } else {
                for (i = 0; i < num; i++) {
                    PNG_GAMMA_16(png_ptr)[i] = (u16*)fn_8015342C(png_ptr, 256 * sizeof(u16));
                    ig = (((u32)i * (u32)lbl_80221F40[shift]) >> 4);
                    for (j = 0; j < 256; j++)
                        PNG_GAMMA_16(png_ptr)[i][j] =
                            (u16)(pow((double)(ig + ((u32)j << 8)) / 65535.0, g) * 65535.0 + .5);
                }
            }

            if (png_ptr->transformations & (PNG_BACKGROUND | PNG_RGB_TO_GRAY)) {
                g = 1.0 / (png_ptr->gamma);

                PNG_GAMMA_16_TO_1(png_ptr) = (u16**)fn_8015342C(png_ptr, num * sizeof(u16*));
                for (i = 0; i < num; i++) {
                    PNG_GAMMA_16_TO_1(png_ptr)[i] = (u16*)fn_8015342C(png_ptr, 256 * sizeof(u16));
                    ig = (((u32)i * (u32)lbl_80221F40[shift]) >> 4);
                    for (j = 0; j < 256; j++)
                        PNG_GAMMA_16_TO_1(png_ptr)[i][j] =
                            (u16)(pow((double)(ig + ((u32)j << 8)) / 65535.0, g) * 65535.0 + .5);
                }

                if (PNG_SCREEN_GAMMA(png_ptr) > 0.000001)
                    g = 1.0 / PNG_SCREEN_GAMMA(png_ptr);
                else
                    g = png_ptr->gamma;  // probably doing rgb_to_gray

                PNG_GAMMA_16_FROM_1(png_ptr) = (u16**)fn_8015342C(png_ptr, num * sizeof(u16*));
                for (i = 0; i < num; i++) {
                    PNG_GAMMA_16_FROM_1(png_ptr)[i] = (u16*)fn_8015342C(png_ptr, 256 * sizeof(u16));
                    ig = (((u32)i * (u32)lbl_80221F40[shift]) >> 4);
                    for (j = 0; j < 256; j++)
                        PNG_GAMMA_16_FROM_1(png_ptr)[i][j] =
                            (u16)(pow((double)(ig + ((u32)j << 8)) / 65535.0, g) * 65535.0 + .5);
                }
            }
        }
    }
}
