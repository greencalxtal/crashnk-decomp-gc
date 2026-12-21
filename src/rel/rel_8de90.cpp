// REL unit .text 0x8DE90..0x8DF14 (from tu_08c68c, census cold, Kart physics).
//
// fn_1_8DE90(self, dt): the vertical (or suspension) travel clamp. It takes
// the float at self+0x550, subtracts dt, and resets it to zero when the
// result lands at or below zero or when the state gates at self+0x4C8,
// self+0x3E0 and self+0x490 say so.
//
// Field offsets were read from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_08c68c.s). The zero constant is the
// 0.0f in .rodata (lbl_1_rodata_14AD0), which equiv_8bc78.cpp also uses.
// The code matches 100%; Equivalent because the literal emits its own .rodata.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))

extern "C" void fn_1_8DE90(void* self, f32 dt) {
    if (F32(self, 0x550) <= dt) {
        F32(self, 0x550) = 0.0f;
        return;
    }
    F32(self, 0x550) = F32(self, 0x550) - dt;
    if (F32(self, 0x4C8) > 0.0f) {
        s32 t = S32(self, 0x3E0);
        if (t != 7 && t != 9) {
            u8 keep = 0;
            if (t == 4) {
                if (F32(self, 0x490) > 0.0f) {
                    keep = 1;
                }
            }
            if (keep == 0) {
                return;
            }
        }
    }
    F32(self, 0x550) = 0.0f;
}
