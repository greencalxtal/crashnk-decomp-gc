// Engine unit .text 0x800BEA10..0x800BEB64: in-place 16-bit pixel converters.
// Pixels are addressed as bytes, so the code does not depend on the host order.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

// Little endian 16-bit pixels to big endian with the channels rearranged.
extern "C" void fn_800BEA10(void* self, igU8* p, igS32 n, igS32* state) {
    igS32 i;
    if (*state == 100) {
        for (i = 0; i < n; i++, p += 2) {
            igU32 v = (p[1] << 8) | p[0];
            igU16 out = (igU16)((v >> 1) | (v << 15));
            p[1] = (igU8)out;
            p[0] = (igU8)(out >> 8);
        }
    } else {
        for (i = 0; i < n; i++, p += 2) {
            igU32 v = (p[1] << 8) | p[0];
            igU16 out = (igU16)(((v << 1) & 0x7C0) | ((v >> 9) & 0x3E) | ((v << 11) & 0xF800) | ((v >> 15) & 1));
            p[1] = (igU8)out;
            p[0] = (igU8)(out >> 8);
        }
    }
}

// Rotates the nibbles of big endian 16-bit pixels. Both cases of the retail code
// compute the same value.
extern "C" void fn_800BEAA4(void* self, igU8* p, igS32 n, igS32* state) {
    igS32 i;
    if (*state == 100) {
        for (i = 0; i < n; i++, p += 2) {
            igU32 v = (p[0] << 8) | p[1];
            igU16 out = (igU16)(((v << 4) & 0xF00) | ((v << 12) & 0xF000) | ((v >> 4) & 0xF0) | ((v >> 12) & 0xF));
            p[0] = (igU8)(out >> 8);
            p[1] = (igU8)out;
        }
    } else {
        for (i = 0; i < n; i++, p += 2) {
            igU32 v = (p[0] << 8) | p[1];
            igU16 out = (igU16)(((v >> 4) & 0xF0) | ((v >> 12) & 0xF) | ((v << 4) & 0xF00) | ((v << 12) & 0xF000));
            p[0] = (igU8)(out >> 8);
            p[1] = (igU8)out;
        }
    }
}

// Swaps the two bytes of each 16-bit pixel (through a 16-bit value).
extern "C" void fn_800BEB30(void* self, igU8* p, igS32 n) {
    for (igS32 i = 0; i < n; i++, p += 2) {
        igU32 v = (p[1] << 8) | p[0];
        p[1] = (igU8)v;
        p[0] = (igU8)(v >> 8);
    }
}
