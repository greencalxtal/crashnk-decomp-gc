// DOL unit .text 0x8015FCD4..0x80161AAC: libpng 1.0.8, png_read_start_row
// (pngrutil.c), the png_set_* functions (pngset.c), png_set_packing and the
// png_do_* row transforms (pngtrans.c).
#include "png/png_priv.h"

// png_struct / png_info fields the header keeps in pad arrays
#define PNG_FIELD(p, type, off) (*(type*)((u8*)(p) + (off)))
#define PNG_WIDTH(p)    PNG_FIELD(p, u32, 0x88)
#define PNG_HEIGHT(p)   PNG_FIELD(p, u32, 0x8C)
#define PNG_NUM_ROWS(p) PNG_FIELD(p, u32, 0x90)

struct png_time {
    u16 year;
    u8 month, day, hour, minute, second;
};

extern "C" {
char* strcpy(char*, const char*);
unsigned long strlen(const char*);
void fn_80154B64(png_structp png);  // png_init_read_transformations

extern int lbl_80221894[];  // png_pass_start
extern int lbl_802218B0[];  // png_pass_inc
extern int lbl_802218CC[];  // png_pass_ystart
extern int lbl_802218E8[];  // png_pass_yinc
extern const u8 lbl_80222C28[];  // onebpp/twobpp/fourbpp swap tables, 0x100 each

void png_read_start_row(png_structp png) {
    int max_pixel_depth;
    u32 row_bytes;

    png->zstream.avail_in = 0;
    fn_80154B64(png);
    if (png->interlaced) {
        if (!(png->transformations & 0x2)) {
            PNG_NUM_ROWS(png) = (PNG_HEIGHT(png) + lbl_802218E8[0] - 1 - lbl_802218CC[0]) / (u32)lbl_802218E8[0];
        } else {
            PNG_NUM_ROWS(png) = PNG_HEIGHT(png);
        }
        png->iwidth = (PNG_WIDTH(png) + lbl_802218B0[png->pass] - 1 - lbl_80221894[png->pass]) /
                      (u32)lbl_802218B0[png->pass];
        row_bytes = ((png->iwidth * png->pixel_depth + 7) >> 3) + 1;
        png->irowbytes = row_bytes;
        if (png->irowbytes != row_bytes) {
            png_error(png, "Rowbytes overflow in png_read_start_row");
        }
    } else {
        PNG_NUM_ROWS(png) = PNG_HEIGHT(png);
        png->iwidth = PNG_WIDTH(png);
        png->irowbytes = png->rowbytes + 1;
    }

    max_pixel_depth = png->pixel_depth;
    if ((png->transformations & PNG_PACK) && png->bit_depth < 8) {
        max_pixel_depth = 8;
    }
    if (png->transformations & PNG_EXPAND) {
        if (png->color_type == PNG_COLOR_TYPE_PALETTE) {
            if (png->num_trans) {
                max_pixel_depth = 32;
            } else {
                max_pixel_depth = 24;
            }
        } else if (png->color_type == PNG_COLOR_TYPE_GRAY) {
            if (max_pixel_depth < 8) {
                max_pixel_depth = 8;
            }
            if (png->num_trans) {
                max_pixel_depth *= 2;
            }
        } else if (png->color_type == PNG_COLOR_TYPE_RGB) {
            if (png->num_trans) {
                max_pixel_depth *= 4;
                max_pixel_depth /= 3;
            }
        }
    }
    if (png->transformations & PNG_FILLER) {
        if (png->color_type == PNG_COLOR_TYPE_PALETTE) {
            max_pixel_depth = 32;
        } else if (png->color_type == PNG_COLOR_TYPE_GRAY) {
            if (max_pixel_depth <= 8) {
                max_pixel_depth = 16;
            } else {
                max_pixel_depth = 32;
            }
        } else if (png->color_type == PNG_COLOR_TYPE_RGB) {
            if (max_pixel_depth <= 32) {
                max_pixel_depth = 32;
            } else {
                max_pixel_depth = 64;
            }
        }
    }
    if (png->transformations & PNG_GRAY_TO_RGB) {
        if ((png->num_trans && (png->transformations & PNG_EXPAND)) || (png->transformations & PNG_FILLER) ||
            png->color_type == PNG_COLOR_MASK_ALPHA) {
            if (max_pixel_depth <= 16) {
                max_pixel_depth = 32;
            } else {
                max_pixel_depth = 64;
            }
        } else {
            if (max_pixel_depth <= 8) {
                if (png->color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
                    max_pixel_depth = 32;
                } else {
                    max_pixel_depth = 24;
                }
            } else if (png->color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
                max_pixel_depth = 64;
            } else {
                max_pixel_depth = 48;
            }
        }
    }
    if (png->transformations & PNG_USER_TRANSFORM) {
        int user_pixel_depth = png->user_transform_depth * png->user_transform_channels;
        if (user_pixel_depth > max_pixel_depth) {
            max_pixel_depth = user_pixel_depth;
        }
    }

    row_bytes = (PNG_WIDTH(png) + 7) & ~7;
    row_bytes = ((row_bytes * max_pixel_depth + 7) >> 3) + 1 + ((max_pixel_depth + 7) >> 3);
    png->row_buf = (u8*)fn_8015342C(png, row_bytes);
    png->prev_row = (u8*)fn_8015342C(png, png->rowbytes + 1);
    png_memset_check(png, png->prev_row, 0, png->rowbytes + 1);
    png->flags |= PNG_FLAG_ROW_INIT;
}

// png_set_bKGD
void fn_8015FFF0(png_structp png, png_infop info, png_color_16* background) {
    if (png == 0 || info == 0) {
        return;
    }
    memcpy(&info->background, background, sizeof(png_color_16));
    info->valid |= 0x20;
}

// png_set_cHRM
void fn_80160048(png_structp png, png_infop info, double white_x, double white_y, double red_x, double red_y,
                 double green_x, double green_y, double blue_x, double blue_y) {
    if (png == 0 || info == 0) {
        return;
    }
    PNG_FIELD(info, float, 0x80) = (float)white_x;
    PNG_FIELD(info, float, 0x84) = (float)white_y;
    PNG_FIELD(info, float, 0x88) = (float)red_x;
    PNG_FIELD(info, float, 0x8C) = (float)red_y;
    PNG_FIELD(info, float, 0x90) = (float)green_x;
    PNG_FIELD(info, float, 0x94) = (float)green_y;
    PNG_FIELD(info, float, 0x98) = (float)blue_x;
    PNG_FIELD(info, float, 0x9C) = (float)blue_y;
    PNG_FIELD(info, s32, 0xF0) = (s32)(white_x * 100000. + 0.5);
    PNG_FIELD(info, s32, 0xF4) = (s32)(white_y * 100000. + 0.5);
    PNG_FIELD(info, s32, 0xF8) = (s32)(red_x * 100000. + 0.5);
    PNG_FIELD(info, s32, 0xFC) = (s32)(red_y * 100000. + 0.5);
    PNG_FIELD(info, s32, 0x100) = (s32)(green_x * 100000. + 0.5);
    PNG_FIELD(info, s32, 0x104) = (s32)(green_y * 100000. + 0.5);
    PNG_FIELD(info, s32, 0x108) = (s32)(blue_x * 100000. + 0.5);
    PNG_FIELD(info, s32, 0x10C) = (s32)(blue_y * 100000. + 0.5);
    info->valid |= 0x4;
}

// png_set_cHRM_fixed
void fn_8016015C(png_structp png, png_infop info, s32 white_x, s32 white_y, s32 red_x, s32 red_y, s32 green_x,
                 s32 green_y, s32 blue_x, s32 blue_y) {
    if (png == 0 || info == 0) {
        return;
    }
    PNG_FIELD(info, s32, 0xF0) = white_x;
    PNG_FIELD(info, s32, 0xF4) = white_y;
    PNG_FIELD(info, s32, 0xF8) = red_x;
    PNG_FIELD(info, s32, 0xFC) = red_y;
    PNG_FIELD(info, s32, 0x100) = green_x;
    PNG_FIELD(info, s32, 0x104) = green_y;
    PNG_FIELD(info, s32, 0x108) = blue_x;
    PNG_FIELD(info, s32, 0x10C) = blue_y;
    PNG_FIELD(info, float, 0x80) = (float)(white_x / 100000.);
    PNG_FIELD(info, float, 0x84) = (float)(white_y / 100000.);
    PNG_FIELD(info, float, 0x88) = (float)(red_x / 100000.);
    PNG_FIELD(info, float, 0x8C) = (float)(red_y / 100000.);
    PNG_FIELD(info, float, 0x90) = (float)(green_x / 100000.);
    PNG_FIELD(info, float, 0x94) = (float)(green_y / 100000.);
    PNG_FIELD(info, float, 0x98) = (float)(blue_x / 100000.);
    PNG_FIELD(info, float, 0x9C) = (float)(blue_y / 100000.);
    info->valid |= 0x4;
}

// png_set_gAMA
void fn_801602DC(png_structp png, png_infop info, double file_gamma) {
    if (png == 0 || info == 0) {
        return;
    }
    info->gamma = (float)file_gamma;
    info->int_gamma = (s32)(file_gamma * 100000. + 0.5);
    info->valid |= PNG_INFO_gAMA;
}

// png_set_gAMA_fixed
void fn_8016032C(png_structp png, png_infop info, s32 int_gamma) {
    if (png == 0 || info == 0) {
        return;
    }
    info->gamma = (float)(int_gamma / 100000.);
    info->int_gamma = int_gamma;
    info->valid |= PNG_INFO_gAMA;
}

// png_set_hIST
void fn_80160388(png_structp png, png_infop info, u16* hist) {
    if (png == 0 || info == 0) {
        return;
    }
    info->hist = hist;
    info->valid |= PNG_INFO_hIST;
}

void png_set_IHDR(png_structp png, png_infop info, u32 width, u32 height, int bit_depth, int color_type,
                  int interlace_type, int compression_type, int filter_type) {
    if (png == 0 || info == 0) {
        return;
    }
    info->width = width;
    info->height = height;
    info->bit_depth = (u8)bit_depth;
    info->color_type = (u8)color_type;
    info->compression_type = (u8)compression_type;
    info->filter_type = (u8)filter_type;
    info->interlace_type = (u8)interlace_type;
    if (info->color_type == PNG_COLOR_TYPE_PALETTE) {
        info->channels = 1;
    } else if (info->color_type & PNG_COLOR_MASK_COLOR) {
        info->channels = 3;
    } else {
        info->channels = 1;
    }
    if (info->color_type & PNG_COLOR_MASK_ALPHA) {
        info->channels++;
    }
    info->pixel_depth = (u8)(info->channels * info->bit_depth);
    if (width > 0x7FFFFFFFu / (u32)((info->pixel_depth + 7) >> 3)) {
        png_warning(png, "Width too large to process image data; rowbytes will overflow.");
        info->rowbytes = 0;
    } else {
        info->rowbytes = (info->width * info->pixel_depth + 7) >> 3;
    }
}

// png_set_oFFs
void fn_801604B4(png_structp png, png_infop info, s32 offset_x, s32 offset_y, int unit_type) {
    if (png == 0 || info == 0) {
        return;
    }
    PNG_FIELD(info, s32, 0x64) = offset_x;
    PNG_FIELD(info, s32, 0x68) = offset_y;
    PNG_FIELD(info, u8, 0x6C) = (u8)unit_type;
    info->valid |= 0x100;
}

// png_set_pCAL
void fn_801604E4(png_structp png, png_infop info, char* purpose, s32 X0, s32 X1, int type, int nparams,
                 char* units, char** params) {
    u32 length;
    int i;

    if (png == 0 || info == 0) {
        return;
    }
    length = strlen(purpose) + 1;
    info->pcal_purpose = (char*)fn_8015342C(png, length);
    memcpy(info->pcal_purpose, purpose, length);
    info->pcal_X0 = X0;
    info->pcal_X1 = X1;
    info->pcal_type = (u8)type;
    info->pcal_nparams = (u8)nparams;
    length = strlen(units) + 1;
    info->pcal_units = (char*)fn_8015342C(png, length);
    memcpy(info->pcal_units, units, length);
    info->pcal_params = (char**)fn_8015342C(png, (nparams + 1) * sizeof(char*));
    info->pcal_params[nparams] = 0;
    for (i = 0; i < nparams; i++) {
        length = strlen(params[i]) + 1;
        info->pcal_params[i] = (char*)fn_8015342C(png, length);
        memcpy(info->pcal_params[i], params[i], length);
    }
    info->valid |= PNG_INFO_pCAL;
    info->free_me |= PNG_FREE_PCAL;
}

// png_set_sCAL
void fn_8016063C(png_structp png, png_infop info, int unit, double width, double height) {
    if (png == 0 || info == 0) {
        return;
    }
    PNG_FIELD(info, u8, 0xCC) = (u8)unit;
    PNG_FIELD(info, double, 0xD0) = width;
    PNG_FIELD(info, double, 0xD8) = height;
    info->valid |= PNG_INFO_sCAL;
}

// png_set_pHYs
void fn_8016066C(png_structp png, png_infop info, u32 res_x, u32 res_y, int unit_type) {
    if (png == 0 || info == 0) {
        return;
    }
    PNG_FIELD(info, u32, 0x70) = res_x;
    PNG_FIELD(info, u32, 0x74) = res_y;
    PNG_FIELD(info, u8, 0x78) = (u8)unit_type;
    info->valid |= 0x80;
}

// png_set_PLTE
void fn_8016069C(png_structp png, png_infop info, png_color* palette, int num_palette) {
    if (png == 0 || info == 0) {
        return;
    }
    info->palette = palette;
    info->num_palette = (u16)num_palette;
    info->valid |= PNG_INFO_PLTE;
}

// png_set_sBIT
void fn_801606C8(png_structp png, png_infop info, png_color_8* sig_bit) {
    if (png == 0 || info == 0) {
        return;
    }
    memcpy(&info->sig_bit, sig_bit, sizeof(png_color_8));
    info->valid |= PNG_INFO_sBIT;
}

// png_set_sRGB
void fn_80160720(png_structp png, png_infop info, int intent) {
    if (png == 0 || info == 0) {
        return;
    }
    info->srgb_intent = (u8)intent;
    info->valid |= 0x800;
}

// png_set_sRGB_gAMA_and_cHRM
#pragma dont_inline on
void fn_80160748(png_structp png, png_infop info, int intent) {
    float file_gamma = 0.45455f;
    float white_x = 0.3127f, white_y = 0.329f, red_x = 0.64f, red_y = 0.33f;
    float green_x = 0.3f, green_y = 0.6f, blue_x = 0.15f, blue_y = 0.06f;

    if (png == 0 || info == 0) {
        return;
    }
    fn_80160720(png, info, intent);
    fn_801602DC(png, info, file_gamma);
    fn_8016032C(png, info, 45455);
    fn_8016015C(png, info, 31270, 32900, 64000, 33000, 30000, 60000, 15000, 6000);
    fn_80160048(png, info, white_x, white_y, red_x, red_y, green_x, green_y, blue_x, blue_y);
}
#pragma dont_inline reset

void png_set_text(png_structp png, png_infop info, png_text* text_ptr, int num_text) {
    int i;

    if (png == 0 || info == 0 || num_text == 0) {
        return;
    }
    if (info->num_text + num_text > info->max_text) {
        if (info->text != 0) {
            png_text* old_text;
            int old_max = info->max_text;
            info->max_text = info->num_text + num_text + 8;
            old_text = info->text;
            info->text = (png_text*)fn_8015342C(png, info->max_text * sizeof(png_text));
            memcpy(info->text, old_text, old_max * sizeof(png_text));
            fn_801534D0(png, old_text);
        } else {
            info->max_text = num_text + 8;
            info->num_text = 0;
            info->text = (png_text*)fn_8015342C(png, info->max_text * sizeof(png_text));
            info->free_me |= PNG_FREE_TEXT;
        }
    }
    for (i = 0; i < num_text; i++) {
        u32 text_length, key_len;
        png_text* textp = &info->text[info->num_text];

        if (text_ptr[i].key == 0) {
            continue;
        }
        key_len = strlen(text_ptr[i].key);
        if (text_ptr[i].compression > 0) {
            png_warning(png, "iTXt chunk not supported.");
            continue;
        }
        if (text_ptr[i].text == 0 || text_ptr[i].text[0] == '\0') {
            text_length = 0;
            textp->compression = -1;
        } else {
            text_length = strlen(text_ptr[i].text);
            textp->compression = text_ptr[i].compression;
        }
        textp->key = (char*)fn_8015342C(png, key_len + text_length + 4);
        memcpy(textp->key, text_ptr[i].key, key_len);
        textp->key[key_len] = '\0';
        textp->text = textp->key + key_len + 1;
        if (text_length) {
            memcpy(textp->text, text_ptr[i].text, text_length);
        }
        textp->text[text_length] = '\0';
        textp->text_length = text_length;
        info->text[info->num_text] = *textp;
        info->num_text++;
    }
}

// png_set_tIME
void fn_80160A30(png_structp png, png_infop info, png_time* mod_time) {
    if (png == 0 || info == 0 || (png->mode & 0x200)) {
        return;
    }
    memcpy(info->mod_time, mod_time, sizeof(png_time));
    info->valid |= 0x200;
}

// png_set_tRNS
void fn_80160A94(png_structp png, png_infop info, u8* trans, int num_trans, png_color_16* trans_values) {
    if (png == 0 || info == 0) {
        return;
    }
    if (trans != 0) {
        info->trans = trans;
    }
    if (trans_values != 0) {
        memcpy(&info->trans_values, trans_values, sizeof(png_color_16));
        if (num_trans == 0) {
            num_trans = 1;
        }
    }
    info->num_trans = (u16)num_trans;
    info->valid |= PNG_INFO_tRNS;
}

// png_set_sPLT (retail sizes the colour entries with sizeof(png_sPLT_t))
void fn_80160B1C(png_structp png, png_infop info, png_sPLT_t* entries, int nentries) {
    png_sPLT_t* np;
    int i;

    np = (png_sPLT_t*)fn_8015342C(png, (info->splt_palettes_num + nentries) * sizeof(png_sPLT_t));
    memcpy(np, info->splt_palettes, info->splt_palettes_num * sizeof(png_sPLT_t));
    fn_801534D0(png, info->splt_palettes);
    info->splt_palettes = 0;
    for (i = 0; i < nentries; i++) {
        png_sPLT_t* to = np + info->splt_palettes_num + i;
        png_sPLT_t* from = entries + i;

        to->name = (char*)fn_8015342C(png, strlen(from->name) + 1);
        strcpy(to->name, from->name);
        to->entries = fn_8015342C(png, from->nentries * sizeof(png_sPLT_t));
        memcpy(to->entries, from->entries, from->nentries * sizeof(png_sPLT_t));
        to->nentries = from->nentries;
        to->depth = from->depth;
    }
    info->splt_palettes = np;
    info->splt_palettes_num += nentries;
    info->valid |= PNG_INFO_sPLT;
    info->free_me |= PNG_FREE_SPLT;
}

// png_set_unknown_chunks
void fn_80160C48(png_structp png, png_infop info, png_unknown_chunk* unknowns, int num_unknowns) {
    png_unknown_chunk* np;
    int i;

    if (png == 0 || info == 0 || num_unknowns == 0) {
        return;
    }
    np = (png_unknown_chunk*)fn_8015342C(png,
                                         (info->unknown_chunks_num + num_unknowns) * sizeof(png_unknown_chunk));
    memcpy(np, info->unknown_chunks, info->unknown_chunks_num * sizeof(png_unknown_chunk));
    fn_801534D0(png, info->unknown_chunks);
    info->unknown_chunks = 0;
    for (i = 0; i < num_unknowns; i++) {
        png_unknown_chunk* to = np + info->unknown_chunks_num + i;
        png_unknown_chunk* from = unknowns + i;

        strcpy((char*)to->name, (char*)from->name);
        to->data = (u8*)fn_8015342C(png, from->size);
        memcpy(to->data, from->data, from->size);
        to->size = from->size;
        to->location = (u8)png->mode;
    }
    info->unknown_chunks = np;
    info->unknown_chunks_num += num_unknowns;
    info->free_me |= PNG_FREE_UNKN;
}

// png_set_packing
void fn_80160D5C(png_structp png) {
    if (png->bit_depth < 8) {
        png->transformations |= PNG_PACK;
        png->usr_bit_depth = 8;
    }
}

// png_do_invert
void fn_80160D80(png_row_info* row_info, u8* row) {
    if (row_info->bit_depth == 1 && row_info->color_type == PNG_COLOR_TYPE_GRAY) {
        u8* rp = row;
        u32 i;
        u32 istop = row_info->rowbytes;
        for (i = 0; i < istop; i++) {
            *rp = (u8)(~*rp);
            rp++;
        }
    }
}

// png_do_swap
void fn_80160E5C(png_row_info* row_info, u8* row) {
    if (row_info->bit_depth == 16) {
        u8* rp = row;
        u32 istop = row_info->width * row_info->channels;
        u32 i;
        for (i = 0; i < istop; i++, rp += 2) {
            u8 t = *rp;
            *rp = *(rp + 1);
            *(rp + 1) = t;
        }
    }
}

// png_do_packswap
void fn_80160F3C(png_row_info* row_info, u8* row) {
    const u8* table = lbl_80222C28;

    if (row_info->bit_depth < 8) {
        u8* rp;
        u8* end = row + row_info->rowbytes;

        if (row_info->bit_depth == 1) {
            table += 0;
        } else if (row_info->bit_depth == 2) {
            table += 0x100;
        } else if (row_info->bit_depth == 4) {
            table += 0x200;
        } else {
            return;
        }
        for (rp = row; rp < end; rp++) {
            *rp = table[*rp];
        }
    }
}

// png_do_strip_filler
void fn_80161030(png_row_info* row_info, u8* row, u32 flags) {
    u8* sp = row;
    u8* dp = row;
    u32 row_width = row_info->width;
    u32 i;

    if (row_info->channels == 4) {
        if (row_info->bit_depth == 8) {
            if (flags & 0x80) {  // filler after the colour samples
                dp += 3;
                sp += 4;
                for (i = 1; i < row_width; i++) {
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    sp++;
                }
            } else {
                for (i = 0; i < row_width; i++) {
                    sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                }
            }
            row_info->pixel_depth = 24;
            row_info->rowbytes = row_width * 3;
        } else {
            if (flags & 0x80) {
                sp += 8;
                dp += 6;
                for (i = 1; i < row_width; i++) {
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    sp += 2;
                }
            } else {
                for (i = 0; i < row_width; i++) {
                    sp += 2;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                }
            }
            row_info->pixel_depth = 48;
            row_info->rowbytes = row_width * 6;
        }
        row_info->channels = 3;
        row_info->color_type &= ~PNG_COLOR_MASK_ALPHA;
    } else if (row_info->channels == 2) {
        if (row_info->bit_depth == 8) {
            if (flags & 0x80) {
                for (i = 0; i < row_width; i++) {
                    *dp++ = *sp++;
                    sp++;
                }
            } else {
                for (i = 0; i < row_width; i++) {
                    sp++;
                    *dp++ = *sp++;
                }
            }
            row_info->pixel_depth = 8;
            row_info->rowbytes = row_width;
        } else {
            if (flags & 0x80) {
                sp += 4;
                dp += 2;
                for (i = 1; i < row_width; i++) {
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                    sp += 2;
                }
            } else {
                for (i = 0; i < row_width; i++) {
                    sp += 2;
                    *dp++ = *sp++;
                    *dp++ = *sp++;
                }
            }
            row_info->pixel_depth = 16;
            row_info->rowbytes = row_width * 2;
        }
        row_info->channels = 1;
        row_info->color_type &= ~PNG_COLOR_MASK_ALPHA;
    }
}
}
