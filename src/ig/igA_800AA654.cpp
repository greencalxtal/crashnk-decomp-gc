// Engine unit .text 0x800AA654..0x800AA784: interval test with a matrix
// rebuild, scale-and-translate of a point and the double-transform helper
// (3 functions). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU8 u8;

struct S {
    u8 _00[8];
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
};

extern "C" {
extern f32 lbl_801E7038;
extern void fn_800A156C(void* src, f32* out);
extern void fn_800B1144(void* out, f32* m, s32 count);
extern void fn_800AA618(void* dst, f32* v);
}

extern "C" void fn_800AA654(void* out, S* src) {
    if (src->f08 <= src->f14) {
        f32 buf[16];
        fn_800A156C(src, buf);
        fn_800B1144(out, buf, 8);
    }
}

extern "C" void fn_800AA6A8(S* dst, S* src) {
    if (src->f14 >= lbl_801E7038) {
        f32 v[3];
        v[0] = src->f08 + src->f14 * dst->f08;
        v[1] = src->f0C + src->f14 * dst->f0C;
        v[2] = src->f10 + src->f14 * dst->f10;
        fn_800AA618(dst, v);
    }
}

extern "C" void fn_800AA710(S* dst, S* src) {
    f32 v[3];
    v[0] = src->f08 + src->f20 * src->f14;
    v[1] = src->f0C + src->f20 * src->f18;
    v[2] = src->f10 + src->f20 * src->f1C;
    fn_800AA618(dst, &src->f08);
    fn_800AA618(dst, v);
}

#ifndef PORT
// 0x800AA784: forwards to the skinning helper.
extern "C" {
extern void fn_800A9C14(void*, void*);
}

extern "C" void fn_800AA784(void* self, void* arg) {
    fn_800A9C14(self, arg);
}

// 0x800AA7A4: empty.
extern "C" void fn_800AA7A4() {}
#endif
