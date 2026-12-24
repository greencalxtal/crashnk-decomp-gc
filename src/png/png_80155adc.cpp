// DOL unit .text 0x80155ADC..0x80155D4C: libpng 1.0.8 pngrtran.c
// png_read_transform_info.
#include "png/png_priv.h"

extern "C" void* __memcpy(void*, const void*, unsigned long);  // mwcc intrinsic

// Modifies the info structure to reflect the transformations.
void fn_80155ADC(png_structp png, png_infop info) {
    if (png->transformations & PNG_EXPAND) {
        if (info->color_type == PNG_COLOR_TYPE_PALETTE) {
            if (png->num_trans) {
                info->color_type = PNG_COLOR_TYPE_RGB_ALPHA;
            } else {
                info->color_type = PNG_COLOR_TYPE_RGB;
            }
            info->bit_depth = 8;
            info->num_trans = 0;
        } else {
            if (png->num_trans) {
                info->color_type |= PNG_COLOR_MASK_ALPHA;
            }
            if (info->bit_depth < 8) {
                info->bit_depth = 8;
            }
            info->num_trans = 0;
        }
    }

    if (png->transformations & PNG_BACKGROUND) {
        info->color_type &= ~PNG_COLOR_MASK_ALPHA;
        info->num_trans = 0;
        __memcpy(&info->background, &png->background, sizeof(png_color_16));
    }

    if (png->transformations & PNG_GAMMA) {
        info->gamma = png->gamma;
        info->int_gamma = png->int_gamma;
    }

    if ((png->transformations & PNG_16_TO_8) && (info->bit_depth == 16)) {
        info->bit_depth = 8;
    }

    if (png->transformations & PNG_DITHER) {
        if (((info->color_type == PNG_COLOR_TYPE_RGB) || (info->color_type == PNG_COLOR_TYPE_RGB_ALPHA)) &&
            png->palette_lookup && info->bit_depth == 8) {
            info->color_type = PNG_COLOR_TYPE_PALETTE;
        }
    }

    if ((png->transformations & PNG_PACK) && (info->bit_depth < 8)) {
        info->bit_depth = 8;
    }

    if (png->transformations & PNG_GRAY_TO_RGB) {
        info->color_type |= PNG_COLOR_MASK_COLOR;
    }

    if (png->transformations & PNG_RGB_TO_GRAY) {
        info->color_type &= ~PNG_COLOR_MASK_COLOR;
    }

    if (info->color_type == PNG_COLOR_TYPE_PALETTE) {
        info->channels = 1;
    } else if (info->color_type & PNG_COLOR_MASK_COLOR) {
        info->channels = 3;
    } else {
        info->channels = 1;
    }

    if (png->transformations & PNG_STRIP_ALPHA) {
        info->color_type &= ~PNG_COLOR_MASK_ALPHA;
    }

    if (info->color_type & PNG_COLOR_MASK_ALPHA) {
        info->channels++;
    }

    if ((png->transformations & PNG_FILLER) &&
        ((info->color_type == PNG_COLOR_TYPE_RGB) || (info->color_type == PNG_COLOR_TYPE_GRAY))) {
        info->channels++;
    }

    if (png->transformations & PNG_USER_TRANSFORM) {
        if (info->bit_depth < png->user_transform_depth) {
            info->bit_depth = png->user_transform_depth;
        }
        if (info->channels < png->user_transform_channels) {
            info->channels = png->user_transform_channels;
        }
    }

    info->pixel_depth = (u8)(info->channels * info->bit_depth);
    info->rowbytes = ((info->width * info->pixel_depth + 7) >> 3);
}
