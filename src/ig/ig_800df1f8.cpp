// Engine unit .text 0x800DF1F8-0x800DF2EC (fn_800DF1F8): resizes the per-item
// array at +0x4C (64 bytes per item) when needed, then initialises each item
// through fn_800A82D4 / fn_800A6EE0 / fn_800A6750 and bumps the counter at +0x48.
// Equivalent: the paired-single register save (psq_st) of the retail code is
// dropped; the float constant is read as a plain float.
#include "ig/ig_object.h"

extern "C" {
extern const float lbl_801E7470;
void fn_8005A814(void* self, void* block);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_800A82D4(void* out, void* a, void* b);
void fn_800A6EE0(void* m, void* v);
void fn_800A6750(void* p);
}

extern "C" void fn_800DF1F8(igU8* self, igS32 n, igU8* src) {
    *(igS32*)(self + 0x44) = n;
    *(void**)(self + 0x50) = src;
    if ((igU32)n > *(igU32*)(self + 0x54)) {
        if (*(void**)(self + 0x4C)) {
            fn_8005A814(self, *(void**)(self + 0x4C));
            *(void**)(self + 0x4C) = 0;
        }
        *(void**)(self + 0x4C) = fn_8005A688(self, n << 6, 0x10);
        *(igS32*)(self + 0x54) = n;
    }
    igU8* item = (igU8*)*(void**)(self + 0x4C);
    float f = lbl_801E7470;
    for (igS32 i = 0; i < n; i++) {
        igU32 pos[4];
        float v[3] = {f, f, f};
        fn_800A82D4(pos, item, *(igU8**)(self + 0x50) + i * 0x40);
        fn_800A6EE0(item, v);
        fn_800A6750(item);
        item += 0x40;
    }
    *(igS32*)(self + 0x48) += 1;
}
