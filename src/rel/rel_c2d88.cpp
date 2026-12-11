// REL unit .text 0xC2D88..0xC2EE8 (weapons: orientation object constructor).
//
// Stores the owner at +0, the final vtable at +4 (the two base vtables
// written before it are dead stores, no call happens in between), the u16 at
// +8, the float constant at +0xC/+0x10/+0x14, zero at +0x1C, then builds the
// orientation from the global 4-float axis at lbl_1_bss_68C50 and the angle
// constant at lbl_1_rodata_15380: +0x20 = cos(angle), +0x30..+0x38 =
// axis.xyz * sin(angle), +0x3C = axis.w.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c2d88.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef float f32;
typedef double f64;

struct Orient {
    void* unk0;    // 0x00
    void* vt;      // 0x04
    u16 unk8;      // 0x08
    u8 padA[2];
    f32 unkC;      // 0x0C
    f32 unk10;     // 0x10
    f32 unk14;     // 0x14
    u32 unk18;     // 0x18
    u32 unk1C;     // 0x1C
    f32 unk20;     // 0x20
    u8 pad24[0xC];
    f32 unk30;     // 0x30
    f32 unk34;     // 0x34
    f32 unk38;     // 0x38
    f32 unk3C;     // 0x3C
};

extern "C" {
extern void* lbl_1_data_11630;
extern f32 lbl_1_rodata_15378;
extern f64 lbl_1_rodata_15380;
extern f32 lbl_1_bss_68C50[4];

f64 cos(f64 x);
f64 sin(f64 x);

void* fn_1_C2D88(Orient* self, void* owner, u16 flags) {
    f32 axis[4];
    f32 c;
    f32 s;

    self->unk0 = owner;
    self->vt = &lbl_1_data_11630;
    self->unk8 = flags;
    self->unkC = lbl_1_rodata_15378;
    self->unk10 = lbl_1_rodata_15378;
    self->unk14 = lbl_1_rodata_15378;
    self->unk1C = 0;
    axis[0] = lbl_1_bss_68C50[0];
    axis[1] = lbl_1_bss_68C50[1];
    axis[2] = lbl_1_bss_68C50[2];
    axis[3] = lbl_1_bss_68C50[3];
    c = (f32)cos(lbl_1_rodata_15380);
    s = (f32)sin(lbl_1_rodata_15380);
    self->unk20 = c;
    self->unk30 = axis[0] * s;
    self->unk34 = axis[1] * s;
    self->unk38 = axis[2] * s;
    self->unk3C = axis[3];
    return self;
}
}
