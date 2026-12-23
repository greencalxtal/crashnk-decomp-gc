// REL unit .text 0xC312C..0xC32D4 (weapons: effect emitter ctor/dtor, carved
// from auto/tu_0c312c; fn_1_C325C and the rest stay in the auto unit).
//
// fn_1_C312C stores the owner and the source object, the +0xC byte and the
// 0x20 at +0x10, installs the lbl_1_data_CC9C then lbl_1_data_11650 vtable at
// +0x4 and clears +0x14, then copies the source's +0xC/+0x10/+0x14 to
// +0x20..+0x28 (w = 15398), +0x20 to +0x30 and +0x30..+0x3C to +0x40..+0x4C
// (the dead 4-float frame block retail leaves at 0x10..0x1C is dropped).
// fn_1_C31D4 is the destructor: vtable 11650, fn_1_69010 on +0x14 through
// lbl_1_bss_16CB0, vtable CC9C and the conditional delete.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c312c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

struct Vtbl {
    u8 pad0[0x1C];
    void* (*fn1C)(void* self, u32 size);  // 0x1C
};

struct Src {
    u8 pad0[0xC];
    f32 fC;        // 0x0C
    f32 f10;       // 0x10
    f32 f14;       // 0x14
    u8 pad18[0x20 - 0x18];
    f32 f20;       // 0x20
    u8 pad24[0x30 - 0x24];
    f32 f30;       // 0x30
    f32 f34;       // 0x34
    f32 f38;       // 0x38
    f32 f3C;       // 0x3C
};

struct SelfC3 {
    void* f0;      // 0x00
    Vtbl* f4;      // 0x04
    void* f8;      // 0x08
    u8 bC;         // 0x0C
    u8 padD[3];
    u32 f10;       // 0x10
    void* f14;     // 0x14
    u8 pad18[8];
    f32 f20;       // 0x20
    f32 f24;       // 0x24
    f32 f28;       // 0x28
    f32 f2C;       // 0x2C
    f32 f30;       // 0x30
    u8 pad34[0xC];
    f32 f40;       // 0x40
    f32 f44;       // 0x44
    f32 f48;       // 0x48
    f32 f4C;       // 0x4C
};

extern "C" {
extern char lbl_1_data_CC9C[];
extern char lbl_1_data_11650[];
extern void* lbl_1_bss_16CB0;
extern f32 lbl_1_rodata_15398;

void fn_1_69010(void* mgr, void* handle);
void fn_80006E00(void* self);

void* fn_1_C312C(SelfC3* self, void* a2, Src* a3, u8 a4) {
    self->f0 = a2;
    self->f4 = (Vtbl*)lbl_1_data_CC9C;
    self->f8 = a3;
    self->bC = a4;
    self->f10 = 0x20;
    self->f4 = (Vtbl*)lbl_1_data_11650;
    self->f14 = 0;
    self->f20 = a3->fC;
    self->f24 = a3->f10;
    self->f28 = a3->f14;
    self->f2C = lbl_1_rodata_15398;
    self->f30 = a3->f20;
    self->f40 = a3->f30;
    self->f44 = a3->f34;
    self->f48 = a3->f38;
    self->f4C = a3->f3C;
    return self;
}

void* fn_1_C31D4(SelfC3* self, s16 count) {
    if (self != 0) {
        self->f4 = (Vtbl*)lbl_1_data_11650;
        if (self->f14 != 0)
            fn_1_69010(lbl_1_bss_16CB0, (void*)self->f14);
        if (self != 0)
            self->f4 = (Vtbl*)lbl_1_data_CC9C;
        if (count > 0)
            fn_80006E00(self);
    }
    return self;
}
}
