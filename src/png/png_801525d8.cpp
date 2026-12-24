// DOL unit .text 0x801525D8..0x80152728: libpng 1.0.x png_set_sig_bytes (fn_801525D8),
// png_check_sig (fn_8015262C) and the zlib-style allocator fn_801526AC.
//
// Equivalent, not byte-matched: fn_8015262C compares against a static copy of the
// PNG signature (retail loads two words from sda into a stack buffer).

typedef unsigned char u8;
typedef unsigned long u32;
typedef long s32;

struct png_struct_def {
    u8 pad_00[0xEC];
    u8 sig_bytes;                  // 0xEC
};
typedef png_struct_def* png_structp;

extern "C" {
extern "C" {
void png_error(png_structp, const char*);
void* fn_8015342C(void* png, u32 size);
void* memset(void*, int, unsigned long);
int memcmp(const void*, const void*, unsigned long);
}

static const u8 png_sig[8] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};

void fn_801525D8(png_structp png, s32 num) {
    if (num > 8) {
        png_error(png, "Too many bytes for PNG signature.");
    }
    png->sig_bytes = (u8)(num & ~(num >> 31));
}

int fn_8015262C(const u8* sig, u32 start, u32 num) {
    if (num > 8) {
        num = 8;
    } else if (num < 1) {
        return 0;
    }
    if (start > 7) {
        return 0;
    }
    if (start + num > 8) {
        num = 8 - start;
    }
    return memcmp(sig + start, png_sig + start, num);
}

void* fn_801526AC(void* opaque, u32 items, u32 size) {
    u32 n = items * size;
    u8* p = (u8*)fn_8015342C(opaque, n);
    if (n > 0x8000) {
        memset(p, 0, 0x8000);
        memset(p + 0x8000, 0, n - 0x8000);
    } else {
        memset(p, 0, n);
    }
    return p;
}

}  // extern "C"
