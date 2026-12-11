// REL unit .text 0xCA638..0xCA77C (weapons: spinning orientation update).
//
// fn_1_CA638 scales a counter from lbl_1_bss_84C0 (+4 -> +8) by 0.001 and the
// manager float at lbl_1_bss_3ECF0+0x40, takes cos/sin of half of that angle
// and builds the axis (0, 0, 1) block that fn_1_5AF9C applies to the
// orientation at self+0x40; fn_1_C3B54 then updates the object. The 4-lane
// blocks are only partly initialised in retail (lanes 1..3 of the cos block
// and lane 3 of the axis are read uninitialised from the frame), reproduced
// here by leaving the same lanes unset.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ca638.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;
typedef double f64;

struct Mgr {
    u8 pad0[0x40];
    f32 unk40;     // 0x40
};

struct Counter {
    u8 pad0[4];
    void* sub;     // 0x04
};

struct Sub {
    u8 pad0[8];
    s32 value;     // 0x08
};

extern "C" {
extern void* lbl_1_bss_84C0;
extern Mgr* lbl_1_bss_3ECF0;
extern f32 lbl_1_rodata_154B0;
extern f32 lbl_1_rodata_154B4;
extern f32 lbl_1_rodata_154B8;
extern f32 lbl_1_rodata_154BC;

f64 cos(f64 x);
f64 sin(f64 x);
void fn_1_5AF9C(f32* out, f32* vector, f32* other);
void fn_1_C3B54(void* self);

void fn_1_CA638(void* self) {
    f32 axis[4];
    f32 q[8];
    f32 out[8];

    axis[0] = lbl_1_rodata_154B4;
    axis[1] = lbl_1_rodata_154B4;
    axis[2] = lbl_1_rodata_154B8;

    s32 n = ((Sub*)((Counter*)lbl_1_bss_84C0)->sub)->value;
    f32 step = lbl_1_rodata_154B0 * (f32)n;
    f32 angle = lbl_1_rodata_154BC * (lbl_1_bss_3ECF0->unk40 * step);

    q[0] = (f32)cos(angle);
    q[4] = axis[0];
    q[5] = axis[1];
    q[6] = axis[2];
    q[7] = axis[3];

    f32 s = (f32)sin(angle);
    q[4] *= s;
    q[5] *= s;
    q[6] *= s;

    fn_1_5AF9C(out, (f32*)((u8*)self + 0x40), q);
    fn_1_C3B54(self);
}
}
