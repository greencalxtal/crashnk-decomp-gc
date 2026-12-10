// REL unit .text 0xCA9DC..0xCAB10 (weapons: spinning quaternion setup).
//
// fn_1_C2F54 runs for the object, then the angle arg is scaled by the two
// constants and the manager float at +0x40, and the orientation block at
// +0x20 is rebuilt from cos/sin of that angle around the axis
// (154D4, 154D4, 154D8) through fn_1_5AF9C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ca9dc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Mgr {
    u8 pad0[0x40];
    f32 unk40;     // 0x40
};

extern "C" {
extern Mgr* lbl_1_bss_3ECF0;
extern f32 lbl_1_rodata_154D0;
extern f32 lbl_1_rodata_154D4;
extern f32 lbl_1_rodata_154D8;
extern f32 lbl_1_rodata_154DC;

void fn_1_C2F54(void* self);
f32 cos(f32 x);
f32 sin(f32 x);
void fn_1_5AF9C(f32* out, f32* dst, f32* src);

void fn_1_CA9DC(void* self, s32 arg) {
    f32 angle;
    f32 axis[3];
    f32 q[4];
    f32 tmp[4];

    fn_1_C2F54(self);
    angle = lbl_1_rodata_154DC *
            (lbl_1_bss_3ECF0->unk40 * (lbl_1_rodata_154D0 * (f32)arg));
    axis[0] = lbl_1_rodata_154D4;
    axis[1] = lbl_1_rodata_154D4;
    axis[2] = lbl_1_rodata_154D8;
    q[0] = cos(angle);
    q[1] = axis[0] * sin(angle);
    q[2] = axis[1] * sin(angle);
    q[3] = axis[2] * sin(angle);
    tmp[0] = 0.0f;
    tmp[1] = 0.0f;
    tmp[2] = 0.0f;
    tmp[3] = 0.0f;
    fn_1_5AF9C(tmp, (f32*)((u8*)self + 0x20), q);
}
}
