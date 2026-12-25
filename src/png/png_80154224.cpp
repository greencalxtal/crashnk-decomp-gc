// DOL unit .text 0x80154224..0x80154B30: libpng 1.0.x read side in main.dol
// (Velocity engine). png_read_end and its chunk dispatch, png_destroy helpers
// (fn_801546AC, fn_801547A0), png_read_data, png_default_read_data,
// png_set_read_fn, and fn_80154B20. Struct offsets are read off the retail asm:
// the libpng png_struct layout with z_stream embedded at 0x34 (inflateEnd gets
// &png->zstream). Unknown helpers keep their retail names. Flags: cflags_zlib.
//
// Equivalent, not byte-matched: fn_801546AC guards a null png pointer that the
// retail code dereferences unconditionally, and png_read_end builds the chunk
// length from bytes (same value as the big-endian word load on GC).

typedef unsigned char u8;
typedef unsigned long u32;

struct png_struct_def;
typedef png_struct_def* png_structp;
typedef void* png_infop;
typedef void (*png_rw_ptr)(png_structp, u8*, u32);
typedef void (*png_error_ptr)(png_structp, const char*);

struct png_struct_def {
    png_error_ptr error_fn;        // 0x00
    png_error_ptr warning_fn;      // 0x04
    void* error_ptr;               // 0x08
    png_rw_ptr write_data_fn;      // 0x0C
    png_rw_ptr read_data_fn;       // 0x10
    void* io_ptr;                  // 0x14
    void* read_user_transform_fn;  // 0x18
    u8 pad_1c[0xC];
    u32 mode;                      // 0x28
    u32 flags;                     // 0x2C
    u32 transformations;           // 0x30
    u8 zstream[0x38];              // 0x34 z_stream (inflateEnd arg)
    u8* zbuf;                      // 0x6C
    u8 pad_70[0x38];
    u8* prev_row;                  // 0xA8
    u8* row_buf;                   // 0xAC
    u8 pad_b0[0x24];
    void* unk_d4;                  // 0xD4
    u8 pad_d8[0x4];
    u8 chunk_name[4];              // 0xDC
    u8 pad_e0[0x2C];
    u32 f10c;                      // 0x10C
    u8 pad_110[0x8];
    u32 bit_depth;                 // 0x118
    u8 pad_11c[0x8];
    void* p124;
    void* p128;
    void* p12c;
    void** p130;
    void** p134;
    void** p138;
    u8 pad_13c[0xC];
    void* p148;
    u8 pad_14c[0x14];
    void* p160;
    void* p164;
    void* p168;
    u8 pad_16c[0x18];
    void* p184;
    u8 pad_188[0x8];
    void* mem190;                  // 0x190
    u32 flags194;                  // 0x194
    u8 pad_198[0x20];
};

// png_struct is 0x1B8 bytes (the memset in fn_801547A0 uses that size).
typedef char png_struct_size_check[sizeof(png_struct_def) == 0x1B8 ? 1 : -1];

extern "C" {
void png_error(png_structp, const char*);
void png_warning(png_structp, const char*);
void png_crc_finish(png_structp, u32);
void png_handle_IEND(png_structp, png_infop, u32);
void png_handle_tEXt(png_structp, png_infop, u32);
void png_handle_zTXt(png_structp, png_infop, u32);
void png_handle_unknown(png_structp, png_infop, u32);
void fn_8015C510(png_structp, u8*, u32);
void fn_8015C9E4(png_structp, png_infop, u32);
void fn_8015CC50(png_structp, png_infop, u32);
void fn_8015CEEC(png_structp, png_infop, u32);
void fn_8015D0A8(png_structp, png_infop, u32);
void fn_8015D248(png_structp, png_infop, u32);
void fn_8015D7E4(png_structp, png_infop, u32);
void fn_8015DA7C(png_structp, png_infop, u32);
void fn_8015DCA8(png_structp, png_infop, u32);
void fn_8015DF1C(png_structp, png_infop, u32);
void fn_8015E140(png_structp, png_infop, u32);
void fn_8015E2C8(png_structp, png_infop, u32);
void fn_8015E3DC(png_structp, png_infop, u32);
void fn_8015E4F0(png_structp, png_infop, u32);
void fn_8015E7A0(png_structp, png_infop, u32);
void fn_8015E980(png_structp, png_infop, u32);
void fn_80152748(png_structp);
int fn_80152D7C(png_structp, const u8*);
void fn_80152D08(png_structp, png_infop);
void fn_80152728(png_structp, void*);
void fn_801528E0(png_structp, png_infop, u32, int);
void fn_801533E4(void*, void*);
void fn_801534D0(png_structp, void*);
void fn_80164420(void*);
u32 fn_800783F0(void*, u32, u32, void*);
void* memset(void*, int, unsigned long);
int memcmp(const void*, const void*, unsigned long);

static void png_default_read_data(png_structp png, u8* buf, u32 len);

void png_read_data(png_structp png, u8* buf, u32 len) {
    if (png->read_data_fn == 0) {
        png_error(png, "Call to NULL read function");
    } else {
        png->read_data_fn(png, buf, len);
    }
}

static void png_default_read_data(png_structp png, u8* buf, u32 len) {
    if (fn_800783F0(buf, 1, len, png->io_ptr) != len) {
        png_error(png, "Read Error");
    }
}

void png_set_read_fn(png_structp png, void* io_ptr, png_rw_ptr read_fn) {
    png->io_ptr = io_ptr;
    if (read_fn != 0) {
        png->read_data_fn = read_fn;
    } else {
        png->read_data_fn = png_default_read_data;
    }
    if (png->write_data_fn != 0) {
        png->write_data_fn = 0;
        png_warning(png, "It's an error to set both read_data_fn and write_data_fn in the ");
        png_warning(png, "same structure.  Resetting write_data_fn to NULL.");
    }
    png->f10c = 0;
}

void fn_80154B20(png_structp png) {
    png->transformations |= 0x400;
}

// Frees one info struct (fn_801528E0 with mask 0x4000) and the saved pointer.
void fn_801547A0(png_structp png, png_infop info, png_infop end) {
    png_error_ptr saved_error_fn = png->error_fn;
    png_error_ptr saved_warning_fn = png->warning_fn;
    void* saved_error_ptr = png->error_ptr;
    void* saved_mem = png->mem190;
    u32 i, count;

    if (info != 0) {
        fn_80152D08(png, info);
    }
    if (end != 0) {
        fn_80152D08(png, end);
    }
    fn_801534D0(png, png->zbuf);
    fn_801534D0(png, png->row_buf);
    fn_801534D0(png, png->prev_row);
    fn_801534D0(png, png->p160);
    fn_801534D0(png, png->p164);
    fn_801534D0(png, png->p124);
    fn_801534D0(png, png->p128);
    fn_801534D0(png, png->p12c);

    if (png->flags194 & 0x1000) {
        fn_80152728(png, png->unk_d4);
    }
    png->flags194 &= ~0x1000;
    if (png->flags194 & 0x2000) {
        fn_801534D0(png, png->p148);
    }
    png->flags194 &= ~0x2000;
    if (png->flags194 & 0x8) {
        fn_801534D0(png, png->p168);
    }
    png->flags194 &= ~0x8;

    if (png->p130 != 0) {
        count = 1u << (8 - png->bit_depth);
        for (i = 0; i < count; i++) {
            fn_801534D0(png, png->p130[i]);
        }
        fn_801534D0(png, png->p130);
    }
    if (png->p134 != 0) {
        count = 1u << (8 - png->bit_depth);
        for (i = 0; i < count; i++) {
            fn_801534D0(png, png->p134[i]);
        }
        fn_801534D0(png, png->p134);
    }
    if (png->p138 != 0) {
        count = 1u << (8 - png->bit_depth);
        for (i = 0; i < count; i++) {
            fn_801534D0(png, png->p138[i]);
        }
        fn_801534D0(png, png->p138);
    }
    fn_801534D0(png, png->p184);

    fn_80164420(png->zstream);
    memset(png, 0, 0x1B8);
    png->error_fn = saved_error_fn;
    png->warning_fn = saved_warning_fn;
    png->error_ptr = saved_error_ptr;
    png->mem190 = saved_mem;
}

// png_destroy_read_struct: frees the png struct and its info structs, zeroing the
// caller's pointers.
void fn_801546AC(png_structp* png_pp, png_infop* info_pp, png_infop* end_pp) {
    png_structp png = 0;
    png_infop info = 0;
    png_infop end = 0;
    void* saved_mem;

    if (png_pp != 0) {
        png = *png_pp;
    }
    if (info_pp != 0) {
        info = *info_pp;
    }
    if (end_pp != 0) {
        end = *end_pp;
    }
    saved_mem = (png != 0) ? png->mem190 : 0;
    fn_801547A0(png, info, end);
    if (info != 0) {
        fn_801528E0(png, info, 0x4000, -1);
        fn_801533E4(info, saved_mem);
        *info_pp = 0;
    }
    if (end != 0) {
        fn_801528E0(png, end, 0x4000, -1);
        fn_801533E4(end, saved_mem);
        *end_pp = 0;
    }
    if (png != 0) {
        fn_801533E4(png, saved_mem);
        *png_pp = 0;
    }
}

static u32 png_get_length(const u8* b) {
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | (u32)b[3];
}

void png_read_end(png_structp png, png_infop info) {
    u8 len_buf[4];
    u32 length;

    png_crc_finish(png, 0);
    do {
        png_read_data(png, len_buf, 4);
        length = png_get_length(len_buf);
        fn_80152748(png);
        fn_8015C510(png, png->chunk_name, 4);

        if (memcmp(png->chunk_name, "IHDR", 4) == 0) {
            fn_8015C9E4(png, info, length);
        } else if (memcmp(png->chunk_name, "IEND", 4) == 0) {
            png_handle_IEND(png, info, length);
        } else if (fn_80152D7C(png, png->chunk_name) != 0) {
            // critical chunk
            if (memcmp(png->chunk_name, "IDAT", 4) == 0) {
                if (length != 0 || (png->mode & 0x8)) {
                    png_error(png, "Too many IDAT's found");
                }
            } else {
                png->mode |= 0x8;
            }
            png_handle_unknown(png, info, length);
            if (memcmp(png->chunk_name, "PLTE", 4) == 0) {
                png->mode |= 0x2;
            }
        } else {
            // ancillary chunk
            if (memcmp(png->chunk_name, "IDAT", 4) == 0) {
                if (length != 0 || (png->mode & 0x8)) {
                    png_error(png, "Too many IDAT's found");
                }
                png_crc_finish(png, length);
            } else if (memcmp(png->chunk_name, "PLTE", 4) == 0) {
                fn_8015CC50(png, info, length);
            } else if (memcmp(png->chunk_name, "bKGD", 4) == 0) {
                fn_8015DF1C(png, info, length);
            } else if (memcmp(png->chunk_name, "cHRM", 4) == 0) {
                fn_8015D248(png, info, length);
            } else if (memcmp(png->chunk_name, "gAMA", 4) == 0) {
                fn_8015CEEC(png, info, length);
            } else if (memcmp(png->chunk_name, "hIST", 4) == 0) {
                fn_8015E140(png, info, length);
            } else if (memcmp(png->chunk_name, "oFFs", 4) == 0) {
                fn_8015E3DC(png, info, length);
            } else if (memcmp(png->chunk_name, "pCAL", 4) == 0) {
                fn_8015E4F0(png, info, length);
            } else if (memcmp(png->chunk_name, "sCAL", 4) == 0) {
                fn_8015E7A0(png, info, length);
            } else if (memcmp(png->chunk_name, "pHYs", 4) == 0) {
                fn_8015E2C8(png, info, length);
            } else if (memcmp(png->chunk_name, "sBIT", 4) == 0) {
                fn_8015D0A8(png, info, length);
            } else if (memcmp(png->chunk_name, "sRGB", 4) == 0) {
                fn_8015D7E4(png, info, length);
            } else if (memcmp(png->chunk_name, "sPLT", 4) == 0) {
                fn_8015DA7C(png, info, length);
            } else if (memcmp(png->chunk_name, "tEXt", 4) == 0) {
                png_handle_tEXt(png, info, length);
            } else if (memcmp(png->chunk_name, "tIME", 4) == 0) {
                fn_8015E980(png, info, length);
            } else if (memcmp(png->chunk_name, "tRNS", 4) == 0) {
                fn_8015DCA8(png, info, length);
            } else if (memcmp(png->chunk_name, "zTXt", 4) == 0) {
                png_handle_zTXt(png, info, length);
            } else {
                png_handle_unknown(png, info, length);
            }
        }
    } while ((png->mode & 0x10) == 0);
}

}  // extern "C"
