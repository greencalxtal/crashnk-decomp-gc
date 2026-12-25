// ig unit .text 0x800BF644-0x800BF6BC: two 2-pixels-per-byte
// packers.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
void fn_800BF644(igU8* dst, const igU8* src, igS32 count) {
    for (igS32 i = 0; i < count; i += 2) {
        igU32 v0 = src[0];
        igU32 v1 = src[1];
        src += 2;
        *dst++ = ((v0 << 2) & 0x30) | (v0 & 0xC0) | ((v1 >> 4) & 0xC) | ((v1 >> 2) & 3);
    }
}

void fn_800BF684(igU8* dst, const igU8* src, igS32 count) {
    for (igS32 i = 0; i < count; i += 2) {
        igU32 v0 = src[0];
        igU32 v1 = src[1];
        src += 2;
        *dst++ = ((v1 >> 4) & 0xF) | (v0 & 0xF0);
    }
}
}
