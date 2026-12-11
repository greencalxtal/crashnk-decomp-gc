// REL unit .text 0xBE0D0..0xBE768 (weapons: projectile trail spawn).
//
// fn_1_BE0D0 activates the object: if +0xB4 or +0xB5 is set it only claims
// the +0x94 latch; otherwise, when the latch was newly claimed, it builds the
// trail rotation from the owner transform (m40 at +0x40 of the local vector,
// m50..m5C at +0x10.. of the rotation) and cos/sin of the constant 152E8,
// allocates the 0x34-byte item (vtable chain 1D70/1E1B0/12588/114B4, u16 9 at
// +0x8, +0x18 = 152D0, +0x1C from self+0x40, +0x20 block from fn_1_BE378,
// +0x30 from self's +0x44 byte), scans neighbours with the world radius
// (+0xC8 when +0x44, else +0xC4) and registers it. fn_1_BE378 reads a
// transform block: out = {+0x10, +0x14, +0x18, -+0x0}. fn_1_BE424 is the
// per-target variant: it takes the same path for the other object, or with
// +0xB5 set it marks the transform, rejects objects flagged at +0x88 bit
// 0x13 and records the target at +0xB8 through fn_1_55988(other, 4, +0x40);
// after spawning it either hits fn_1_C1530(other+0x88, 0x14, 0) when the
// target id matches, or notifies other's vtable 0x2C with (+0x3C, +0x44).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0be0d0.s).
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

struct Transform {
    u8 pad0[0x10];
    f32 m10;       // 0x10
    f32 m14;       // 0x14
    f32 m18;       // 0x18
    f32 m1C;       // 0x1C
    u8 pad20[0x40 - 0x20];
    f32 m40;       // 0x40
    u8 pad44[0x50 - 0x44];
    f32 m50;       // 0x50
    f32 m54;       // 0x54
    f32 m58;       // 0x58
    f32 m5C;       // 0x5C
};

struct Inner {
    u8 pad0[0x94];
    Transform* tr; // 0x94
};

struct Sub70 {
    Inner* f0;     // 0x00
};

struct Holder {
    u8 pad0[0x2C];
    Sub70* f2C;    // 0x2C
};

struct AllocVtbl {
    u8 pad0[0x1C];
    void* (*fn1C)(void* self, u32 size);   // 0x1C
};

struct Vtbl {
    u8 pad0[0x2C];
    void (*fn2C)(void* self, ...);  // 0x2C
};

struct Item40 {
    u8 pad0[0xDC];
    s32 fDC;       // 0xDC
    u8 padE0[0x158 - 0xE0];
    void* f158;    // 0x158
};

struct SelfB {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[0x10 - 0x08];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    u8 pad1C[0x3C - 0x1C];
    u32 f3C;       // 0x3C
    Item40* f40;   // 0x40
    u8 b44;        // 0x44
    u8 pad45[0x70 - 0x45];
    Holder* f70;   // 0x70
    u8 pad74[0x94 - 0x74];
    u8 b94;        // 0x94
    u8 pad95[0xB4 - 0x95];
    u8 bB4;        // 0xB4
    u8 bB5;        // 0xB5
    u8 padB6[2];
    void* fB8;     // 0xB8
};

struct Other {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[0x88 - 0x08];
    void* f88;     // 0x88
    u8 pad8C[0xDC - 0x8C];
    s32 fDC;       // 0xDC
};

struct Item {
    void* owner;   // 0x00
    Vtbl* vt;      // 0x04
    u16 unk8;      // 0x08
    u8 padA[2];
    f32 fC;        // 0x0C
    f32 f10;       // 0x10
    f32 f14;       // 0x14
    f32 f18;       // 0x18
    u32 f1C;       // 0x1C
    f32 f20;       // 0x20
    f32 f24;       // 0x24
    f32 f28;       // 0x28
    f32 f2C;       // 0x2C
    u8 b30;        // 0x30
};

struct Mgr730 {
    u8 pad0[0x54];
    void* alloc;   // 0x54
};

struct Mgr27C0 {
    u8 pad0[0x60];
    void* f60;     // 0x60
};

struct World {
    u8 pad0[0xC4];
    f32 fC4;       // 0xC4
    f32 fC8;       // 0xC8
};

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_48F78;
extern Mgr27C0* lbl_1_bss_27C0;
extern World* lbl_1_bss_3ECE4;
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_114B4[];
extern f32 lbl_1_rodata_152D0;
extern f32 lbl_1_rodata_152D8;
extern f32 lbl_1_rodata_152DC;
extern f64 lbl_1_rodata_152E8;

void fn_1_5AF9C(f32* out, f32* vector, f32* rotation);
f64 cos(f64 x);
f64 sin(f64 x);
void fn_1_E0280(void* self, void* a2, f32 radius);
void fn_1_1698D0(void* mgr, void* item);
void* fn_1_136A10(void* alloc, s32 a);
void fn_1_2921D8(void* t, s32 v);
u8 fn_1_C15BC(void* self, s32 bit);
void fn_1_55988(void* o, s32 a, void* b);
u8 fn_1_57954(void* o);
void fn_1_C1530(void* p, s32 a, s32 b);

void fn_1_BE378(f32* out, f32* in) {
    out[0] = in[4];
    out[1] = in[5];
    out[2] = in[6];
    out[3] = -in[0];
}

static Item* makeTrailItem(SelfB* self) {
    f32 axis[4];
    f32 vec[8];
    f32 rot[8];
    f32 out[8];
    f32 block[4];

    Transform* t = self->f70->f2C->f0->tr;
    vec[0] = t->m40;
    vec[4] = t->m50;
    vec[5] = t->m54;
    vec[6] = t->m58;
    vec[7] = t->m5C;

    axis[0] = lbl_1_rodata_152DC;
    axis[1] = lbl_1_rodata_152D8;
    axis[2] = lbl_1_rodata_152D8;

    rot[0] = (f32)cos(lbl_1_rodata_152E8);
    rot[4] = axis[0];
    rot[5] = axis[1];
    rot[6] = axis[2];

    f32 s = (f32)sin(lbl_1_rodata_152E8);
    rot[4] *= s;
    rot[5] *= s;
    rot[6] *= s;
    fn_1_5AF9C(out, vec, rot);

    u8 flag = self->b44;
    Item40* target = self->f40;
    fn_1_BE378(block, vec);

    void* allocator = ((Mgr730*)lbl_1_bss_730)->alloc;
    void* a = fn_1_136A10(allocator, 1);
    Item* item = (Item*)(*(AllocVtbl**)a)->fn1C(a, 0x34);
    if (item != 0) {
        item->owner = a;
        item->vt = (Vtbl*)lbl_1_data_1D70;
        item->unk8 = 9;
        item->vt = (Vtbl*)lbl_1_data_1E1B0;
        item->fC = self->x;
        item->f10 = self->y;
        item->f14 = self->z;
        item->f18 = lbl_1_rodata_152D0;
        item->vt = (Vtbl*)lbl_1_data_12588;
        item->f1C = (u32)target;
        item->f20 = block[0];
        item->f24 = block[1];
        item->f28 = block[2];
        item->f2C = block[3];
        item->b30 = flag;
        item->vt = (Vtbl*)lbl_1_data_114B4;
    }
    return item;
}

u32 fn_1_BE0D0(SelfB* self) {
    if (self->bB4 != 0 || self->bB5 != 0) {
        if (self->b94 != 0)
            return 0;
        self->b94 = 1;
        return 1;
    }
    u8 r0;
    if (self->b94 != 0) {
        r0 = 0;
    } else {
        r0 = 1;
        self->b94 = 1;
    }
    if (r0 == 0)
        return 0;

    Item* item = makeTrailItem(self);
    if (self->b44 != 0)
        fn_1_E0280(item, 0, lbl_1_bss_3ECE4->fC8);
    else
        fn_1_E0280(item, 0, lbl_1_bss_3ECE4->fC4);
    fn_1_1698D0(lbl_1_bss_48F78, item);
    return 1;
}

void fn_1_BE424(SelfB* self, Other* other) {
    if (other == (Other*)self->f40)
        return;
    if (self->bB5 != 0) {
        fn_1_2921D8(self->f70->f2C->f0->tr, 0x1000);
        if (fn_1_C15BC(other->f88, 0x13))
            return;
        if (self->fB8 != 0)
            return;
        fn_1_55988(other, 4, self->f40);
        self->fB8 = other;
        return;
    }
    u8 r0;
    if (self->b94 != 0) {
        r0 = 0;
    } else {
        r0 = 1;
        self->b94 = 1;
    }
    if (r0 == 0)
        return;
    if (self->bB4 != 0) {
        if (fn_1_57954(other))
            return;
        fn_1_55988(other, 2, self->f40);
        return;
    }

    Item* item = makeTrailItem(self);
    fn_1_E0280(item, other, lbl_1_bss_3ECE4->fC4);
    fn_1_1698D0(lbl_1_bss_48F78, item);

    if (self->f40 != 0) {
        if (self->f40->f158 == other || (lbl_1_bss_27C0->f60 != 0 &&
                                        self->f40->fDC == other->fDC)) {
            fn_1_C1530(other->f88, 0x14, 0);
            return;
        }
    }
    other->vt->fn2C(other, self->f3C, self->b44);
}
}
