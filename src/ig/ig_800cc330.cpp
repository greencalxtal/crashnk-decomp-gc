// ig unit .text 0x800CC330-0x800CC3D0
// Engine unit (1 function): interleaves two 16-byte streams from +0x34 into dst,
// 32 bytes per step, with the stream pointers advanced by 8 * (width / 4).
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);

extern "C" void fn_800CC330(void* self, igU8* dst) {
    igS32 w = FLD(igS32, self, 0x8) >> 2;
    igS32 rows = FLD(igS32, self, 0xC) >> 2;
    igU8* a = FLD(igU8*, self, 0x34);
    igU8* b = a + ((igU32)w << 3);
    igS32 step = w << 3;
    for (igS32 r = 0; r < rows; r += 2) {
        if (w > 0) {
            igU32 iters = ((igU32)(w + 1)) >> 1;
            for (igU32 i = 0; i < iters; i++) {
                memcpy(dst, a, 16);
                memcpy(dst + 16, b, 16);
                a += 16;
                b += 16;
                dst += 32;
            }
        }
        a += step;
        b += step;
    }
}
