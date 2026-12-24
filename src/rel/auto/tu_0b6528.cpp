// REL unit .text 0xB6528..0xB6774: fn_1_B6528 copies or recomputes an object's 4x3 blocks
// and calls fn_1_B6650 for the scaled blend; fn_1_B6650 blends two vectors and calls fn_800AB678.
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern f32 lbl_1_rodata_15100;
extern f32 lbl_1_rodata_15104;
extern "C" void fn_1_B5D3C(char* self);
extern "C" void fn_800AB678(void* a, void* b, void* c, f32 d);

extern "C" void fn_1_B6650(char* unused, f32* A, f32* B, f32* C, f32* D, f32* E, f32* F) {
    f32 s = lbl_1_rodata_15100;
    for (s32 i = 0; i < 3; i++) {
        A[i] = A[i] * s;
    }
    for (s32 i = 0; i < 3; i++) {
        C[i] = B[i] * s + A[i];
    }
    for (s32 i = 0; i < 4; i++) {
        F[i] = E[i];
    }
    fn_800AB678(F, F, D, lbl_1_rodata_15104);
}

extern "C" void fn_1_B6528(char* self) {
    fn_1_B5D3C(self);
    char* obj = *(char**)(self + 8);
    if (*(u8*)(self + 0x38) != 0) {
        *(u8*)(self + 0x38) = 0;
        *(f32*)(self + 0x1C) = *(f32*)(obj + 0xC);
        *(f32*)(self + 0x20) = *(f32*)(obj + 0x10);
        *(f32*)(self + 0x24) = *(f32*)(obj + 0x14);
        *(f32*)(self + 0x28) = *(f32*)(obj + 0x54);
        *(f32*)(self + 0x2C) = *(f32*)(obj + 0x58);
        *(f32*)(self + 0x30) = *(f32*)(obj + 0x5C);
        *(f32*)(self + 0x34) = *(f32*)(obj + 0x60);
    } else {
        f32 A[3] = {*(f32*)(obj + 0xC), *(f32*)(obj + 0x10), *(f32*)(obj + 0x14)};
        f32 B[3] = {*(f32*)(self + 0x1C), *(f32*)(self + 0x20), *(f32*)(self + 0x24)};
        f32 D[4] = {*(f32*)(obj + 0x54), *(f32*)(obj + 0x58), *(f32*)(obj + 0x5C), *(f32*)(obj + 0x60)};
        f32 E[4] = {*(f32*)(self + 0x28), *(f32*)(self + 0x2C), *(f32*)(self + 0x30), *(f32*)(self + 0x34)};
        fn_1_B6650(self, A, B, (f32*)(self + 0x1C), D, E, (f32*)(self + 0x28));
    }
}
