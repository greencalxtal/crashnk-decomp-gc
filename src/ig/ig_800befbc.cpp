// ig unit .text 0x800BEFBC-0x800BF624: pixel format converters and
// their selector. Converters that may widen in place run from the last pixel.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
void fn_800CCD74();
void fn_800CCE18();
}

// Palette used by fn_800BF094.
struct igPalette {
    igU8 _00[0xC];
    igS32 _0C; // highest index
    igU8 _10[4];
    igU32* _14; // entries
    igU8 _18[4];
    igU8 _1C;
};

extern "C" {
void fn_800BF0F0(igU32* dst, const igU16* src, igS32 count);
void fn_800BF13C(igU8* dst, const igU16* src, igS32 count);
void fn_800BF18C(igU32* dst, const igU16* src, igS32 count);
void fn_800BF328(igU16* dst, const igU8* src, igS32 count);
void fn_800BF394(igU16* dst, const igU32* src, igS32 count);
void fn_800BF4C4(igU16* dst, const igU32* src, igS32 count);
void fn_800BF51C(igU16* dst, const igU8* src, igS32 count);
void fn_800BF55C(igU8* dst, const igU16* src, igS32 count);

// Returns the converter for a format; flag selects the second variant.
void* fn_800BEFBC(void* a, void* b, igS32 format, igU8 flag) {
    switch (format) {
    case 2:
        return flag ? (void*)fn_800BF51C : (void*)fn_800BF55C;
    case 8:
        return flag ? (void*)fn_800BF0F0 : (void*)fn_800BF394;
    case 10:
        return flag ? (void*)fn_800BF13C : (void*)fn_800BF328;
    case 9:
        return flag ? (void*)fn_800BF18C : (void*)fn_800BF4C4;
    case 0x10001:
        return flag ? (void*)fn_800CCE18 : (void*)fn_800CCD74;
    }
    return 0;
}

void fn_800BF094(igU32* dst, const igU8* src, igS32 count, igPalette* palette) {
    palette->_1C = 1;
    igU32* table = palette->_14;
    igS32 max = palette->_0C;
    igU32* d = dst + count - 1;
    const igU8* s = src + count - 1;
    for (igS32 i = 0; i < count; i++) {
        igS32 index = *s;
        if (index >= max)
            index = max;
        *d = table[index];
        d -= 1;
        s--;
    }
}

void fn_800BF0F0(igU32* dst, const igU16* src, igS32 count) {
    igU32* d = dst + count - 1;
    const igU16* s = src + count - 1;
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *s;
        *d = ((v << 9) & 0x00F80000) | ((v << 16) & 0x80000000) | ((v << 6) & 0xF800) | ((v << 3) & 0xF8);
        d -= 1;
        s--;
    }
}

void fn_800BF13C(igU8* dst, const igU16* src, igS32 count) {
    igU8* d = dst + count * 3 - 3;
    const igU16* s = src + count - 1;
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *s;
        d[0] = (v & 0x1F) << 3;
        d[1] = (v >> 3) & 0xFC;
        d[2] = (v >> 8) & 0xF8;
        d -= 3;
        s--;
    }
}

void fn_800BF18C(igU32* dst, const igU16* src, igS32 count) {
    igU32* d = dst + count - 1;
    const igU16* s = src + count - 1;
    for (igS32 i = 0; i < count; i++) {
        // every 4-bit channel is widened to 8 bits
        igU32 v = *s;
        *d = ((((v >> 12) & 0xF) * 0x11) << 24) | ((((v >> 8) & 0xF) * 0x11) << 16) |
             ((((v >> 4) & 0xF) * 0x11) << 8) | ((v & 0xF) * 0x11);
        d -= 1;
        s--;
    }
}

void fn_800BF1FC(igU16* dst, const igU16* src, igS32 count) {
    igU16* d = dst + count - 1;
    const igU16* s = src + count - 1;
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *s;
        igU32 a = (v >> 12) & 0xF;
        if (a >= 0xD) {
            // opaque: RGB555 with the channels widened from 4 to 5 bits
            igU32 r = ((v >> 7) & 0x1E) | ((v >> 11) & 1);
            igU32 g = ((v >> 3) & 0x1E) | ((v >> 7) & 1);
            igU32 b = ((v << 1) & 0x1E) | ((v >> 3) & 1);
            *d = 0x8000 | (r << 10) | (g << 5) | b;
        } else {
            *d = (v & 0x0FFF) | ((a << 11) & 0x7000);
        }
        d -= 1;
        s--;
    }
}

void fn_800BF280(igU32* dst, const igU8* src, igS32 count, const igU8* alpha) {
    igU32 a = 0xFF000000;
    if (alpha != 0)
        a = *alpha << 24;
    igU32* d = dst + count - 1;
    const igU8* s = src + count * 3 - 3;
    for (igS32 i = 0; i < count; i++) {
        *d = a | (s[0] << 16) | (s[1] << 8) | s[2];
        d -= 1;
        s -= 3;
    }
}

void fn_800BF2EC(igU16* dst, const igU8* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        *dst = 0x8000 | ((src[2] >> 3) & 0x1F) | ((src[1] << 2) & 0x3E0) | ((src[0] << 7) & 0x7C00);
        dst += 1;
        src += 3;
    }
}

void fn_800BF328(igU16* dst, const igU8* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        *dst = ((src[1] << 3) & 0x7E0) | ((src[0] << 8) & 0xF800) | ((src[2] >> 3) & 0x1F);
        dst += 1;
        src += 3;
    }
}

void fn_800BF360(igU8* dst, const igU32* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *src;
        dst[0] = v >> 16;
        dst[1] = v >> 8;
        dst[2] = v;
        dst += 3;
        src += 1;
    }
}

void fn_800BF394(igU16* dst, const igU32* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *src;
        *dst = ((v << 7) & 0x7C00) | ((v >> 16) & 0x8000) | ((v >> 6) & 0x3E0) | ((v >> 19) & 0x1F);
        dst += 1;
        src += 1;
    }
}

void fn_800BF3C8(igU16* dst, const igU16* src, igS32 count) {
    igU16* d = dst + count - 1;
    const igU16* s = src + count - 1;
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *s;
        if (v & 0x8000)
            *d = v;
        else
            *d = ((v >> 2) & 0x0F00) | ((v >> 1) & 0xF0) | (v & 0xF);
        d -= 1;
        s--;
    }
}

void fn_800BF41C(igU16* dst, const igU8* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        *dst = 0x8000 | ((src[2] >> 3) & 0x1F) | ((src[1] << 2) & 0x3E0) | ((src[0] << 7) & 0x7C00);
        dst += 1;
        src += 3;
    }
}

void fn_800BF458(igU16* dst, const igU32* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *src;
        igU32 a = v >> 29;
        if (a == 7)
            *dst = 0x8000 | ((v >> 9) & 0x7C00) | ((v >> 6) & 0x3E0) | ((v >> 3) & 0x1F);
        else
            *dst = ((v >> 12) & 0x0F00) | (a << 12) | ((v >> 8) & 0xF0) | ((v >> 4) & 0xF);
        dst += 1;
        src += 1;
    }
}

void fn_800BF4B0(void* dst, const void* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
    }
}

void fn_800BF4C4(igU16* dst, const igU32* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *src;
        igU32 a = v >> 24;
        igU32 m = (v >> 23) & 0x1FE;
        // retail: an alpha of 128 or more is inverted before it is packed
        if (v & 0x80000000)
            m = ~(a & 0xFF) << 1;
        *dst = ((m << 8) & 0xF000) | ((v >> 12) & 0x0F00) | ((v >> 8) & 0xF0) | ((v >> 4) & 0xF);
        dst += 1;
        src += 1;
    }
}

void fn_800BF51C(igU16* dst, const igU8* src, igS32 count) {
    igU16* d = dst + count - 1;
    const igU8* s = src + count - 1;
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *s;
        *d = ((v & 0xF) << 4) | ((v << 7) & 0x7800);
        d -= 1;
        s--;
    }
}

void fn_800BF55C(igU8* dst, const igU16* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *src;
        *dst = ((v >> 4) & 0xF) | ((v >> 8) & 0xF0);
        dst += 1;
        src += 1;
    }
}

void fn_800BF588(igU32* dst, const igU16* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *src;
        *dst = (v << 16) | ((v << 8) & 0xFF00) | (v & 0xFF);
        dst += 1;
        src += 1;
    }
}

void fn_800BF5B8(igU8* dst, const igU16* src, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        igU32 v = *src;
        *dst = ((v >> 8) & 0xF0) | ((v >> 4) & 0xF);
        dst += 1;
        src += 1;
    }
}

void fn_800BF5E4(igU8* dst, const igU16* src, igS32 count) {
    for (igS32 i = 0; i < count; i += 2) {
        igU32 v0 = src[0];
        igU32 v1 = src[1];
        src += 2;
        *dst++ = ((v0 >> 8) & 0xC0) | ((v0 >> 2) & 0x30) | ((v1 >> 6) & 3) | ((v1 >> 12) & 0xC);
    }
}
}
