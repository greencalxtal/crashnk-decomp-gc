// REL unit .text 0xBB928..0xBC040 (weapons: homing projectile trail object).
//
// fn_1_BB928 is the constructor (base fn_1_B7744 with kind 0x27, vtable pair
// lbl_1_data_1128C at +4/+0x30, +0xB0/+0xB4 cleared, the lbl_1_data_11280
// model created into +0x74 and the fn_1_9CE48 trail into +0x70, then the
// +0x50/+0x60..+0x6C block from a4's transform). fn_1_BBA58 is the
// destructor and fn_1_BBAF4 copies +0xC0..+0xCC into +0xA0..+0xAC, scales
// xyz by 15284 and adds the transform's +0x30 block before fn_1_B782C(self).
// fn_1_BBBC4 ages +0xB0 by the counter (capturing the transform's +0x10
// block scaled by 15288 when it expires) or, once expired, checks the
// |velocity . transform axis| product against lbl_1_bss_2E4F4 (lazily set
// from 1528C) and re-arms from world+0x298, then runs vtable 0x30 and
// fn_1_B79AC. fn_1_BBD34 spawns the trail item (u16 0xC, vtable chain
// 1D70/1E1B0/12588/376C, +0x1C zero, +0x20 block from fn_1_BBF08 = {+0x10,
// +0x14, +0x18, -+0x0} over the transform) and registers it. fn_1_BBFB4
// attaches the other object through fn_1_55988(other, 5, +0x40) and
// fn_1_27E48(self+0x10, 7) once +0x40 differs and the vtable 0x34 test passes.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bb928.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

struct Counter {
    u8 pad0[4];
    struct Sub* sub;  // 0x04
};

struct Sub {
    u8 pad0[8];
    s32 value;     // 0x08
};

struct Transform {
    u8 pad0[0x10];
    f32 m10;       // 0x10
    f32 m14;       // 0x14
    f32 m18;       // 0x18
    f32 m1C;       // 0x1C
    u8 pad20[0x30 - 0x20];
    f32 m30;       // 0x30
    f32 m34;       // 0x34
    f32 m38;       // 0x38
    f32 m3C;       // 0x3C
    f32 m40;       // 0x40
    u8 pad44[0x50 - 0x44];
    f32 m50;       // 0x50
    f32 m54;       // 0x54
    f32 m58;       // 0x58
    f32 m5C;       // 0x5C
};

struct Inner {
    u8 pad0[0x10];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    f32 w;         // 0x1C
    u8 pad20[0x94 - 0x20];
    Transform* tr; // 0x94
};

struct Sub70 {
    Inner* f0;     // 0x00
};

struct Holder {
    u8 pad0[0x2C];
    Sub70* f2C;    // 0x2C
};

struct Item40 {
    u8 pad0[0xDC];
    s32 fDC;       // 0xDC
};

struct Vtbl {
    u8 pad0[0x1C];
    void* (*fn1C)(void* self, u32 size);  // 0x1C
    u8 pad20[0x10];
    u8 (*fn30)(void* self);   // 0x30
    u8 (*fn34)(void* self);   // 0x34
};

struct Self {
    void* unk0;    // 0x00
    Vtbl* vt;      // 0x04
    u8 pad8[0x30 - 0x08];
    void* vt30;    // 0x30
    u8 pad34[0x40 - 0x34];
    Item40* f40;   // 0x40
    u8 pad44[0x50 - 0x44];
    f32 f50;       // 0x50
    u8 pad54[0x60 - 0x54];
    f32 f60;       // 0x60
    f32 f64;       // 0x64
    f32 f68;       // 0x68
    f32 f6C;       // 0x6C
    Holder* f70;   // 0x70
    void* f74;     // 0x74
    u8 pad78[0x94 - 0x78];
    u8 b94;        // 0x94
    u8 pad95[0xA0 - 0x95];
    f32 a0;        // 0xA0
    f32 a4;        // 0xA4
    f32 a8;        // 0xA8
    f32 aC;        // 0xAC
    s32 fB0;       // 0xB0
    u8 bB4;        // 0xB4
    u8 padB5[0xC0 - 0xB5];
    f32 c0;        // 0xC0
    f32 c4;        // 0xC4
    f32 c8;        // 0xC8
    f32 cC;        // 0xCC
};

struct Other {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[0x88 - 0x08];
    void* f88;     // 0x88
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

struct World {
    u8 pad0[0x240];
    f32 f240;      // 0x240
    u8 pad244[0x270 - 0x244];
    f32 f270;      // 0x270
    f32 f274;      // 0x274
    u8 pad278[0x298 - 0x278];
    s32 f298;      // 0x298
};

struct Mgr730 {
    u8 pad0[0x54];
    void* alloc;   // 0x54
};

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_48F78;
extern void* lbl_1_bss_60E68;
extern Counter* lbl_1_bss_84C0;
extern World* lbl_1_bss_3ECE4;
extern char lbl_1_data_11280[];
extern char lbl_1_data_1128C[];
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_376C[];
extern f32 lbl_1_rodata_15278;
extern f32 lbl_1_rodata_1527C;
extern f32 lbl_1_rodata_15280;
extern f32 lbl_1_rodata_15284;
extern f32 lbl_1_rodata_15288;
extern f32 lbl_1_rodata_1528C;
extern u8 lbl_1_bss_2E4F8;
extern f32 lbl_1_bss_2E4F4;

void fn_1_B7744(void* self, void* a2, s32 a3, void* a4, s32 a5, s32 a6,
                void* a7, f32 f1, f32 f2);
void* fn_1_231B68(void* mgr, const char* name, void* a, f32* block, void* obj,
                  f32 f1, f32 f2);
void* fn_1_9CE48(void* a, void* b, void* c);
void* fn_1_136A10(void* alloc, s32 a);
void fn_1_230F80(void* mgr, void* obj);
void fn_1_B77C4(void* self, s32 a);
void fn_80006E00(void* self);
void fn_1_B782C(void* self);
void fn_1_B79AC(void* self);
void fn_1_1698D0(void* mgr, void* item);
void fn_1_55988(void* o, s32 a, void* b);
u8 fn_1_57954(void* o);
void fn_1_27E48(void* o, s32 a);

void* fn_1_BB928(Self* self, void* a2, void* a3, void* a4) {
    f32 block[3];

    fn_1_B7744(self, a2, 0x27, a3, 0, 8, a4, lbl_1_rodata_15278,
               lbl_1_rodata_1527C);
    self->vt = (Vtbl*)lbl_1_data_1128C;
    self->vt30 = lbl_1_data_1128C + 0x10;
    self->fB0 = 0;
    self->bB4 = 0;
    block[0] = lbl_1_rodata_15280;
    block[1] = lbl_1_rodata_15280;
    block[2] = lbl_1_rodata_15280;
    self->f74 = fn_1_231B68(lbl_1_bss_60E68, lbl_1_data_11280, a3, block,
                           lbl_1_bss_3ECE4, lbl_1_bss_3ECE4->f274,
                           lbl_1_bss_3ECE4->f270);
    self->f70 = (Holder*)fn_1_9CE48(self->unk0, self->f74, self);

    Transform* t = *(Transform**)((char*)a4 + 0x78);
    t = *(Transform**)((char*)t + 0x2C);
    t = *(Transform**)((char*)t + 0x0);
    t = *(Transform**)((char*)t + 0x94);
    self->f50 = t->m40;
    self->f60 = t->m50;
    self->f64 = t->m54;
    self->f68 = t->m58;
    self->f6C = t->m5C;
    return self;
}

void* fn_1_BBA58(Self* self, s16 count) {
    if (self != 0) {
        self->vt = (Vtbl*)lbl_1_data_1128C;
        self->vt30 = lbl_1_data_1128C + 0x10;
        (*(Vtbl**)self->f70)->fn30(self->f70);
        fn_1_230F80(lbl_1_bss_60E68, self->f74);
        self->f74 = 0;
        fn_1_B77C4(self, 0);
        if (count > 0)
            fn_80006E00(self);
    }
    return self;
}

void fn_1_BBAF4(Self* self) {
    Inner* in = self->f70->f2C->f0;

    self->a0 = self->c0;
    self->a4 = self->c4;
    self->a8 = self->c8;
    self->aC = self->cC;
    self->a0 *= lbl_1_rodata_15284;
    self->a4 *= lbl_1_rodata_15284;
    self->a8 *= lbl_1_rodata_15284;

    Transform* t = in->tr;
    f32 f4 = t->m30;
    f32 f3 = t->m34;
    f32 f2 = t->m38;
    self->a0 += f4;
    self->a4 += f3;
    self->a8 += f2;
    fn_1_B782C(self);
}

void fn_1_BBBC4(Self* self) {
    if (self->bB4 == 0) {
        s32 count = ((Sub*)((Counter*)lbl_1_bss_84C0)->sub)->value;
        self->fB0 -= count;
        if (self->fB0 <= 0) {
            self->bB4 = 1;
            Inner* in = self->f70->f2C->f0;
            self->c0 = in->x;
            self->c4 = in->y;
            self->c8 = in->z;
            self->cC = in->w;
            self->c0 *= lbl_1_rodata_15288;
            self->c4 *= lbl_1_rodata_15288;
            self->c8 *= lbl_1_rodata_15288;
        }
    } else {
        Inner* in = self->f70->f2C->f0;
        f32 dot = in->y * self->c4;
        dot = in->x * self->c0 + dot;
        dot = in->z * self->c8 + dot;
        if ((s32)(signed char)lbl_1_bss_2E4F8 == 0) {
            lbl_1_bss_2E4F8 = 1;
            lbl_1_bss_2E4F4 = lbl_1_rodata_1528C;
        }
        f32 d = dot < 0.0f ? -dot : dot;
        if (d < lbl_1_bss_2E4F4) {
            self->bB4 = 0;
            self->fB0 = lbl_1_bss_3ECE4->f298;
        }
    }
    self->vt->fn30(self);
    fn_1_B79AC(self);
}

void fn_1_BBF08(f32* out, f32* in) {
    out[0] = in[4];
    out[1] = in[5];
    out[2] = in[6];
    out[3] = -in[0];
}

u32 fn_1_BBD34(Self* self) {
    f32 vec[8];
    f32 out[4];

    u8 r0;
    if (self->b94 != 0) {
        r0 = 0;
    } else {
        r0 = 1;
        self->b94 = 1;
    }
    if (r0 == 0)
        return 0;

    Transform* t = self->f70->f2C->f0->tr;
    vec[0] = t->m40;
    vec[4] = t->m50;
    vec[5] = t->m54;
    vec[6] = t->m58;
    vec[7] = t->m5C;
    fn_1_BBF08(out, vec);

    f32 f31 = t->m30;
    f32 f30 = t->m34;
    f32 f29 = t->m38;
    void* allocator = ((Mgr730*)lbl_1_bss_730)->alloc;
    void* a = fn_1_136A10(allocator, 1);
    Item* item = (Item*)(*(Vtbl**)a)->fn1C(a, 0x34);
    if (item != 0) {
        item->owner = a;
        item->vt = (Vtbl*)lbl_1_data_1D70;
        item->unk8 = 0xC;
        item->vt = (Vtbl*)lbl_1_data_1E1B0;
        item->fC = f31;
        item->f10 = f30;
        item->f14 = f29;
        item->f18 = lbl_1_rodata_15278;
        item->vt = (Vtbl*)lbl_1_data_12588;
        item->f1C = 0;
        item->f20 = out[0];
        item->f24 = out[1];
        item->f28 = out[2];
        item->f2C = out[3];
        item->b30 = 0;
        item->vt = (Vtbl*)lbl_1_data_376C;
    }
    fn_1_1698D0(lbl_1_bss_48F78, item);
    return 1;
}

void fn_1_BBFB4(Self* self, Other* other) {
    if (other == (Other*)self->f40)
        return;
    if (fn_1_57954(other))
        return;
    if (!self->vt->fn34(self))
        return;
    fn_1_55988(other, 5, self->f40);
    fn_1_27E48((char*)self + 0x10, 7);
}
}
