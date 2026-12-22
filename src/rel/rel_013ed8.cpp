// REL unit .text 0x13ED8..0x14184 (Boot, shell, track loading): fn_1_13ED8
// is a segment query against the collision/world object at
// (*lbl_1_bss_60E68)+0x74.
//
// From the retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_013ed8.s):
//  - r3 = segment start xyz, r4 = segment end xyz, f1 = mode value, r5 =
//    pass-through argument (r7 of the callee), r6 = output position.
//  - Both points are widened to 4-vectors with w = 1.0f at stack 0x90 (start)
//    and 0x80 (end); the rest of the stack copies are dead stores.
//  - f1 > 0.0f: fn_1_233D10(world, start4, end4, 1, r5). Retail first builds
//    the normalised end-start direction (frsqrte/Newton sqrt of the squared
//    length, divide when the length is nonzero) but never passes it to the
//    call, so it is dead here too.
//  - f1 <= 0.0f: fn_1_232BAC(world, start4, end4, 1, r5).
//  - When the callee returns nonzero the world object's xyz at +0x30..+0x38
//    is copied to out[0..2].
//  - The callee's u8 result is still in r3 on return and fn_1_16B5C tests it.
// Retail dead stores (0x20/0x24/0x28, 0x14/0x18/0x1C of the frame) are not
// reproduced.
//
// Flags (cflags_rel, GC/2.7): -O4 -inline auto -fp hardware.

#include "fake_tgmath.h"

typedef float f32;
typedef unsigned char u8;

extern "C" void* lbl_1_bss_60E68;
extern "C" u8 fn_1_232BAC(void* world, f32* start, f32* end, int a, void* b);
extern "C" u8 fn_1_233D10(void* world, f32* start, f32* end, int a, void* b);

extern "C" u8 fn_1_13ED8(f32* start, f32* end, f32 mode, void* arg, f32* out) {
    f32 s4[4];
    f32 e4[4];
    f32 dir[4];
    s4[0] = start[0];
    s4[1] = start[1];
    s4[2] = start[2];
    s4[3] = 1.0f;
    e4[0] = end[0];
    e4[1] = end[1];
    e4[2] = end[2];
    e4[3] = 1.0f;

    char* world = *(char**)((char*)lbl_1_bss_60E68 + 0x74);
    u8 hit;
    if (mode > 0.0f) {
        dir[0] = e4[0] - s4[0];
        dir[1] = e4[1] - s4[1];
        dir[2] = e4[2] - s4[2];
        f32 len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            dir[0] *= inv;
            dir[1] *= inv;
            dir[2] *= inv;
        }
        hit = fn_1_233D10(world, s4, e4, 1, arg);
    } else {
        hit = fn_1_232BAC(world, s4, e4, 1, arg);
    }
    if (hit) {
        f32* p = (f32*)(*(char**)((char*)lbl_1_bss_60E68 + 0x74));
        out[0] = p[0x30 / 4];
        out[1] = p[0x34 / 4];
        out[2] = p[0x38 / 4];
    }
    return hit;
}
