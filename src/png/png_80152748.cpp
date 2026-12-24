// DOL unit .text 0x80152748..0x80152D74: libpng 1.0.8 png.c, second half
// (png_reset_crc .. png_info_destroy), and the chunk name constants of png.c.
#include "png/png_priv.h"

const u8 lbl_80298068[5] = {'I', 'H', 'D', 'R', '\0'};
const u8 lbl_80298070[5] = {'I', 'D', 'A', 'T', '\0'};
const u8 lbl_80298078[5] = {'I', 'E', 'N', 'D', '\0'};
const u8 lbl_80298080[5] = {'P', 'L', 'T', 'E', '\0'};
const u8 lbl_80298088[5] = {'b', 'K', 'G', 'D', '\0'};
const u8 lbl_80298090[5] = {'c', 'H', 'R', 'M', '\0'};
const u8 lbl_80298098[5] = {'g', 'A', 'M', 'A', '\0'};
const u8 lbl_802980A0[5] = {'h', 'I', 'S', 'T', '\0'};
const u8 lbl_802980A8[5] = {'o', 'F', 'F', 's', '\0'};
const u8 lbl_802980B0[5] = {'p', 'C', 'A', 'L', '\0'};
const u8 lbl_802980B8[5] = {'s', 'C', 'A', 'L', '\0'};
const u8 lbl_802980C0[5] = {'p', 'H', 'Y', 's', '\0'};
const u8 lbl_802980C8[5] = {'s', 'B', 'I', 'T', '\0'};
const u8 lbl_802980D0[5] = {'s', 'P', 'L', 'T', '\0'};
const u8 lbl_802980D8[5] = {'s', 'R', 'G', 'B', '\0'};
const u8 lbl_802980E0[5] = {'t', 'E', 'X', 't', '\0'};
const u8 lbl_802980E8[5] = {'t', 'I', 'M', 'E', '\0'};
const u8 lbl_802980F0[5] = {'t', 'R', 'N', 'S', '\0'};
const u8 lbl_802980F8[5] = {'z', 'T', 'X', 't', '\0'};

// png_reset_crc
void fn_80152748(png_structp png) {
    png->crc = fn_80162180(0, 0, 0);
}

// png_calculate_crc
void fn_80152784(png_structp png, u8* ptr, u32 length) {
    int need_crc = 1;

    if (png->chunk_name[0] & 0x20) {  // ancillary
        if ((png->flags & PNG_FLAG_CRC_ANCILLARY_MASK) == PNG_FLAG_CRC_ANCILLARY_MASK) {
            need_crc = 0;
        }
    } else {  // critical
        if (png->flags & PNG_FLAG_CRC_CRITICAL_IGNORE) {
            need_crc = 0;
        }
    }

    if (need_crc) {
        png->crc = fn_80162180(png->crc, ptr, length);
    }
}

// png_create_info_struct
png_infop fn_801527F8(png_structp png) {
    png_infop info;

    if (png == 0) {
        return 0;
    }
    if ((info = (png_infop)fn_80153338(PNG_STRUCT_INFO, png->malloc_fn)) != 0) {
        fn_801528B8(info);
    }
    return info;
}

// png_destroy_info_struct
void fn_80152848(png_structp png, png_infop* info_ptr_ptr) {
    png_infop info = 0;

    if (info_ptr_ptr != 0) {
        info = *info_ptr_ptr;
    }
    if (info != 0) {
        fn_80152D08(png, info);
        fn_801533E4(info, png->free_fn);
        *info_ptr_ptr = 0;
    }
}

// png_info_init
void fn_801528B8(png_infop info) {
    memset(info, 0, sizeof(png_info));
}

// png_free_data
void fn_801528E0(png_structp png, png_infop info, u32 mask, int num) {
    if (png == 0 || info == 0) {
        return;
    }

    if ((mask & PNG_FREE_TEXT) & info->free_me) {
        if (num != -1) {
            if (info->text && info->text[num].key) {
                fn_801534D0(png, info->text[num].key);
                info->text[num].key = 0;
            }
        } else {
            int i;
            for (i = 0; i < info->num_text; i++) {
                fn_801528E0(png, info, PNG_FREE_TEXT, i);
            }
            fn_801534D0(png, info->text);
            info->text = 0;
            info->num_text = 0;
        }
    }

    if ((mask & PNG_FREE_TRNS) & info->free_me) {
        fn_801534D0(png, info->trans);
        info->valid &= ~PNG_INFO_tRNS;
        info->trans = 0;
    }

    if ((mask & PNG_FREE_SCAL) & info->free_me) {
        info->valid &= ~PNG_INFO_sCAL;
    }

    if ((mask & PNG_FREE_PCAL) & info->free_me) {
        fn_801534D0(png, info->pcal_purpose);
        fn_801534D0(png, info->pcal_units);
        info->pcal_purpose = 0;
        info->pcal_units = 0;
        if (info->pcal_params != 0) {
            int i;
            for (i = 0; i < (int)info->pcal_nparams; i++) {
                fn_801534D0(png, info->pcal_params[i]);
                info->pcal_params[i] = 0;
            }
            fn_801534D0(png, info->pcal_params);
            info->pcal_params = 0;
        }
        info->valid &= ~PNG_INFO_pCAL;
    }

    if ((mask & PNG_FREE_SPLT) & info->free_me) {
        if (num != -1) {
            if (info->splt_palettes) {
                fn_801534D0(png, info->splt_palettes[num].name);
                fn_801534D0(png, info->splt_palettes[num].entries);
                info->splt_palettes[num].name = 0;
                info->splt_palettes[num].entries = 0;
            }
        } else {
            if (info->splt_palettes_num) {
                int i;
                for (i = 0; i < (int)info->splt_palettes_num; i++) {
                    fn_801528E0(png, info, PNG_FREE_SPLT, i);
                }
                fn_801534D0(png, info->splt_palettes);
                info->splt_palettes = 0;
                info->splt_palettes_num = 0;
            }
            info->valid &= ~PNG_INFO_sPLT;
        }
    }

    if ((mask & PNG_FREE_UNKN) & info->free_me) {
        if (num != -1) {
            if (info->unknown_chunks) {
                fn_801534D0(png, info->unknown_chunks[num].data);
                info->unknown_chunks[num].data = 0;
            }
        } else {
            int i;
            if (info->unknown_chunks_num) {
                for (i = 0; i < (int)info->unknown_chunks_num; i++) {
                    fn_801528E0(png, info, PNG_FREE_UNKN, i);
                }
                fn_801534D0(png, info->unknown_chunks);
                info->unknown_chunks = 0;
                info->unknown_chunks_num = 0;
            }
        }
    }

    if ((mask & PNG_FREE_HIST) & info->free_me) {
        fn_801534D0(png, info->hist);
        info->hist = 0;
        info->valid &= ~PNG_INFO_hIST;
    }

    if ((mask & PNG_FREE_PLTE) & info->free_me) {
        fn_80152728(png, info->palette);
        info->palette = 0;
        info->valid &= ~PNG_INFO_PLTE;
        info->num_palette = 0;
    }

    if ((mask & PNG_FREE_ROWS) & info->free_me) {
        if (info->row_pointers) {
            int row;
            for (row = 0; row < (int)info->height; row++) {
                fn_801534D0(png, info->row_pointers[row]);
                info->row_pointers[row] = 0;
            }
            fn_801534D0(png, info->row_pointers);
            info->row_pointers = 0;
        }
        info->valid &= ~PNG_INFO_IDAT;
    }

    if (num == -1) {
        info->free_me &= ~mask;
    } else {
        info->free_me &= ~(mask & ~PNG_FREE_MUL);
    }
}

// png_info_destroy (retail keeps the png_info_init call)
#pragma dont_inline on
void fn_80152D08(png_structp png, png_infop info) {
    fn_801528E0(png, info, PNG_FREE_ALL, -1);
    if (png->num_chunk_list) {
        fn_801534D0(png, png->chunk_list);
        png->chunk_list = 0;
        png->num_chunk_list = 0;
    }
    fn_801528B8(info);
}
#pragma dont_inline reset
