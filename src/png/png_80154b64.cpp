// DOL unit .text 0x80154B64..0x80155ADC: fn_80154B64, libpng 1.0.x
// png_init_read_transformations (public libpng source, adjusted to the asm).
// __memcpy mirrors the source png_memcpy calls; palette size is not checked,
// as in libpng.
// Struct layout: see png_80154224.cpp.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

struct png_color {
    u8 red, green, blue;
};

struct png_color_16 {
    u8 index;
    u16 red, green, blue, gray;
};

struct png_struct_def {
    u8 pad_00[0x30];
    u32 transformations;        // 0x30
    u8 pad_34[0xD4 - 0x34];
    png_color* palette;         // 0xD4
    u16 num_palette;            // 0xD8
    u16 num_trans;              // 0xDA
    u8 pad_dc[0xE6 - 0xDC];
    u8 color_type;              // 0xE6
    u8 bit_depth;               // 0xE7
    u8 pad_e8[0xF0 - 0xE8];
    u8 background_gamma_type;   // 0xF0
    float background_gamma;     // 0xF4
    png_color_16 background;    // 0xF8
    png_color_16 background_1;  // 0x102
    u8 pad_10c[0x11C - 0x10C];
    float gamma;                // 0x11C
    float screen_gamma;         // 0x120
    u8* gamma_table;            // 0x124
    u8* gamma_from_1;           // 0x128
    u8* gamma_to_1;             // 0x12C
    u8 pad_130[0x13C - 0x130];
    u8 sig_red;                 // 0x13C
    u8 sig_green;               // 0x13D
    u8 sig_blue;                // 0x13E
    u8 pad_13f[0x148 - 0x13F];
    u8* trans;                  // 0x148
};

typedef png_struct_def* png_structp;

#define PNG_SHIFT 0x8
#define PNG_BACKGROUND 0x80
#define PNG_BACKGROUND_EXPAND 0x100
#define PNG_EXPAND 0x1000
#define PNG_GAMMA 0x2000
#define PNG_INVERT_ALPHA 0x80000
#define PNG_RGB_TO_GRAY 0x600000

#define png_composite(composite, fg, alpha, bg)                              \
    {                                                                        \
        u16 temp = (u16)((u16)(fg) * (u16)(alpha) +                          \
                         (u16)(bg) * (u16)(255 - (u16)(alpha)) + (u16)128);  \
        (composite) = (u8)((temp + (temp >> 8)) >> 8);                       \
    }

extern "C" {

double pow(double, double);
void fn_8015BC30(png_structp png);  // png_build_gamma_table

void fn_80154B64(png_structp png_ptr) {
    int color_type = png_ptr->color_type;

    if ((png_ptr->transformations & PNG_BACKGROUND_EXPAND) &&
        (png_ptr->transformations & PNG_EXPAND)) {
        if (!(color_type & 2)) {
            // expand the background gray to the full 8 bits
            switch (png_ptr->bit_depth) {
                case 1:
                    png_ptr->background.gray *= (u16)0xff;
                    png_ptr->background.red = png_ptr->background.green =
                        png_ptr->background.blue = png_ptr->background.gray;
                    break;
                case 2:
                    png_ptr->background.gray *= (u16)0x55;
                    png_ptr->background.red = png_ptr->background.green =
                        png_ptr->background.blue = png_ptr->background.gray;
                    break;
                case 4:
                    png_ptr->background.gray *= (u16)0x11;
                    png_ptr->background.red = png_ptr->background.green =
                        png_ptr->background.blue = png_ptr->background.gray;
                    break;
                case 8:
                case 16:
                    png_ptr->background.red = png_ptr->background.green =
                        png_ptr->background.blue = png_ptr->background.gray;
                    break;
            }
        } else if (color_type == 3) {
            png_ptr->background.red = png_ptr->palette[png_ptr->background.index].red;
            png_ptr->background.green = png_ptr->palette[png_ptr->background.index].green;
            png_ptr->background.blue = png_ptr->palette[png_ptr->background.index].blue;
            if (png_ptr->transformations & PNG_INVERT_ALPHA) {
                if (!(png_ptr->transformations & PNG_EXPAND)) {
                    int i, istop;
                    istop = (int)png_ptr->num_trans;
                    for (i = 0; i < istop; i++)
                        png_ptr->trans[i] = (u8)(255 - png_ptr->trans[i]);
                }
            }
        }
    }

    __memcpy(&png_ptr->background_1, &png_ptr->background, sizeof(png_color_16));

    if (png_ptr->transformations & (PNG_GAMMA | PNG_RGB_TO_GRAY)) {
        fn_8015BC30(png_ptr);

        if (png_ptr->transformations & PNG_BACKGROUND) {
            if (color_type == 3) {
                png_color back, back_1;
                png_color* palette = png_ptr->palette;
                int num_palette = png_ptr->num_palette;
                int i;

                if (png_ptr->background_gamma_type == 2) {
                    back.red = png_ptr->gamma_table[png_ptr->background.red];
                    back.green = png_ptr->gamma_table[png_ptr->background.green];
                    back.blue = png_ptr->gamma_table[png_ptr->background.blue];
                    back_1.red = png_ptr->gamma_to_1[png_ptr->background.red];
                    back_1.green = png_ptr->gamma_to_1[png_ptr->background.green];
                    back_1.blue = png_ptr->gamma_to_1[png_ptr->background.blue];
                } else {
                    double g, gs;
                    switch (png_ptr->background_gamma_type) {
                        case 1:
                            g = png_ptr->screen_gamma;
                            gs = 1.0;
                            break;
                        case 2:
                            g = 1.0 / png_ptr->gamma;
                            gs = 1.0 / (png_ptr->gamma * png_ptr->screen_gamma);
                            break;
                        case 3:
                            g = 1.0 / png_ptr->background_gamma;
                            gs = 1.0 / (png_ptr->background_gamma * png_ptr->screen_gamma);
                            break;
                        default:
                            g = 1.0;
                            gs = 1.0;
                            break;
                    }
                    if (__fabs(gs - 1.0) < 0.05) {
                        back.red = (u8)png_ptr->background.red;
                        back.green = (u8)png_ptr->background.green;
                        back.blue = (u8)png_ptr->background.blue;
                    } else {
                        back.red = (u8)(pow((double)png_ptr->background.red / 255.0, gs) * 255.0 + .5);
                        back.green = (u8)(pow((double)png_ptr->background.green / 255.0, gs) * 255.0 + .5);
                        back.blue = (u8)(pow((double)png_ptr->background.blue / 255.0, gs) * 255.0 + .5);
                    }
                    back_1.red = (u8)(pow((double)png_ptr->background.red / 255.0, g) * 255.0 + .5);
                    back_1.green = (u8)(pow((double)png_ptr->background.green / 255.0, g) * 255.0 + .5);
                    back_1.blue = (u8)(pow((double)png_ptr->background.blue / 255.0, g) * 255.0 + .5);
                }

                for (i = 0; i < num_palette; i++) {
                    if (i < (int)png_ptr->num_trans && png_ptr->trans[i] != 0xff) {
                        if (png_ptr->trans[i] == 0) {
                            __memcpy(&palette[i], &back, sizeof(png_color));
                        } else {
                            u8 v, w;

                            v = png_ptr->gamma_to_1[palette[i].red];
                            png_composite(w, v, png_ptr->trans[i], back_1.red);
                            palette[i].red = png_ptr->gamma_from_1[w];

                            v = png_ptr->gamma_to_1[palette[i].green];
                            png_composite(w, v, png_ptr->trans[i], back_1.green);
                            palette[i].green = png_ptr->gamma_from_1[w];

                            v = png_ptr->gamma_to_1[palette[i].blue];
                            png_composite(w, v, png_ptr->trans[i], back_1.blue);
                            palette[i].blue = png_ptr->gamma_from_1[w];
                        }
                    } else {
                        palette[i].red = png_ptr->gamma_table[palette[i].red];
                        palette[i].green = png_ptr->gamma_table[palette[i].green];
                        palette[i].blue = png_ptr->gamma_table[palette[i].blue];
                    }
                }
            } else {
                // color_type != 3
                double m = (double)(u32)((1 << png_ptr->bit_depth) - 1);
                double g = 1.0;
                double gs = 1.0;

                switch (png_ptr->background_gamma_type) {
                    case 1:
                        g = png_ptr->screen_gamma;
                        break;
                    case 2:
                        g = 1.0 / png_ptr->gamma;
                        gs = 1.0 / (png_ptr->gamma * png_ptr->screen_gamma);
                        break;
                    case 3:
                        g = 1.0 / png_ptr->background_gamma;
                        gs = 1.0 / (png_ptr->background_gamma * png_ptr->screen_gamma);
                        break;
                }

                if (color_type & 2) {
                    png_ptr->background_1.red =
                        (u16)(pow((double)png_ptr->background.red / m, g) * m + .5);
                    png_ptr->background_1.green =
                        (u16)(pow((double)png_ptr->background.green / m, g) * m + .5);
                    png_ptr->background_1.blue =
                        (u16)(pow((double)png_ptr->background.blue / m, g) * m + .5);
                    png_ptr->background.red =
                        (u16)(pow((double)png_ptr->background.red / m, gs) * m + .5);
                    png_ptr->background.green =
                        (u16)(pow((double)png_ptr->background.green / m, gs) * m + .5);
                    png_ptr->background.blue =
                        (u16)(pow((double)png_ptr->background.blue / m, gs) * m + .5);
                } else {
                    png_ptr->background_1.gray =
                        (u16)(pow((double)png_ptr->background.gray / m, g) * m + .5);
                    png_ptr->background.gray =
                        (u16)(pow((double)png_ptr->background.gray / m, gs) * m + .5);
                }
            }
        } else if (color_type == 3) {
            // gamma without background
            png_color* palette = png_ptr->palette;
            int num_palette = png_ptr->num_palette;
            int i;

            for (i = 0; i < num_palette; i++) {
                palette[i].red = png_ptr->gamma_table[palette[i].red];
                palette[i].green = png_ptr->gamma_table[palette[i].green];
                palette[i].blue = png_ptr->gamma_table[palette[i].blue];
            }
        }
    } else if ((png_ptr->transformations & PNG_BACKGROUND) && color_type == 3) {
        png_color back;
        png_color* palette = png_ptr->palette;
        int istop = (int)png_ptr->num_trans;
        int i;

        back.red = (u8)png_ptr->background.red;
        back.green = (u8)png_ptr->background.green;
        back.blue = (u8)png_ptr->background.blue;

        for (i = 0; i < istop; i++) {
            if (png_ptr->trans[i] == 0) {
                __memcpy(&palette[i], &back, sizeof(png_color));
            } else if (png_ptr->trans[i] != 0xff) {
                png_composite(palette[i].red, palette[i].red, png_ptr->trans[i], back.red);
                png_composite(palette[i].green, palette[i].green, png_ptr->trans[i], back.green);
                png_composite(palette[i].blue, palette[i].blue, png_ptr->trans[i], back.blue);
            }
        }
    }

    if ((png_ptr->transformations & PNG_SHIFT) && color_type == 3) {
        u16 i;
        u16 num_palette = png_ptr->num_palette;
        int sr = 8 - png_ptr->sig_red;
        int sg = 8 - png_ptr->sig_green;
        int sb = 8 - png_ptr->sig_blue;

        if (sr < 0 || sr > 8) sr = 0;
        if (sg < 0 || sg > 8) sg = 0;
        if (sb < 0 || sb > 8) sb = 0;
        for (i = 0; i < num_palette; i++) {
            png_ptr->palette[i].red >>= sr;
            png_ptr->palette[i].green >>= sg;
            png_ptr->palette[i].blue >>= sb;
        }
    }
}

}  // extern "C"
