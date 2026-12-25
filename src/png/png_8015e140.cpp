// DOL unit .text 0x8015E140..0x8015FCD4: libpng 1.0.8 read side, chunk handlers
// (hIST .. zTXt, unknown), png_check_chunk_name, png_combine_row,
// png_read_filter_row and png_read_finish_row. Equivalent C, not byte-matched.
#include "png/png_priv.h"

// png_struct fields the header keeps in pad arrays (libpng 1.0.8 names)
#define PNG_WIDTH(p)    (*(u32*)((u8*)(p) + 0x88))
#define PNG_HEIGHT(p)   (*(u32*)((u8*)(p) + 0x8C))
#define PNG_NUM_ROWS(p) (*(u32*)((u8*)(p) + 0x90))
#define PNG_HIST(p)     (*(u16**)((u8*)(p) + 0x168))

// bits not named in png_priv.h
#define PNG_INFO_pHYs 0x0080
#define PNG_INFO_oFFs 0x0100
#define PNG_INFO_tIME 0x0200
#define PNG_FLAG_KEEP_UNKNOWN 0x8000
#define PNG_XFORM_SKIP_PASS 0x2        // transformations bit: pass has no pixels
#define PNG_XFORM_PACKSWAP 0x10000     // transformations bit: sub-byte pixels packed LSB first

struct png_time {
    u16 year;
    u8 month, day, hour, minute, second;
};

extern "C" {
char* strcpy(char*, const char*);
unsigned long strlen(const char*);
double fn_8007CD74(const char* s, char** endptr);       // strtod
void fn_80160388(png_structp, png_infop, u16* hist);    // png_set_hIST
void fn_801604B4(png_structp, png_infop, s32 x, s32 y, u8 unit);  // png_set_oFFs
void fn_801604E4(png_structp, png_infop, char* purpose, s32 X0, s32 X1, int type,
                 int nparams, char* units, char** params);  // png_set_pCAL
void fn_8016063C(png_structp, png_infop, int unit, double width, double height);  // png_set_sCAL
void fn_8016066C(png_structp, png_infop, u32 res_x, u32 res_y, int unit);  // png_set_pHYs
void fn_80160A30(png_structp, png_infop, png_time*);    // png_set_tIME
void png_set_text(png_structp, png_infop, png_text*, int);
void fn_80160C48(png_structp, png_infop, png_unknown_chunk*, int);  // png_set_unknown_chunks
u8* fn_8015C6E8(png_structp, int compression, u8* chunkdata, u32 chunklength,
                u32 prefix_length, u32* data_length);   // png_decompress_chunk
int fn_801643A8(png_zstream*);                          // inflateReset
}

static int png_iabs(int v) { return v < 0 ? -v : v; }

// png_check_chunk_name: the four type bytes must be letters (as the retail check)
extern "C" void png_check_chunk_name(png_structp png, u8* name) {
    int i;
    for (i = 0; i < 4; i++) {
        u32 c = name[i];
        if (c < 0x29 || c > 0x7A || (c > 0x5A && c < 0x61)) {
            png_chunk_error(png, "invalid chunk type");
            return;
        }
    }
}

// png_handle_hIST
void fn_8015E140(png_structp png, png_infop info, u32 length) {
    u8 buf[2];
    u32 num, i;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before hIST");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid hIST after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (!(png->mode & PNG_HAVE_PLTE)) {
        png_warning(png, "Missing PLTE before hIST");
        png_crc_finish(png, length);
        return;
    } else if (info && (info->valid & PNG_INFO_hIST)) {
        png_warning(png, "Duplicate hIST chunk");
        png_crc_finish(png, length);
        return;
    }
    if (length != (u32)png->num_palette * 2) {
        png_warning(png, "Incorrect hIST chunk length");
        png_crc_finish(png, length);
        return;
    }
    num = length / 2;
    PNG_HIST(png) = (u16*)fn_8015342C(png, num * 2);
    for (i = 0; i < num; i++) {
        fn_8015C510(png, buf, 2);
        PNG_HIST(png)[i] = (u16)((buf[0] << 8) | buf[1]);
    }
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    fn_801528E0(png, info, PNG_FREE_HIST, 0);
    png->free_me |= PNG_FREE_HIST;
    fn_80160388(png, info, PNG_HIST(png));
}

// png_handle_pHYs
void fn_8015E2C8(png_structp png, png_infop info, u32 length) {
    u8 buf[9];

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before pHYs");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid pHYs after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (info && (info->valid & PNG_INFO_pHYs)) {
        png_warning(png, "Duplicate pHYs chunk");
        png_crc_finish(png, length);
        return;
    }
    if (length != 9) {
        png_warning(png, "Incorrect pHYs chunk length");
        png_crc_finish(png, length);
        return;
    }
    fn_8015C510(png, buf, 9);
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    fn_8016066C(png, info, png_get_uint_32(buf), png_get_uint_32(buf + 4), buf[8]);
}

// png_handle_oFFs
void fn_8015E3DC(png_structp png, png_infop info, u32 length) {
    u8 buf[9];

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before oFFs");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid oFFs after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (info && (info->valid & PNG_INFO_oFFs)) {
        png_warning(png, "Duplicate oFFs chunk");
        png_crc_finish(png, length);
        return;
    }
    if (length != 9) {
        png_warning(png, "Incorrect oFFs chunk length");
        png_crc_finish(png, length);
        return;
    }
    fn_8015C510(png, buf, 9);
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    fn_801604B4(png, info, (s32)png_get_uint_32(buf), (s32)png_get_uint_32(buf + 4), buf[8]);
}

// png_handle_pCAL
void fn_8015E4F0(png_structp png, png_infop info, u32 length) {
    char *purpose, *p, *end, *units, *q;
    char **params;
    s32 X0, X1;
    u32 type, nparams, i;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before pCAL");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid pCAL after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (info && (info->valid & PNG_INFO_pCAL)) {
        png_warning(png, "Duplicate pCAL chunk");
        png_crc_finish(png, length);
        return;
    }
    purpose = (char*)fn_8015342C(png, length + 1);
    fn_8015C510(png, (u8*)purpose, length);
    if (png_crc_finish(png, 0) != 0) {
        fn_801534D0(png, purpose);
        return;
    }
    end = purpose + length;
    *end = 0;
    p = purpose;
    while (*p) {
        p++;
    }
    if (end <= p + 12) {
        png_warning(png, "Invalid pCAL data");
        fn_801534D0(png, purpose);
        return;
    }
    X0 = (s32)png_get_uint_32((u8*)p + 1);
    X1 = (s32)png_get_uint_32((u8*)p + 5);
    type = (u8)p[9];
    nparams = (u8)p[10];
    units = p + 11;

    if ((type == 0 && nparams != 2) || (type == 1 && nparams != 3) ||
        (type == 2 && nparams != 3) || (type == 3 && nparams != 4)) {
        png_warning(png, "Invalid pCAL parameters for equation type");
        fn_801534D0(png, purpose);
        return;
    }
    if (type >= 4) {
        png_warning(png, "Unrecognized equation type for pCAL chunk");
    }

    q = units;
    while (*q) {
        q++;
    }
    params = (char**)fn_8015342C(png, nparams * 4);
    for (i = 0; i < nparams; i++) {
        q++;
        params[i] = q;
        while (*q && q <= end) {
            q++;
        }
        if (q > end) {
            png_warning(png, "Invalid pCAL data");
            fn_801534D0(png, purpose);
            fn_801534D0(png, params);
            return;
        }
    }
    fn_801604E4(png, info, purpose, X0, X1, (int)type, (int)nparams, units, params);
    fn_801534D0(png, purpose);
    fn_801534D0(png, params);
}

// png_handle_sCAL
void fn_8015E7A0(png_structp png, png_infop info, u32 length) {
    char *buf, *p, *end, *endp;
    double width, height;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before sCAL");
    } else if (png->mode & PNG_HAVE_IDAT) {
        png_warning(png, "Invalid sCAL after IDAT");
        png_crc_finish(png, length);
        return;
    } else if (info && (info->valid & PNG_INFO_sCAL)) {
        png_warning(png, "Duplicate sCAL chunk");
        png_crc_finish(png, length);
        return;
    }
    buf = (char*)fn_8015342C(png, length + 1);
    fn_8015C510(png, (u8*)buf, length);
    if (png_crc_finish(png, 0) != 0) {
        fn_801534D0(png, buf);
        return;
    }
    end = buf + length;
    *end = 0;
    width = fn_8007CD74(buf + 1, &endp);
    if (*endp != 0) {
        png_warning(png, "malformed width string in sCAL chunk");
        return;
    }
    p = buf;
    while (*p) {
        p++;
    }
    height = fn_8007CD74(p + 1, &endp);
    if (*endp != 0) {
        png_warning(png, "malformed height string in sCAL chunk");
        return;
    }
    if (end < p + 1 || width <= 0.0 || height <= 0.0) {
        png_warning(png, "Invalid sCAL data");
        fn_801534D0(png, buf);
        return;
    }
    fn_8016063C(png, info, (signed char)buf[0], width, height);
    fn_801534D0(png, buf);
}

// png_handle_tIME
void fn_8015E980(png_structp png, png_infop info, u32 length) {
    u8 buf[7];
    png_time t;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Out of place tIME chunk");
    } else if (info && (info->valid & PNG_INFO_tIME)) {
        png_warning(png, "Duplicate tIME chunk");
        png_crc_finish(png, length);
        return;
    }
    if (png->mode & PNG_HAVE_IDAT) {
        png->mode |= PNG_AFTER_IDAT;
    }
    if (length != 7) {
        png_warning(png, "Incorrect tIME chunk length");
        png_crc_finish(png, length);
        return;
    }
    fn_8015C510(png, buf, 7);
    if (png_crc_finish(png, 0) != 0) {
        return;
    }
    t.year = (u16)((buf[0] << 8) | buf[1]);
    t.month = buf[2];
    t.day = buf[3];
    t.hour = buf[4];
    t.minute = buf[5];
    t.second = buf[6];
    fn_80160A30(png, info, &t);
}

// png_handle_tEXt
void png_handle_tEXt(png_structp png, png_infop info, u32 length) {
    char *buf, *p, *end;
    png_text* text;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before tEXt");
    }
    if (png->mode & PNG_HAVE_IDAT) {
        png->mode |= PNG_AFTER_IDAT;
    }
    buf = (char*)fn_8015342C(png, length + 1);
    fn_8015C510(png, (u8*)buf, length);
    if (png_crc_finish(png, 0) != 0) {
        fn_801534D0(png, buf);
        return;
    }
    end = buf + length;
    *end = 0;
    p = buf;
    while (*p) {
        p++;
    }
    if (p != end) {
        p++;
    }
    text = (png_text*)fn_8015342C(png, 0x10);
    text->compression = -1;
    text->key = buf;
    text->text = p;
    text->text_length = (u32)strlen(p);
    png_set_text(png, info, text, 1);
    fn_801534D0(png, buf);
    fn_801534D0(png, text);
}

// png_handle_zTXt
void png_handle_zTXt(png_structp png, png_infop info, u32 length) {
    char *buf, *p, *end;
    int comp;
    u32 prefix, dlen;
    u8* dec;
    png_text* text;

    if (!(png->mode & PNG_HAVE_IHDR)) {
        png_error(png, "Missing IHDR before zTXt");
    }
    if (png->mode & PNG_HAVE_IDAT) {
        png->mode |= PNG_AFTER_IDAT;
    }
    buf = (char*)fn_8015342C(png, length + 1);
    fn_8015C510(png, (u8*)buf, length);
    if (png_crc_finish(png, 0) != 0) {
        fn_801534D0(png, buf);
        return;
    }
    end = buf + length;
    *end = 0;
    p = buf;
    while (*p) {
        p++;
    }
    if (p == end) {
        png_warning(png, "Zero length zTXt chunk");
        comp = -1;
    } else {
        comp = (signed char)p[1];
        p += 2;
    }
    prefix = (u32)(p - buf);
    dec = fn_8015C6E8(png, comp, (u8*)buf, length, prefix, &dlen);
    text = (png_text*)fn_8015342C(png, 0x10);
    text->compression = comp;
    text->key = (char*)dec;
    text->text = (char*)dec + prefix;
    text->text_length = dlen;
    png_set_text(png, info, text, 1);
    fn_801534D0(png, text);
    fn_801534D0(png, dec);
}

// png_handle_unknown
void png_handle_unknown(png_structp png, png_infop info, u32 length) {
    png_unknown_chunk chunk;
    u32 skip = 0;

    if (png->mode & PNG_HAVE_IDAT) {
        if (memcmp(png->chunk_name, lbl_80298070, 4) != 0) {
            png->mode |= PNG_AFTER_IDAT;
        }
    }
    png_check_chunk_name(png, png->chunk_name);
    if (!(png->chunk_name[0] & 0x20)) {
        int handle = fn_80152D7C(png, png->chunk_name);
        if (handle != 3 && png->read_user_chunk_fn == 0) {
            png_chunk_error(png, "unknown critical chunk");
        }
    }

    if (png->flags & PNG_FLAG_KEEP_UNKNOWN) {
        strcpy((char*)chunk.name, (const char*)png->chunk_name);
        chunk.data = (u8*)fn_8015342C(png, length);
        fn_8015C510(png, chunk.data, length);
        chunk.size = length;
        if (png->read_user_chunk_fn != 0) {
            int ret = ((int (*)(png_structp, png_unknown_chunk*))png->read_user_chunk_fn)(png, &chunk);
            if (ret <= 0) {
                if (!(png->chunk_name[0] & 0x20)) {
                    if (fn_80152D7C(png, png->chunk_name) != 3) {
                        png_chunk_error(png, "unknown critical chunk");
                    }
                }
                fn_80160C48(png, info, &chunk, 1);
            }
        } else {
            fn_80160C48(png, info, &chunk, 1);
        }
        fn_801534D0(png, chunk.data);
    } else {
        skip = length;
    }
    png_crc_finish(png, skip);
}

// png_combine_row, sub-byte pixels (1, 2 or 4 bits): copy the samples whose
// bit is set in the pass mask; packed LSB-first when packswap is set.
static void png_combine_packed(u8* dst, const u8* src, u32 width, u32 mask, u32 pd, int packswap) {
    u32 per_byte = 8 / pd;
    u32 field = (1u << pd) - 1;
    u32 j = 0, i;

    for (i = 0; i < width; i++) {
        if (mask & (0x80u >> (i & 7))) {
            u32 shift = packswap ? j * pd : (per_byte - 1 - j) * pd;
            u32 fm = field << shift;
            *dst = (u8)((*dst & ~fm) | (*src & fm));
        }
        if (++j == per_byte) {
            j = 0;
            dst++;
            src++;
        }
    }
}

// png_combine_row, whole bytes: copy each pixel of bpp bytes when its mask bit is set
static void png_combine_bytes(u8* dst, const u8* src, u32 width, u32 mask, u32 bpp) {
    u32 i, m = 0x80;

    for (i = 0; i < width; i++) {
        if (mask & m) {
            memcpy(dst, src, bpp);
        }
        src += bpp;
        dst += bpp;
        m = (m == 1) ? 0x80 : m >> 1;
    }
}

// png_combine_row
void fn_8015EFB0(png_structp png, u8* row, int mask) {
    u32 pd = png->row_info.pixel_depth;
    u32 width = PNG_WIDTH(png);
    const u8* src = png->row_buf + 1;

    if (mask == 0xff) {
        memcpy(row, src, (width * pd + 7) >> 3);
        return;
    }
    if (pd == 1 || pd == 2 || pd == 4) {
        png_combine_packed(row, src, width, (u32)mask, pd, png->transformations & PNG_XFORM_PACKSWAP);
    } else {
        png_combine_bytes(row, src, width, (u32)mask, pd >> 3);
    }
}

// png_read_filter_row
void png_read_filter_row(png_structp png, png_row_info* row_info, u8* row, u8* prev_row, int filter) {
    u32 i;

    switch (filter) {
    case 0:
        break;
    case 1: {  // sub
        u32 rowbytes = row_info->rowbytes;
        u32 bpp = (row_info->pixel_depth + 7) >> 3;
        u8* rp = row + bpp;
        u8* lp = row;
        for (i = bpp; i < rowbytes; i++) {
            *rp++ += *lp++;
        }
        break;
    }
    case 2: {  // up
        u32 rowbytes = row_info->rowbytes;
        u8* rp = row;
        u8* pp = prev_row;
        for (i = 0; i < rowbytes; i++) {
            *rp++ += *pp++;
        }
        break;
    }
    case 3: {  // average
        u32 rowbytes = row_info->rowbytes;
        u32 bpp = (row_info->pixel_depth + 7) >> 3;
        u8* rp = row;
        u8* pp = prev_row;
        u8* lp = row;
        u32 istop = rowbytes - bpp;
        for (i = 0; i < bpp; i++) {
            *rp++ += *pp++ >> 1;
        }
        for (i = 0; i < istop; i++) {
            *rp++ += (u8)((*pp++ + *lp++) >> 1);
        }
        break;
    }
    case 4: {  // paeth
        u32 rowbytes = row_info->rowbytes;
        u32 bpp = (row_info->pixel_depth + 7) >> 3;
        u8* rp = row;
        u8* pp = prev_row;
        u8* lp = row;
        u8* cp = prev_row;
        u32 istop = rowbytes - bpp;
        for (i = 0; i < bpp; i++) {
            *rp++ += *pp++;
        }
        for (i = 0; i < istop; i++) {
            int left = *lp++;
            int above = *pp++;
            int corner = *cp++;
            int p = left + above - corner;
            int pa = png_iabs(p - left);
            int pb = png_iabs(p - above);
            int pc = png_iabs(p - corner);
            int pred = (pa <= pb && pa <= pc) ? left : (pb <= pc ? above : corner);
            *rp++ += (u8)pred;
        }
        break;
    }
    default:
        png_warning(png, "Ignoring bad adaptive filter type");
        row[0] = 0;
        break;
    }
}

// png_read_finish_row: next interlace pass, then the end of the IDAT stream
// when the image is complete.
void fn_8015F9D8(png_structp png) {
    static const u32 pass_start[7] = {0, 4, 0, 2, 0, 1, 0};
    static const u32 pass_inc[7] = {8, 8, 4, 4, 2, 2, 1};
    static const u32 pass_ystart[7] = {0, 0, 4, 0, 2, 0, 1};
    static const u32 pass_yinc[7] = {8, 8, 8, 4, 4, 2, 2};
    u8 extra;
    int ret;

    png->row_number++;
    if (png->row_number < PNG_NUM_ROWS(png)) {
        return;
    }

    if (png->interlaced) {
        png->row_number = 0;
        png_memset_check(png, png->prev_row, 0, png->rowbytes + 1);
        for (;;) {
            u32 p;
            png->pass = (u8)(png->pass + 1);
            if (png->pass >= 7) {
                break;
            }
            p = png->pass;
            png->iwidth = (PNG_WIDTH(png) + pass_inc[p] - 1 - pass_start[p]) / pass_inc[p];
            png->irowbytes = ((png->iwidth * png->pixel_depth + 7) >> 3) + 1;
            if (png->transformations & PNG_XFORM_SKIP_PASS) {
                break;
            }
            PNG_NUM_ROWS(png) = (PNG_HEIGHT(png) + pass_yinc[p] - 1 - pass_ystart[p]) / pass_yinc[p];
            if (png->iwidth != 0) {
                break;
            }
        }
        if (png->pass < 7) {
            return;
        }
    }

    if (!(png->flags & PNG_FLAG_ZLIB_FINISHED)) {
        png->zstream.next_out = &extra;
        png->zstream.avail_out = 1;
        for (;;) {
            if (png->zstream.avail_in == 0) {
                while (png->idat_size == 0) {
                    png_crc_finish(png, 0);
                    u8 lenbuf[4];
                    png_read_data(png, lenbuf, 4);
                    png->idat_size = png_get_uint_32(lenbuf);
                    fn_80152748(png);
                    fn_8015C510(png, png->chunk_name, 4);
                    if (memcmp(png->chunk_name, lbl_80298070, 4) != 0) {
                        png_error(png, "Not enough image data");
                    }
                }
                png->zstream.next_in = png->zbuf;
                png->zstream.avail_in = png->zbuf_size;
                if (png->zbuf_size > png->idat_size) {
                    png->zstream.avail_in = png->idat_size;
                }
                fn_8015C510(png, png->zbuf, png->zstream.avail_in);
                png->idat_size -= png->zstream.avail_in;
            }
            ret = inflate(&png->zstream, 1);
            if (ret == 1) {  // Z_STREAM_END
                if (png->zstream.avail_out == 0 || png->zstream.avail_in != 0 || png->idat_size != 0) {
                    png_error(png, "Extra compressed data");
                }
                png->mode |= PNG_AFTER_IDAT;
                png->flags |= PNG_FLAG_ZLIB_FINISHED;
                png->zstream.avail_out = 0;
                break;
            }
            if (ret != 0) {
                png_error(png, png->zstream.msg ? png->zstream.msg : "Decompression Error");
            }
            if (png->zstream.avail_out != 0) {
                continue;
            }
            png_error(png, "Extra compressed data");
        }
    }

    if (png->idat_size != 0 || png->zstream.avail_in != 0) {
        png_error(png, "Extra compression data");
    }
    fn_801643A8(&png->zstream);
    png->mode |= PNG_AFTER_IDAT;
}
