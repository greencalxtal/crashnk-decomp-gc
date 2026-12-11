// REL unit .text 0xD29E4..0xD2C70 (weapons: projectile spawn).
//
// fn_1_D29E4 clears +0xD8 through vtable slot 0x34 when the id argument still
// matches it. fn_1_D2A34 rebuilds the orientation block at self+0x70 from the
// angle constant 15648, allocates a 0x38-byte projectile from the
// lbl_1_bss_730 pool, fills its vtable chain (1D70, 1E1B0, 12588, 11118),
// position, the 4-float block from fn_1_D25C8, +0x1C from self+0xD8 and the
// +0xD4 byte, then gives it the +0x220/+0x224 radius through fn_1_E0280 and
// registers it. The 4-lane blocks are only partly initialised in retail (the
// orientation lanes 1..3 and the sin block are never read back), reproduced
// by leaving the same lanes unset.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d29e4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

struct Item;

struct Vtbl {
    u8 pad0[0x1C];
    Item* (*fn1C)(void* self, s32 size);  // 0x1C
    u8 pad20[0x14];
    void (*fn34)(void* self, s32 arg);    // 0x34
};

struct Obj {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
};

struct Self {
    u8 pad0[0x10];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    u8 pad1C[0x60 - 0x1C];
    f32 a60;       // 0x60
    u8 pad64[0x70 - 0x64];
    f32 a70;       // 0x70
    f32 a74;       // 0x74
    f32 a78;       // 0x78
    f32 a7C;       // 0x7C
    u8 pad80[0xD4 - 0x80];
    u8 bD4;        // 0xD4
    u8 padD5[3];
    u32 dD8;       // 0xD8
};

struct Item {
    void* owner;   // 0x00
    void* vt;      // 0x04
    u16 unk8;      // 0x08
    u8 padA[2];
    f32 x;         // 0x0C
    f32 y;         // 0x10
    f32 z;         // 0x14
    f32 radius;    // 0x18
    u32 unk1C;     // 0x1C
    f32 q0;        // 0x20
    f32 q1;        // 0x24
    f32 q2;        // 0x28
    f32 q3;        // 0x2C
    u8 b30;        // 0x30
    u8 pad31[3];
    u8 b34;        // 0x34
    u8 b35;        // 0x35
};

struct Mgr {
    u8 pad0[0x54];
    void* alloc;   // 0x54
};

struct Radius {
    u8 pad0[0x220];
    f32 r220;      // 0x220
    f32 r224;      // 0x224
};

// The rotation aggregate fn_1_5AF9C takes: the cos scalar at +0x0 and the
// sin-scaled axis at +0x10 (fn_1_5B004 reads the scalar and lanes 0..2 of the
// vector, i.e. +0x10..+0x18 of this struct).
struct Rotation {
    f32 scalar;    // 0x00
    f32 pad4[3];
    f32 vector[4]; // 0x10, the fourth word is never written
};

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_48F78;
extern Radius* lbl_1_bss_3ECE4;
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_11118[];
extern f32 lbl_1_rodata_15640;
extern f32 lbl_1_rodata_15644;
extern f64 lbl_1_rodata_15648;
extern f32 lbl_1_rodata_15650;

f64 cos(f64 x);
f64 sin(f64 x);
void fn_1_5AF9C(f32* out, f32* vector, Rotation* rotation);
void fn_1_D25C8(f32* out, f32* in);
void* fn_1_136A10(void* pool, s32 arg);
void fn_1_E0280(void* item, s32 arg, f32 radius);
void fn_1_1698D0(void* mgr, void* item);

void fn_1_D29E4(Obj* self, u32 id) {
    if (id == *(u32*)((u8*)self + 0xD8)) {
        self->vt->fn34(self, 0);
        *(u32*)((u8*)self + 0xD8) = 0;
    }
}

void fn_1_D2A34(Self* self) {
    f32 axis[4];
    f32 vec[8];
    f32 tmp[8];
    f32 block[4];
    Rotation rotation;

    vec[0] = self->a60;
    vec[4] = self->a70;
    vec[5] = self->a74;
    vec[6] = self->a78;
    vec[7] = self->a7C;

    axis[0] = lbl_1_rodata_15640;
    axis[1] = lbl_1_rodata_15644;
    axis[2] = lbl_1_rodata_15644;
    axis[3] = 0.0f;

    rotation.scalar = (f32)cos(lbl_1_rodata_15648);
    rotation.vector[0] = axis[0];
    rotation.vector[1] = axis[1];
    rotation.vector[2] = axis[2];
    rotation.vector[3] = axis[3];

    f32 s = (f32)sin(lbl_1_rodata_15648);
    rotation.vector[0] *= s;
    rotation.vector[1] *= s;
    rotation.vector[2] *= s;

    fn_1_5AF9C(tmp, vec, &rotation);

    u8 bD4 = self->bD4;
    u32 dD8 = self->dD8;
    fn_1_D25C8(block, vec);

    void* allocator = fn_1_136A10(((Mgr*)lbl_1_bss_730)->alloc, 1);
    Item* item = (*(Vtbl**)allocator)->fn1C(allocator, 0x38);
    if (item != 0) {
        item->owner = allocator;
        item->vt = lbl_1_data_1D70;
        item->unk8 = 8;
        item->vt = lbl_1_data_1E1B0;
        item->x = self->x;
        item->y = self->y;
        item->z = self->z;
        item->radius = lbl_1_rodata_15650;
        item->vt = lbl_1_data_12588;
        item->unk1C = dD8;
        item->q0 = block[0];
        item->q1 = block[1];
        item->q2 = block[2];
        item->q3 = block[3];
        item->b30 = bD4;
        item->vt = lbl_1_data_11118;
        item->b34 = 0;
        item->b35 = 0;
    }
    f32 radius = self->bD4 == 0 ? lbl_1_bss_3ECE4->r220
                               : lbl_1_bss_3ECE4->r224;
    fn_1_E0280(item, 0, radius);
    item->b35 = 1;
    fn_1_1698D0(lbl_1_bss_48F78, item);
}
}
