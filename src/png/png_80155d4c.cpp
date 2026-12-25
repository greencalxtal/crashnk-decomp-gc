// DOL unit .text 0x80155D4C: libpng 1.0.8 pngrtran.c, png_do_read_transformations.
#include "png/png_priv.h"

// png_struct fields without a named slot in png_priv.h
#define PNG_FILLER_VALUE(p) (*(u16*)((u8*)(p) + 0xEE))
#define PNG_BACKGROUND_1(p) (*(png_color_16*)((u8*)(p) + 0x102))
#define PNG_GAMMA_SHIFT(p)  (*(int*)((u8*)(p) + 0x118))
#define PNG_GAMMA_TABLE(p)  (*(u8**)((u8*)(p) + 0x124))
#define PNG_GAMMA_FROM_1(p) (*(u8**)((u8*)(p) + 0x128))
#define PNG_GAMMA_TO_1(p)   (*(u8**)((u8*)(p) + 0x12C))
#define PNG_GAMMA_16(p)     (*(u16***)((u8*)(p) + 0x130))
#define PNG_GAMMA_16_FROM_1(p) (*(u16***)((u8*)(p) + 0x134))
#define PNG_GAMMA_16_TO_1(p)   (*(u16***)((u8*)(p) + 0x138))
#define PNG_SHIFT(p)        (*(png_color_8*)((u8*)(p) + 0x141))
#define PNG_TRANS(p)        (*(u8**)((u8*)(p) + 0x148))
#define PNG_TRANS_VALUES(p) (*(png_color_16*)((u8*)(p) + 0x14C))
#define PNG_DITHER_INDEX(p) (*(u8**)((u8*)(p) + 0x164))
#define PNG_RGB_TO_GRAY_STATUS(p) (*(u8*)((u8*)(p) + 0x1A8))

extern "C" {
int sprintf(char*, const char*, ...);
void fn_80156194(png_row_info* row_info, u8* row);
void fn_80156308(png_row_info* row_info, u8* row, png_color_8* sig_bits);
void fn_80156AF8(png_row_info* row_info, u8* row);
void fn_80156BC0(png_row_info* row_info, u8* row);
void fn_80157270(png_row_info* row_info, u8* row);
void fn_80157704(png_row_info* row_info, u8* row, u32 filler, u32 flags);
void fn_80158380(png_row_info* row_info, u8* row);                       // png_do_gray_to_rgb
int fn_80158B94(png_structp png, png_row_info* row_info, u8* row);       // png_do_rgb_to_gray
void fn_801591C8(png_row_info* row_info, u8* row, png_color_16* trans_values,
                 png_color_16* background, png_color_16* background_1, u8* gamma_table,
                 u8* gamma_from_1, u8* gamma_to_1, u16** gamma_16, u16** gamma_16_from_1,
                 u16** gamma_16_to_1, int gamma_shift);                  // png_do_background
void fn_8015A2EC(png_row_info* row_info, u8* row, u8* gamma_table, u16** gamma_16_table,
                 int gamma_shift);                                       // png_do_gamma
void fn_8015AE44(png_row_info* row_info, u8* row, png_color* palette, u8* trans,
                 int num_trans);                                         // png_do_expand_palette
void fn_8015B324(png_row_info* row_info, u8* row, png_color_16* trans_value);  // png_do_expand
void fn_8015B7D8(png_row_info* row_info, u8* row, u8* palette_lookup, u8* dither_lookup);  // png_do_dither
void fn_80160D80(png_row_info* row_info, u8* row);                       // png_do_invert
void fn_80160E5C(png_row_info* row_info, u8* row);                       // png_do_swap
void fn_80160F3C(png_row_info* row_info, u8* row);                       // png_do_packswap
void fn_80161030(png_row_info* row_info, u8* row, u32 flags);            // png_do_strip_filler
void fn_80161AAC(png_row_info* row_info, u8* row);                       // png_do_bgr

// png_do_read_transformations
void fn_80155D4C(png_structp png) {
    if (png->row_buf == 0) {
        char msg[50];
        sprintf(msg, "NULL row buffer for row %ld, pass %d", png->row_number, png->pass);
        png_error(png, msg);
    }
    if (png->transformations & PNG_EXPAND) {
        if (png->row_info.color_type == PNG_COLOR_TYPE_PALETTE) {
            fn_8015AE44(&png->row_info, png->row_buf + 1, png->palette, PNG_TRANS(png), png->num_trans);
        } else if (png->num_trans) {
            fn_8015B324(&png->row_info, png->row_buf + 1, &PNG_TRANS_VALUES(png));
        } else {
            fn_8015B324(&png->row_info, png->row_buf + 1, 0);
        }
    }
    if (png->transformations & PNG_STRIP_ALPHA) {
        fn_80161030(&png->row_info, png->row_buf + 1, 0x80);  // PNG_FLAG_FILLER_AFTER
    }
    if (png->transformations & PNG_RGB_TO_GRAY) {
        if (fn_80158B94(png, &png->row_info, png->row_buf + 1)) {
            PNG_RGB_TO_GRAY_STATUS(png) = 1;
            if (png->transformations == 0x400000) {  // PNG_RGB_TO_GRAY_WARN
                png_warning(png, "png_do_rgb_to_gray found nongray pixel");
            }
            if (png->transformations == 0x200000) {  // PNG_RGB_TO_GRAY_ERR
                png_error(png, "png_do_rgb_to_gray found nongray pixel");
            }
        }
    }
    if ((png->transformations & PNG_GRAY_TO_RGB) && !(png->mode & 0x800)) {  // PNG_BACKGROUND_IS_GRAY
        fn_80158380(&png->row_info, png->row_buf + 1);
    }
    if ((png->transformations & PNG_BACKGROUND) &&
        (png->num_trans != 0 || (png->color_type & PNG_COLOR_MASK_ALPHA))) {
        fn_801591C8(&png->row_info, png->row_buf + 1, &PNG_TRANS_VALUES(png), &png->background,
                    &PNG_BACKGROUND_1(png), PNG_GAMMA_TABLE(png), PNG_GAMMA_FROM_1(png),
                    PNG_GAMMA_TO_1(png), PNG_GAMMA_16(png), PNG_GAMMA_16_FROM_1(png),
                    PNG_GAMMA_16_TO_1(png), PNG_GAMMA_SHIFT(png));
    }
    if ((png->transformations & PNG_GAMMA) &&
        !((png->transformations & PNG_BACKGROUND) &&
          (png->num_trans != 0 || (png->color_type & PNG_COLOR_MASK_ALPHA))) &&
        png->color_type != PNG_COLOR_TYPE_PALETTE) {
        fn_8015A2EC(&png->row_info, png->row_buf + 1, PNG_GAMMA_TABLE(png), PNG_GAMMA_16(png),
                    PNG_GAMMA_SHIFT(png));
    }
    if (png->transformations & PNG_16_TO_8) {
        fn_80156AF8(&png->row_info, png->row_buf + 1);
    }
    if (png->transformations & PNG_DITHER) {
        fn_8015B7D8(&png->row_info, png->row_buf + 1, png->palette_lookup, PNG_DITHER_INDEX(png));
        if (png->row_info.rowbytes == 0) {
            png_error(png, "png_do_dither returned rowbytes=0");
        }
    }
    if (png->transformations & 0x20) {  // PNG_INVERT_MONO
        fn_80160D80(&png->row_info, png->row_buf + 1);
    }
    if (png->transformations & 0x8) {  // PNG_SHIFT
        fn_80156308(&png->row_info, png->row_buf + 1, &PNG_SHIFT(png));
    }
    if (png->transformations & PNG_PACK) {
        fn_80156194(&png->row_info, png->row_buf + 1);
    }
    if (png->transformations & 0x1) {  // PNG_BGR
        fn_80161AAC(&png->row_info, png->row_buf + 1);
    }
    if (png->transformations & 0x10000) {  // PNG_PACKSWAP
        fn_80160F3C(&png->row_info, png->row_buf + 1);
    }
    if ((png->transformations & PNG_GRAY_TO_RGB) && (png->mode & 0x800)) {
        fn_80158380(&png->row_info, png->row_buf + 1);
    }
    if (png->transformations & PNG_FILLER) {
        fn_80157704(&png->row_info, png->row_buf + 1, PNG_FILLER_VALUE(png), png->flags);
    }
    if (png->transformations & 0x80000) {  // PNG_INVERT_ALPHA
        fn_80157270(&png->row_info, png->row_buf + 1);
    }
    if (png->transformations & 0x20000) {  // PNG_SWAP_ALPHA
        fn_80156BC0(&png->row_info, png->row_buf + 1);
    }
    if (png->transformations & 0x10) {  // PNG_SWAP_BYTES
        fn_80160E5C(&png->row_info, png->row_buf + 1);
    }
    if (png->transformations & PNG_USER_TRANSFORM) {
        if (png->read_user_transform_fn != 0) {
            ((void (*)(png_structp, png_row_info*, u8*))png->read_user_transform_fn)(
                png, &png->row_info, png->row_buf + 1);
        }
        if (png->user_transform_depth) {
            png->row_info.bit_depth = png->user_transform_depth;
        }
        if (png->user_transform_channels) {
            png->row_info.channels = png->user_transform_channels;
        }
        png->row_info.pixel_depth = (u8)(png->row_info.bit_depth * png->row_info.channels);
        png->row_info.rowbytes = (png->row_info.width * png->row_info.pixel_depth + 7) / 8;
    }
}
}  // extern "C"
