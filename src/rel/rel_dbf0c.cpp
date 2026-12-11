// REL unit .text 0xDBF0C..0xDC41C (weapons: missile item spawn).
//
// fn_1_DBF0C is a ready test: fn_1_CFF2C or the vtable 0x30 slot.
// fn_1_DBF68 runs when the lbl_1_bss_27C0 state is not 6 (mode 6 instead
// re-arms lbl_1_bss_1E6F0 when fn_1_7D48C reports 10): if self+0x84 is clear
// and the object is ready it releases the slot, tells a2 (vtable 0x2C with
// self+0xD0), builds the 0x34-byte trail item from the allocator at
// lbl_1_bss_730+0x54, fills its vtable chain (1D70, 1E1B0, 12588, 12220),
// position from self+0x10..0x18, +0x1C from self+0xD0, the +0x20 block from
// fn_1_DC158 over self+0x60, byte +0x30 = 1, then scans neighbours through
// fn_1_E0280 with the world radius +0xC4 and registers it in lbl_1_bss_48F78.
// fn_1_DC158 reads a transform block: out = {+0x10, +0x14, +0x18, -+0x0}
// (its other frame stores are never passed anywhere). fn_1_DC204 is the
// update: when ready, release, then fn_1_DC264, the same spawn as fn_1_DBF68
// with no target object. fn_1_DC39C also releases the other object first.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dbf0c.s).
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

struct Vtbl {
    u8 pad0[0x1C];
    void* (*fn1C)(void* self, u32 size);   // 0x1C
    void (*fn20)(void* self);              // 0x20
    // The same slots carry different signatures per class: fn2C takes only
    // self at one site and (self, id, 1, 1) at another; fn34 takes only self
    // from the other object but (self, 0) from this one.
    u8 pad24[8];
    void (*fn2C)(void* self, ...);          // 0x2C
    u8 (*fn30)(void* self);                // 0x30
    void (*fn34)(void* self, ...);          // 0x34
};

struct Obj {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
};

struct SelfD {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[0x10 - 0x08];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    u8 pad1C[0x60 - 0x1C];
    f32 block60[8]; // 0x60
    u8 pad80[0x84 - 0x80];
    s32 f84;       // 0x84
    u8 pad88[0xD0 - 0x88];
    u32 fD0;       // 0xD0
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
    u8 pad0[0x54];
    s32 f54;       // 0x54
};

struct World {
    u8 pad0[0xC4];
    f32 fC4;       // 0xC4
};

extern "C" {
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_48F78;
extern Mgr27C0* lbl_1_bss_27C0;
extern World* lbl_1_bss_3ECE4;
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_12220[];
extern f32 lbl_1_rodata_15784;

u8 fn_1_CFF2C(void* self);
s32 fn_1_7D48C(void* o);
void fn_1_7D838(void* o, s32 v);
void* fn_1_136A10(void* alloc, s32 a);
void fn_1_E0280(void* self, void* a2, f32 radius);
void fn_1_1698D0(void* mgr, void* item);

u8 fn_1_DBF0C(void* self) {
    if (!fn_1_CFF2C(self)) {
        if (((Obj*)self)->vt->fn30(self))
            return 0;
    }
    return 1;
}

void fn_1_DC158(f32* out, f32* in) {
    out[0] = in[4];
    out[1] = in[5];
    out[2] = in[6];
    out[3] = -in[0];
}

static Item* createItem(SelfD* self) {
    u32 saved = self->fD0;
    f32 block[4];

    fn_1_DC158(block, self->block60);
    void* allocator = ((Mgr730*)lbl_1_bss_730)->alloc;
    void* a = fn_1_136A10(allocator, 1);
    Item* item = (Item*)(*(Vtbl**)a)->fn1C(a, 0x34);
    if (item != 0) {
        item->owner = a;
        item->vt = (Vtbl*)lbl_1_data_1D70;
        item->unk8 = 0xA;
        item->vt = (Vtbl*)lbl_1_data_1E1B0;
        item->fC = self->x;
        item->f10 = self->y;
        item->f14 = self->z;
        item->f18 = lbl_1_rodata_15784;
        item->vt = (Vtbl*)lbl_1_data_12588;
        item->f1C = saved;
        item->f20 = block[0];
        item->f24 = block[1];
        item->f28 = block[2];
        item->f2C = block[3];
        item->b30 = 1;
        item->vt = (Vtbl*)lbl_1_data_12220;
    }
    return item;
}

void fn_1_DBF68(SelfD* self, Obj* a2) {
    if (lbl_1_bss_27C0->f54 == 6) {
        if (fn_1_7D48C(lbl_1_bss_1E6F0) == 0xA) {
            fn_1_7D838(lbl_1_bss_1E6F0, 5);
            self->vt->fn2C(self);
        }
    } else if (self->f84 == 0) {
        if (self->vt->fn30(self)) {
            self->vt->fn34(self, 0);
            a2->vt->fn2C(a2, self->fD0, 1, 1);
            Item* item = createItem(self);
            fn_1_E0280(item, a2, lbl_1_bss_3ECE4->fC4);
            fn_1_1698D0(lbl_1_bss_48F78, item);
        }
    }
}

void fn_1_DC264(SelfD* self) {
    Item* item = createItem(self);
    fn_1_E0280(item, 0, lbl_1_bss_3ECE4->fC4);
    fn_1_1698D0(lbl_1_bss_48F78, item);
}

void fn_1_DC204(SelfD* self) {
    if (self->vt->fn30(self)) {
        self->vt->fn34(self, 0);
        fn_1_DC264(self);
    }
}

void fn_1_DC39C(SelfD* self, Obj* other) {
    if (self->vt->fn30(self)) {
        other->vt->fn34(other);
        self->vt->fn34(self, 0);
        fn_1_DC264(self);
    }
}
}
