// REL unit .text 0xC65E4..0xC6718 (weapons: orientation spin).
//
// fn_1_C65E4 spins the orientation at +0x20: the argument is scaled by
// 15420, the manager float at +0x94 and 1542C, and the angle's cos and sin
// build a rotation (scalar first, axis * sin 16 bytes later) from the axis
// (15424, 15424, 15428) that is passed to fn_1_5AF9C. The result in the local
// output buffer is not used, as in retail.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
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
    u8 pad0[0x94];
    f32 f94;       // 0x94
};

struct Rotation {
    f32 scalar;    // 0x00
    f32 pad4[3];
    f32 vector[4]; // 0x10, the fourth word is never written
};

extern "C" {
extern Mgr* lbl_1_bss_3ECF0;
extern f32 lbl_1_rodata_15420;
extern f32 lbl_1_rodata_15424;
extern f32 lbl_1_rodata_15428;
extern f32 lbl_1_rodata_1542C;

void fn_1_C2F54(void* self);
void fn_1_5AF9C(f32* out, f32* orientation, Rotation* rotation);
f64 cos(f64 x);
f64 sin(f64 x);

void fn_1_C65E4(void* self, s32 arg) {
    f32 axis[4];
    f32 out[8];
    Rotation rotation;

    fn_1_C2F54(self);

    axis[0] = lbl_1_rodata_15424;
    axis[1] = lbl_1_rodata_15424;
    axis[2] = lbl_1_rodata_15428;

    f32 angle = lbl_1_rodata_1542C *
                (lbl_1_bss_3ECF0->f94 * (lbl_1_rodata_15420 * (f32)arg));

    rotation.scalar = (f32)cos(angle);
    rotation.vector[0] = axis[0];
    rotation.vector[1] = axis[1];
    rotation.vector[2] = axis[2];
    rotation.vector[3] = axis[3];

    f32 s = (f32)sin(angle);
    rotation.vector[0] *= s;
    rotation.vector[1] *= s;
    rotation.vector[2] *= s;

    fn_1_5AF9C(out, (f32*)((u8*)self + 0x20), &rotation);
}
}
