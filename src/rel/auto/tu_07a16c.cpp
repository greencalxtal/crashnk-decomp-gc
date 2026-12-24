// main_rel unit .text 0x7A16C-0x7A1FC
#include "dolphin/types.h"
// AI difficulty: scaled value from the global difficulty curve, and the
// clamped 0..8 index of the object at 0x7A1FC (fn_1_7A1FC lookup).

extern "C" void* lbl_1_bss_1E0A4;

extern "C" f32 fn_1_7C768(void* v);
extern "C" void* fn_1_7A1FC(void* self);
extern "C" s32 fn_1_57474(void* o);

// Returns value * self->0x74 + self->0x70, with value from the global curve.
extern "C" f32 fn_1_7A16C(void* self) {
    f32 v = fn_1_7C768(lbl_1_bss_1E0A4);
    f32 a = *(f32*)((char*)self + 0x74);
    f32 b = *(f32*)((char*)self + 0x70);
    return a * v + b;
}

extern "C" s32 fn_1_7A1B0(void* self) {
    s32 r = 9;
    void* p = fn_1_7A1FC(self);
    if (p != 0) {
        r = fn_1_57474(p);
    }
    if (r > 8) {
        r = 0;
    }
    return r;
}
