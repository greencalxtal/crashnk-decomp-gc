// REL unit .text 0xC26BC..0xC28A8 (weapons: the two hot tail functions of
// auto unit tu_0c1f24; fn_1_C1F24 stays auto).
//
// fn_1_C26BC (hot): pulls the position at +0x14..+0x1C towards the target by a
// scaled direction: the byte count argument is converted to float, divided by
// a constant and multiplied by the manager's +0x4E4 scale; the position
// length is normalised (retail's inlined frsqrte Newton) unless it is below
// the rodata threshold, the unit vector is scaled by 1/len, then either
// restored (when the step is longer than the vector) or scaled by the step,
// and subtracted from the position.
// fn_1_C2838 (hot): copies a descriptor into self: +8 -> +4, +0xC -> +8,
// +0x68 -> +0x10, +0x80/+0x84 -> +0x24/+0x28, and +4 through fn_1_53774 whose
// non-zero result becomes the +0x20 flag.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0c1f24.s. Every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct SelfC26 {
    u8 pad0[0x14];
    f32 x, y, z;  // 0x14
};

struct SelfC28 {
    u8 pad0[4];
    u32 f4;   // 0x04
    u32 f8;   // 0x08
    u8 padC[0x10 - 0xC];
    u8 b10;   // 0x10
    u8 pad11[0x20 - 0x11];
    u8 b20;   // 0x20
    u8 pad21[3];
    u32 f24;  // 0x24
    u32 f28;  // 0x28
};

struct DescC28 {
    u8 pad0[4];
    u32 f4;   // 0x04
    u32 f8;   // 0x08
    u32 fC;   // 0x0C
    u8 pad10[0x68 - 0x10];
    u8 b68;   // 0x68
    u8 pad69[0x80 - 0x69];
    u32 f80;  // 0x80
    u32 f84;  // 0x84
};

extern "C" {

#include "fake_tgmath.h"

extern void* lbl_1_bss_3ECE4;
extern const f32 lbl_1_rodata_15340;
extern const f32 lbl_1_rodata_15344;
extern const f32 lbl_1_rodata_15358;

s32 fn_1_53774(u32 v);

void fn_1_C26BC(SelfC26* self, s32 count) {
    f32 x = self->x;
    f32 y = self->y;
    f32 z = self->z;
    f32 len2 = x * x + y * y + z * z;
    f32 inv = len2;
    f32 step;
    f32 s;

    if (len2 > lbl_1_rodata_15344) {
        inv = sqrtf(len2); // the vector length, despite the name
    }
    step = ((f32)count / lbl_1_rodata_15340) *
           *(f32*)((char*)*(void**)&lbl_1_bss_3ECE4 + 0x4E4);
    s = lbl_1_rodata_15358 / inv;
    x *= s;
    y *= s;
    z *= s;
    if (step > inv) {
        x = self->x;
        y = self->y;
        z = self->z;
    } else {
        x *= step;
        y *= step;
        z *= step;
    }
    self->x -= x;
    self->y -= y;
    self->z -= z;
}

void fn_1_C2838(SelfC28* self, DescC28* desc) {
    self->f4 = desc->f8;
    self->f8 = desc->fC;
    self->b10 = desc->b68;
    self->b20 = fn_1_53774(desc->f4) != 0;
    self->f24 = desc->f80;
    self->f28 = desc->f84;
}

}  // extern "C"
