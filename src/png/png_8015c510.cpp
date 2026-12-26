// DOL unit .text 0x8015C510..0x8015E140: libpng 1.0.8 read side, CRC helpers,
// png_decompress_chunk, the chunk readers IHDR..bKGD and png_handle_IEND.
// Equivalent C, not byte-matched.
#include "png/png_priv.h"

// png_struct / png_info fields without a named slot in png_priv.h
#define PNG_SIG_BIT(p)      (*(png_color_8*)((u8*)(p) + 0x13C))
#define PNG_TRANS(p)        (*(u8**)((u8*)(p) + 0x148))
#define PNG_TRANS_VALUES(p) (*(png_color_16*)((u8*)(p) + 0x14C))
#define PNG_WIDTH(p)        (*(u32*)((u8*)(p) + 0x88))
#define PNG_HEIGHT(p)       (*(u32*)((u8*)(p) + 0x8C))
#define INFO_S32(i, off)    (*(s32*)((u8*)(i) + (off)))

#define PNG_INFO_cHRM 0x0004
#define PNG_INFO_bKGD 0x0020
#define PNG_INFO_sRGB 0x0800

extern "C" {
int fn_8015C648(png_structp png);
u8* fn_8015C6E8(png_structp png, int comp_type, u8* chunkdata, u32 chunklength,
                u32 prefix_length, u32* data_length);
char __files[];                                          // stdio FILE table; stderr is __files + 0xA0
int sprintf(char*, const char*, ...);
int fprintf(void* stream, const char* fmt, ...);
int fn_801643A8(png_zstream*);                           // inflateReset
void png_set_IHDR(png_structp, png_infop, u32 width, u32 height, int bit_depth, int color_type,
                  int interlace, int compression, int filter);
void fn_8016069C(png_structp, png_infop, png_color* palette, int num);   // png_set_PLTE
void fn_801602DC(png_structp, png_infop, double gamma);                  // png_set_gAMA
void fn_8016032C(png_structp, png_infop, u32 int_gamma);                 // png_set_gAMA_fixed
void fn_80160048(png_structp, png_infop, double wx, double wy, double rx, double ry,
                 double gx, double gy, double bx, double by);                // png_set_cHRM
void fn_8016015C(png_structp, png_infop, u32 wx, u32 wy, u32 rx, u32 ry,
                 u32 gx, u32 gy, u32 bx, u32 by);                        // png_set_cHRM_fixed
void fn_80160748(png_structp, png_infop, int intent);                    // png_set_sRGB
void fn_801606C8(png_structp, png_infop, png_color_8* sig_bit);          // png_set_sBIT
void fn_80160B1C(png_structp, png_infop, png_sPLT_t*, int nentries);     // png_set_sPLT
void fn_80160A94(png_structp, png_infop, u8* trans, int num_trans, png_color_16* values);  // png_set_tRNS
void fn_8015FFF0(png_structp, png_infop, png_color_16* background);      // png_set_bKGD
}

// png_crc_read
void fn_8015C510(png_structp png, u8* buf, u32 length) {
    png_read_data(png, buf, length);
    fn_80152784(png, buf, length);
}

// png_crc_error: 1 when the chunk CRC is checked and does not match
int fn_8015C648(png_structp png) {
    int check = 1;
    u8 buf[4];

    if (png->chunk_name[0] & 0x20) {
        if ((png->flags & PNG_FLAG_CRC_ANCILLARY_MASK) == PNG_FLAG_CRC_ANCILLARY_MASK) check = 0;
    } else if (png->flags & PNG_FLAG_CRC_CRITICAL_IGNORE) {
        check = 0;
    }
    png_read_data(png, buf, 4);
    if (!check) return 0;
    return png->crc != png_get_uint_32(buf);
}

// png_crc_finish: skip the rest of the chunk, then check its CRC
int png_crc_finish(png_structp png, u32 skip) {
    u32 zsize = png->zbuf_size;

    while (skip > zsize) {
        fn_8015C510(png, png->zbuf, zsize);
        skip -= zsize;
    }
    if (skip != 0) {
        fn_8015C510(png, png->zbuf, skip);
    }
    if (fn_8015C648(png) == 0) {
        return 0;
    }
    if (png->chunk_name[0] & 0x20) {
        if (png->flags & 0x200) {
            png_chunk_error(png, "CRC error");
        } else {
            png_chunk_warning(png, "CRC error");
        }
    } else {
        if (png->flags & 0x400) {
            png_chunk_warning(png, "CRC error");
        } else {
            png_chunk_error(png, "CRC error");
        }
    }
    return 1;
}

// png_decompress_chunk: inflate a zTXt body after its prefix into a new buffer;
// chunkdata is freed. shortcut: the non-zlib branch returns chunkdata unchanged
// (retail memcpy()s an error string to NULL there), the error-message tail was
// not checked line by line against the asm, upgrade when it is.
u8* fn_8015C6E8(png_structp png, int comp_type, u8* chunkdata, u32 chunklength,
                u32 prefix_length, u32* data_length) {
    png_zstream* zs = &png->zstream;
    int ret = 0;
    u8* text = 0;
    u32 text_size = 0;
    char msg[0x40];

    if (comp_type != 0) {
        sprintf(msg, "Unknown zTXt compression type %d", comp_type);
        png_warning(png, msg);
        // Retail copies the message to text, still NULL here; the length is
        // clamped from chunklength - (text - chunkdata).
        u32 n = chunklength + (u32)chunkdata;
        if (n > 0x1f) {
            n = 0x1f;
        }
        memcpy(text, "Error decoding compressed text", n);
        return chunkdata;
    }

    zs->next_in = chunkdata + prefix_length;
    zs->avail_in = chunklength - prefix_length;
    zs->next_out = png->zbuf;
    zs->avail_out = png->zbuf_size;

    while (zs->avail_in != 0) {
        ret = inflate(zs, 1);
        if (ret != 0 && ret != 1) {
            if (zs->msg != 0) {
                png_warning(png, zs->msg);
            } else {
                png_warning(png, "Error decoding compressed text");
            }
            fn_801643A8(zs);
            zs->avail_in = 0;
            if (text == 0) {
                text_size = prefix_length + 0x20;
                text = (u8*)fn_8015342C(png, text_size);
                memcpy(text, chunkdata, prefix_length);
            }
            // Retail then appends the message and reports its length.
            text[text_size - 1] = 0;
            text_size = chunklength - (u32)(text - chunkdata) - 1;
            if (text_size > 0x1f) {
                text_size = 0x1f;
            }
            memcpy(text + prefix_length, "Error decoding compressed text", text_size + 1);
            break;
        }
        if (zs->avail_out != 0 && ret != 1) {
            continue;
        }
        u32 produced = png->zbuf_size - zs->avail_out;
        if (text == 0) {
            text_size = prefix_length + produced;
            text = (u8*)fn_8015342C(png, text_size + 1);
            memcpy(text + prefix_length, png->zbuf, produced);
            memcpy(text, chunkdata, prefix_length);
        } else {
            u8* old = text;
            text = (u8*)fn_8015342C(png, text_size + produced + 1);
            memcpy(text, old, text_size);
            fn_801534D0(png, old);
            memcpy(text + text_size, png->zbuf, produced);
            text_size += produced;
        }
        text[text_size] = 0;
        if (ret == 1) {
            break;
        }
        zs->next_out = png->zbuf;
        zs->avail_out = png->zbuf_size;
    }

    if (ret != 1) {
        char wmsg[0x80];
        if (ret == -5) {
            sprintf(wmsg, "Buffer error in compressed datastream in %s chunk", (char*)png->chunk_name);
        } else if (ret == -3) {
            sprintf(wmsg, "Data error in compressed datastream in %s chunk", (char*)png->chunk_name);
        } else {
            sprintf(wmsg, "Incomplete compressed datastream in %s chunk", (char*)png->chunk_name);
        }
        png_warning(png, wmsg);
    }
    fn_801643A8(zs);
    zs->avail_in = 0;
    fn_801534D0(png, chunkdata);
    *data_length = text_size;
    return text;
}

// png_handle_IHDR
void fn_8015C9E4(png_structp png, png_infop info, u32 length) {
    u8 buf[13];
    u32 width, height;
    int depth, color_type, interlace, compression, filter;

    if (png->mode & PNG_HAVE_IHDR) {
        png_error(png, "Out of place IHDR");
    }
    if (length != 13) {
        png_error(png, "Invalid IHDR chunk");
    }
    png->mode |= PNG_HAVE_IHDR;
    fn_8015C510(png, buf, 13);
    png_crc_finish(png, 0);
    width = png_get_uint_32(buf);
    height = png_get_uint_32(buf + 4);
    depth = buf[8];
    color_type = buf[9];
    compression = buf[10];
    filter = buf[11];
    interlace = buf[12];

    if (width == 0 || width > 0x7FFFFFFF || height == 0 || height > 0x7FFFFFFF) {
        png_error(png, "Invalid image size in IHDR");
    }
    if (depth != 1 && depth != 2 && depth != 4 && depth != 8 && depth != 16) {
        png_error(png, "Invalid bit depth in IHDR");
    }
    if (color_type > 6) {
        png_error(png, "Invalid color type in IHDR");
    }
    if ((color_type == 3 && depth > 8)
        || ((color_type == 2 || color_type == 4 || color_type == 6) && depth < 8)) {
        png_error(png, "Invalid color type/bit depth combination in IHDR");
    }
    if (interlace >= 2) {
        png_error(png, "Unknown interlace method in IHDR");
    }
    if (compression != 0) {
        png_error(png, "Unknown compression method in IHDR");
    }
    if (filter != 0) {
        png_error(png, "Unknown filter method in IHDR");
    }

    PNG_WIDTH(png) = width;
    PNG_HEIGHT(png) = height;
    png->bit_depth = depth;
    png->interlaced = interlace;
    png->color_type = color_type;
    switch (color_type) {
    case 0:
    case 3:
        png->channels = 1;
        break;
    case 2:
        png->channels = 3;
        break;
    case 4:
        png->channels = 2;
        break;
    case 6:
        png->channels = 4;
        break;
    }
    png->pixel_depth = png->bit_depth * png->channels;
    png->rowbytes = (PNG_WIDTH(png) * png->pixel_depth + 7) >> 3;
    png_set_IHDR(png, info, width, height, depth, color_type, interlace, compression, filter);
}

// png_handle_PLTE
void fn_8015CC50(png_structp png, png_infop info, u32 length) {
    png_color* palette;
    u32 num;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before PLTE");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid PLTE after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (png->mode & PNG_HAVE_PLTE) {
        png_error(png, "Duplicate PLTE chunk");
    }
    png->mode |= PNG_HAVE_PLTE;

    if (length > 0x300 || length % 3 != 0) {
        if (png->color_type == 3) {
            png_error(png, "Invalid palette chunk");
        } else {
            png_warning(png, "Invalid palette chunk");
            png_crc_finish(png, length);
            return;
        }
    }
    num = length / 3;
    palette = (png_color*)fn_801526AC(png, num, 3);
    png_color* entry = palette;
    for (int i = 0; i < (int)num; i++, entry++) {
        u8 rgb[3];
        fn_8015C510(png, rgb, 3);
        entry->red = rgb[0];
        entry->green = rgb[1];
        entry->blue = rgb[2];
    }
    png_crc_finish(png, 0);
    png->palette = palette;
    png->num_palette = (u16)num;
    fn_801528E0(png, info, PNG_FREE_PLTE, 0);
    png->free_me |= PNG_FREE_PLTE;
    fn_8016069C(png, info, palette, num);

    if (png->color_type == 3 && info != 0 && (info->valid & PNG_INFO_tRNS)) {
        if (png->num_trans > (u16)num) {
            png_warning(png, "Truncating incorrect tRNS chunk length");
            png->num_trans = (u16)num;
        }
        if (info->num_trans > (u16)num) {
            png_warning(png, "Truncating incorrect info tRNS chunk length");
            info->num_trans = (u16)num;
        }
    }
}

// png_handle_IEND
void png_handle_IEND(png_structp png, png_infop info, u32 length) {
    if (!(png->mode & PNG_HAVE_IHDR) || !(png->mode & PNG_HAVE_IDAT)) {
        png_error(png, "No image in file");
        if (info == 0) {
            return;
        }
    }
    png->mode |= 0x18;
    if (length != 0) {
        png_warning(png, "Incorrect IEND chunk length");
    }
    png_crc_finish(png, length);
}

// png_handle_gAMA
void fn_8015CEEC(png_structp png, png_infop info, u32 length) {
    u8 buf[4];
    u32 value;
    float gamma;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before gAMA");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid gAMA after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (png->mode & PNG_HAVE_PLTE) {
        png_warning(png, "Out of place gAMA chunk");
    } else if (info != 0 && (info->valid & PNG_INFO_gAMA) && !(info->valid & PNG_INFO_sRGB)) {
        png_warning(png, "Duplicate gAMA chunk");
        png_crc_finish(png, length);
        return;
    }
    if (length != 4) {
        png_warning(png, "Incorrect gAMA chunk length");
        png_crc_finish(png, length);
        return;
    }
    fn_8015C510(png, buf, 4);
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    value = png_get_uint_32(buf);
    if (value == 0) {
        return;
    }
    if (info->valid & PNG_INFO_sRGB) {
        if ((s32)value < 45000 || (s32)value > 46000) {
            png_warning(png, "Ignoring incorrect gAMA value when sRGB is also present");
            fprintf(__files + 0xA0, "gamma = (%d/100000)\n", value);
            return;
        }
    }
    gamma = (float)value / 100000.0f;
    png->gamma = gamma;
    fn_801602DC(png, info, gamma);
    fn_8016032C(png, info, value);
}

// png_handle_sBIT
void fn_8015D0A8(png_structp png, png_infop info, u32 length) {
    u8 buf[4] = {0, 0, 0, 0};
    u32 expected;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before sBIT");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid sBIT after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (png->mode & PNG_HAVE_PLTE) {
        png_warning(png, "Out of place sBIT chunk");
    } else if (info != 0 && (info->valid & PNG_INFO_sBIT)) {
        png_warning(png, "Duplicate sBIT chunk");
        png_crc_finish(png, length);
        return;
    }
    expected = (png->color_type == 3) ? 3 : png->channels;
    if (length != expected) {
        png_warning(png, "Incorrect sBIT chunk length");
        png_crc_finish(png, length);
        return;
    }
    fn_8015C510(png, buf, length);
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    png_color_8* sb = &PNG_SIG_BIT(png);
    if (png->color_type & PNG_COLOR_MASK_COLOR) {
        sb->red = buf[0];
        sb->green = buf[1];
        sb->blue = buf[2];
        sb->alpha = buf[3];
    } else {
        sb->gray = buf[0];
        sb->red = buf[0];
        sb->green = buf[0];
        sb->blue = buf[0];
        sb->alpha = buf[1];
    }
    fn_801606C8(png, info, sb);
}

// png_handle_cHRM
void fn_8015D248(png_structp png, png_infop info, u32 length) {
    static const s32 srgb_ref[8] = {31270, 32900, 64000, 33000, 30000, 60000, 15000, 6000};
    static const char* const bad_point[4] = {
        "Invalid cHRM white point", "Invalid cHRM red point",
        "Invalid cHRM green point", "Invalid cHRM blue point",
    };
    u8 buf[4];
    u32 v[8];
    int k, i;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before cHRM");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid cHRM after IDAT");
        png_crc_finish(png, length);
        return;
    }
    if (png->mode & PNG_HAVE_PLTE) {
        png_warning(png, "Missing PLTE before cHRM");
    }
    if (info != 0 && (info->valid & PNG_INFO_cHRM) && !(info->valid & PNG_INFO_sRGB)) {
        png_warning(png, "Duplicate cHRM chunk");
        png_crc_finish(png, length);
        return;
    }
    if (length != 0x20) {
        png_warning(png, "Incorrect cHRM chunk length");
        png_crc_finish(png, length);
        return;
    }
    for (k = 0; k < 4; k++) {
        u32 x, y;
        fn_8015C510(png, buf, 4);
        x = png_get_uint_32(buf);
        fn_8015C510(png, buf, 4);
        y = png_get_uint_32(buf);
        if ((s32)x > 80000 || (s32)y > 80000 || (s32)(x + y) > 100000) {
            png_warning(png, bad_point[k]);
            png_crc_finish(png, 0x18 - 8 * k);
            return;
        }
        v[2 * k] = x;
        v[2 * k + 1] = y;
    }

    if (info->valid & PNG_INFO_sRGB) {
        int mismatch = 0;
        for (i = 0; i < 8; i++) {
            s32 d = (s32)v[i] - srgb_ref[i];
            if (d < 0) d = -d;
            if (d > 1000) mismatch = 1;
        }
        if (mismatch) {
            png_warning(png, "Ignoring incorrect cHRM value when sRGB is also present");
            fprintf(__files + 0xA0, "wx=%f, wy=%f, rx=%f, ry=%f\n",
                    (double)((float)(s32)v[0] / 100000.0f), (double)((float)(s32)v[1] / 100000.0f),
                    (double)((float)(s32)v[2] / 100000.0f), (double)((float)(s32)v[3] / 100000.0f));
            fprintf(__files + 0xA0, "gx=%f, gy=%f, bx=%f, by=%f\n",
                    (double)((float)(s32)v[4] / 100000.0f), (double)((float)(s32)v[5] / 100000.0f),
                    (double)((float)(s32)v[6] / 100000.0f), (double)((float)(s32)v[7] / 100000.0f));
            png_crc_finish(png, 0);
            return;
        }
    }
    fn_80160048(png, info,
                (float)(s32)v[0] / 100000.0f, (float)(s32)v[1] / 100000.0f,
                (float)(s32)v[2] / 100000.0f, (float)(s32)v[3] / 100000.0f,
                (float)(s32)v[4] / 100000.0f, (float)(s32)v[5] / 100000.0f,
                (float)(s32)v[6] / 100000.0f, (float)(s32)v[7] / 100000.0f);
    fn_8016015C(png, info, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]);
    png_crc_finish(png, 0);
}

// png_handle_sRGB
void fn_8015D7E4(png_structp png, png_infop info, u32 length) {
    static const s32 srgb_ref[8] = {31270, 32900, 64000, 33000, 30000, 60000, 15000, 6000};
    u8 buf[1];
    u32 intent;
    int i;

    /* Retail: a missing IHDR or PLTE warns and goes straight to the length
     * check, skipping the duplicate test (png_error returns in the harness). */
    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before sRGB");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid sRGB after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (png->mode & PNG_HAVE_PLTE) {
        png_warning(png, "Out of place sRGB chunk");
    } else if (info != 0 && (info->valid & PNG_INFO_sRGB)) {
        png_warning(png, "Duplicate sRGB chunk");
        png_crc_finish(png, length);
        return;
    }
    if (length != 1) {
        png_warning(png, "Incorrect sRGB chunk length");
        png_crc_finish(png, length);
        return;
    }
    fn_8015C510(png, buf, 1);
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    intent = buf[0];
    if (intent >= 4) {
        png_warning(png, "Unknown sRGB intent");
        return;
    }
    if (info->valid & PNG_INFO_gAMA) {
        if (INFO_S32(info, 0xEC) < 45000 || INFO_S32(info, 0xEC) > 46000) {
            png_warning(png, "Ignoring incorrect gAMA value when sRGB is also present");
            fprintf(__files + 0xA0, "incorrect gamma=(%d/100000)\n", png->int_gamma);
        }
    }
    if (info->valid & PNG_INFO_cHRM) {
        int mismatch = 0;
        for (i = 0; i < 8; i++) {
            s32 d = INFO_S32(info, 0xF0 + 4 * i) - srgb_ref[i];
            if (d < 0) d = -d;
            if (d > 1000) mismatch = 1;
        }
        if (mismatch) {
            png_warning(png, "Ignoring incorrect cHRM value when sRGB is also present");
        }
    }
    fn_80160748(png, info, intent);
}

// png_handle_sPLT
void fn_8015DA7C(png_structp png, png_infop info, u32 length) {
    u8* buf;
    u8* p;
    u8 depth;
    u32 esize, remaining, count, i;
    u16* entries;
    png_sPLT_t spl;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before sPLT");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid sPLT after IDAT");
        png_crc_finish(png, length);
        return;
    }
    buf = (u8*)fn_8015342C(png, length + 1);
    fn_8015C510(png, buf, length);
    if (png_crc_finish(png, 0) != 0) {
        fn_801534D0(png, buf);
        return;
    }
    buf[length] = 0;
    p = buf;
    while (*p) {
        p++;
    }
    p++;
    if ((u32)(p - buf) > length) {
        fn_801534D0(png, buf);
        png_warning(png, "malformed sPLT chunk");
        return;
    }
    depth = *p;
    p++;
    esize = (depth == 8) ? 6 : 10;
    remaining = length - (u32)(p - buf);
    if (remaining % esize != 0) {
        fn_801534D0(png, buf);
        png_error(png, "sPLT chunk has bad length");
    }
    count = remaining / esize;
    entries = (u16*)fn_8015342C(png, count * 10);
    for (i = 0; i < count; i++) {
        u16* e = &entries[5 * i];
        if (depth == 8) {
            e[0] = p[0];
            e[1] = p[1];
            e[2] = p[2];
            e[3] = p[3];
            p += 4;
        } else {
            e[0] = (u16)((p[0] << 8) | p[1]);
            e[1] = (u16)((p[2] << 8) | p[3]);
            e[2] = (u16)((p[4] << 8) | p[5]);
            e[3] = (u16)((p[6] << 8) | p[7]);
            p += 8;
        }
        e[4] = (u16)((p[0] << 8) | p[1]);
        p += 2;
    }
    spl.name = (char*)buf;
    spl.depth = depth;
    spl.entries = entries;
    spl.nentries = (s32)count;
    fn_80160B1C(png, info, &spl, 1);
    fn_801534D0(png, buf);
    fn_801534D0(png, entries);
}

// png_handle_tRNS
void fn_8015DCA8(png_structp png, png_infop info, u32 length) {
    u8 buf[6];

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before tRNS");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid tRNS after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (info != 0 && (info->valid & PNG_INFO_tRNS)) {
        png_warning(png, "Duplicate tRNS chunk");
        png_crc_finish(png, length);
        return;
    }
    if (png->color_type == 3) {
        if (!(png->mode & PNG_HAVE_PLTE)) {
            png_warning(png, "Missing PLTE before tRNS");
        } else if (length > png->num_palette) {
            png_warning(png, "Incorrect tRNS chunk length");
            png_crc_finish(png, length);
            return;
        }
        if (length == 0) {
            png_warning(png, "Zero length tRNS chunk");
            png_crc_finish(png, length);
            return;
        }
        PNG_TRANS(png) = (u8*)fn_8015342C(png, length);
        fn_8015C510(png, PNG_TRANS(png), length);
        png->num_trans = (u16)length;
    } else if (png->color_type == 2) {
        if (length != 6) {
            png_warning(png, "Incorrect tRNS chunk length");
            png_crc_finish(png, length);
            return;
        }
        fn_8015C510(png, buf, 6);
        png->num_trans = 1;
        PNG_TRANS_VALUES(png).red = (u16)((buf[0] << 8) | buf[1]);
        PNG_TRANS_VALUES(png).green = (u16)((buf[2] << 8) | buf[3]);
        PNG_TRANS_VALUES(png).blue = (u16)((buf[4] << 8) | buf[5]);
    } else if (png->color_type == 0) {
        if (length != 2) {
            png_warning(png, "Incorrect tRNS chunk length");
            png_crc_finish(png, length);
            return;
        }
        fn_8015C510(png, buf, 2);
        png->num_trans = 1;
        PNG_TRANS_VALUES(png).gray = (u16)((buf[0] << 8) | buf[1]);
    } else {
        png_warning(png, "tRNS chunk not allowed with alpha channel");
        png_crc_finish(png, length);
        return;
    }
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    fn_801528E0(png, info, PNG_FREE_TRNS, 0);
    if (png->color_type == 3) {
        png->free_me |= PNG_FREE_TRNS;
    }
    fn_80160A94(png, info, PNG_TRANS(png), png->num_trans, &PNG_TRANS_VALUES(png));
}

// png_handle_bKGD
void fn_8015DF1C(png_structp png, png_infop info, u32 length) {
    u8 buf[6];
    u32 expected;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before bKGD");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid bKGD after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (png->color_type == 3 && !(png->mode & PNG_HAVE_PLTE)) {
        png_warning(png, "Missing PLTE before bKGD");
        png_crc_finish(png, length);
        return;
    } else if (info != 0 && (info->valid & PNG_INFO_bKGD)) {
        png_warning(png, "Duplicate bKGD chunk");
        png_crc_finish(png, length);
        return;
    }
    if (png->color_type == 3) {
        expected = 1;
    } else if (png->color_type & PNG_COLOR_MASK_COLOR) {
        expected = 6;
    } else {
        expected = 2;
    }
    if (length != expected) {
        png_warning(png, "Incorrect bKGD chunk length");
        png_crc_finish(png, length);
        return;
    }
    fn_8015C510(png, buf, length);
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    if (png->color_type == 3) {
        png->background.index = buf[0];
        if (info->num_palette != 0) {
            if ((s32)buf[0] > (s32)info->num_palette) {
                png_warning(png, "Incorrect bKGD chunk index value");
                png_crc_finish(png, length);
                return;
            }
            png->background.red = png->palette[buf[0]].red;
            png->background.green = png->palette[buf[0]].green;
            png->background.blue = png->palette[buf[0]].blue;
        }
    } else if (png->color_type & PNG_COLOR_MASK_COLOR) {
        png->background.red = (u16)((buf[0] << 8) | buf[1]);
        png->background.green = (u16)((buf[2] << 8) | buf[3]);
        png->background.blue = (u16)((buf[4] << 8) | buf[5]);
    } else {
        u16 gray = (u16)((buf[0] << 8) | buf[1]);
        png->background.gray = gray;
        png->background.blue = gray;
        png->background.green = gray;
        png->background.red = gray;
    }
    fn_8015FFF0(png, info, &png->background);
}
