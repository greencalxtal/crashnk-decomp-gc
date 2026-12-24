// DOL unit .text 0x801530D0..0x80153338: libpng 1.0.8 pngget.c (the getters the
// game uses).
#include "png/png_priv.h"

#define PNG_MAX_UINT ((u32)0x7FFFFFFF)

extern "C" {

// png_get_valid
u32 fn_801530D0(png_structp png, png_infop info, u32 flag) {
    if (png != 0 && info != 0) {
        return info->valid & flag;
    }
    return 0;
}

// png_get_rowbytes
u32 fn_801530F4(png_structp png, png_infop info) {
    if (png != 0 && info != 0) {
        return info->rowbytes;
    }
    return 0;
}

u32 png_get_IHDR(png_structp png, png_infop info, u32* width, u32* height, int* bit_depth, int* color_type,
                 int* interlace_type, int* compression_type, int* filter_type) {
    if (png != 0 && info != 0 && width != 0 && height != 0 && bit_depth != 0 && color_type != 0) {
        int pixel_depth, channels;
        u32 rowbytes_per_pixel;

        *width = info->width;
        *height = info->height;
        *bit_depth = info->bit_depth;
        *color_type = info->color_type;
        if (compression_type != 0) {
            *compression_type = info->compression_type;
        }
        if (filter_type != 0) {
            *filter_type = info->filter_type;
        }
        if (interlace_type != 0) {
            *interlace_type = info->interlace_type;
        }

        // check for potential overflow of rowbytes
        if (*color_type == PNG_COLOR_TYPE_PALETTE) {
            channels = 1;
        } else if (*color_type & PNG_COLOR_MASK_COLOR) {
            channels = 3;
        } else {
            channels = 1;
        }
        if (*color_type & PNG_COLOR_MASK_ALPHA) {
            channels++;
        }
        pixel_depth = *bit_depth * channels;
        rowbytes_per_pixel = (pixel_depth + 7) >> 3;
        if (*width > PNG_MAX_UINT / rowbytes_per_pixel) {
            png_warning(png, "Width too large for libpng to process image data.");
        }
        return 1;
    }
    return 0;
}

// png_get_PLTE
u32 fn_80153228(png_structp png, png_infop info, png_color** palette, int* num_palette) {
    if (png != 0 && info != 0 && (info->valid & PNG_INFO_PLTE) && palette != 0) {
        *palette = info->palette;
        *num_palette = info->num_palette;
        return PNG_INFO_PLTE;
    }
    return 0;
}

// png_get_sBIT
u32 fn_8015326C(png_structp png, png_infop info, png_color_8** sig_bit) {
    if (png != 0 && info != 0 && (info->valid & PNG_INFO_sBIT) && sig_bit != 0) {
        *sig_bit = &info->sig_bit;
        return PNG_INFO_sBIT;
    }
    return 0;
}

// png_get_tRNS
u32 fn_801532A8(png_structp png, png_infop info, u8** trans, int* num_trans, png_color_16** trans_values) {
    u32 retval = 0;

    if (png != 0 && info != 0 && (info->valid & PNG_INFO_tRNS)) {
        if (info->color_type == PNG_COLOR_TYPE_PALETTE) {
            if (trans != 0) {
                *trans = info->trans;
                retval |= PNG_INFO_tRNS;
            }
            if (trans_values != 0) {
                *trans_values = &info->trans_values;
            }
        } else {
            if (trans_values != 0) {
                *trans_values = &info->trans_values;
                retval |= PNG_INFO_tRNS;
            }
            if (trans != 0) {
                *trans = 0;
            }
        }
        if (num_trans != 0) {
            *num_trans = info->num_trans;
            retval |= PNG_INFO_tRNS;
        }
    }
    return retval;
}

}  // extern "C"
