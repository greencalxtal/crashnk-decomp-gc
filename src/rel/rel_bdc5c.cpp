// REL unit .text 0xBDC5C..0xBE090 (weapons: bowling bomb).
//
// fn_1_BDC5C is the constructor: base init fn_1_B7744(this, a2, 0x26, a3, 4,
// 8, a4, 500.0f, 0.5f), the vtable pair at +4/+0x30 (lbl_1_data_114D8 and
// +0x10), the +0xB0 target/bytes cleared, the "BowlingBomb" model created
// through fn_1_231B68 into +0x74 and the trail object fn_1_9BBF4 into +0x70
// from the transform at a4->+0x78->+0x2C->+0x00->+0x94 (m40/m50/m54/m58),
// copying that transform's +0x40 and +0x50..+0x5C to +0x50 and +0x60..+0x6C.
// fn_1_BDDE4 is the destructor (virtual +0x30 call on +0x70, model release,
// base destroy, delete when the count is positive).
// fn_1_BDE80 updates the homing target at +0xB0: distance to the target's
// +0x10 block under 55.0f and a negative dot with the +0x80 axis clear it;
// with a target it copies the +0x30 block into +0xA0; without one it
// integrates the owner's +0x10 velocity scaled by 100 into +0xA0..+0xA8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bdc5c.s).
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
    u8 pad0[0x94];
    Transform* tr; // 0x94
};

struct Holder {
    Inner* inner;  // 0x00
};

struct Mgr2 {
    u8 pad0[0x2C];
    Holder* h;     // 0x2C
};

struct Arg4 {
    u8 pad0[0x78];
    Mgr2* m;       // 0x78
};

struct Target {
    u8 pad0[0x10];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    u8 pad1C[0x78 - 0x1C];
    Mgr2* m;       // 0x78
};

struct World {
    u8 pad0[0x90];
    f32 f90;       // 0x90
    f32 f94;       // 0x94
};

struct Bomb {
    void* unk0;     // 0x00
    void* vt;       // 0x04
    u8 pad8[0x10 - 0x08];
    f32 x;          // 0x10
    f32 y;          // 0x14
    f32 z;          // 0x18
    u8 pad1C[0x30 - 0x1C];
    void* vt30;     // 0x30
    u8 pad34[0x50 - 0x34];
    f32 f50;        // 0x50
    u8 pad54[0x60 - 0x54];
    f32 f60;        // 0x60
    f32 f64;        // 0x64
    f32 f68;        // 0x68
    f32 f6C;        // 0x6C
    void* obj70;    // 0x70
    void* obj74;    // 0x74
    u8 pad78[0x80 - 0x78];
    f32 ax;         // 0x80
    f32 ay;         // 0x84
    f32 az;         // 0x88
    u8 pad8C[0xA0 - 0x8C];
    f32 aimX;       // 0xA0
    f32 aimY;       // 0xA4
    f32 aimZ;       // 0xA8
    f32 aimW;       // 0xAC
    void* target;   // 0xB0
    u8 bB4;         // 0xB4
    u8 bB5;         // 0xB5
    u8 padB6[2];
    u32 uB8;        // 0xB8
};

extern "C" {
extern char lbl_1_data_114A8[];
extern char lbl_1_data_114D8[];
extern World* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_60E68;
extern f32 lbl_1_rodata_152D0;
extern f32 lbl_1_rodata_152D4;
extern f32 lbl_1_rodata_152D8;
extern f32 lbl_1_rodata_152DC;
extern f32 lbl_1_rodata_152E0;
extern f32 lbl_1_rodata_152E4;

void fn_1_B7744(void* self, void* a2, s32 a3, void* a4, s32 a5, s32 a6,
                void* a7, f32 f1, f32 f2);
void* fn_1_231B68(void* mgr, const char* name, void* a, f32* block, void* obj,
                  f32 f1, f32 f2);
void* fn_1_9BBF4(void* a, void* b, void* c, f32* d, f32 f1, f32 f2, f32 f3,
                 f32 f4);
void fn_1_230F80(void* mgr, void* obj);
void fn_1_B77C4(void* self, s32 a);
void fn_1_B782C(void* self, f32 a, f32 b, f32 c);
void fn_80006E00(void* self);

void* fn_1_BDC5C(Bomb* self, void* a2, void* a3, Arg4* a4) {
    f32 block[3];
    f32 m40;
    f32 m50;
    f32 m54;
    f32 m58;
    f32 m5C;
    f32 block40[4];

    fn_1_B7744(self, a2, 0x26, a3, 4, 8, a4, lbl_1_rodata_152D0,
               lbl_1_rodata_152D4);
    self->vt = lbl_1_data_114D8;
    self->vt30 = lbl_1_data_114D8 + 0x10;
    self->target = 0;
    self->bB4 = 0;
    self->bB5 = 0;
    self->uB8 = 0;
    block[0] = lbl_1_rodata_152D8;
    block[1] = lbl_1_rodata_152D8;
    block[2] = lbl_1_rodata_152D8;
    self->obj74 = fn_1_231B68(lbl_1_bss_60E68, "BowlingBomb", a3, block,
                             lbl_1_bss_3ECE4, lbl_1_bss_3ECE4->f94,
                             lbl_1_bss_3ECE4->f90);

    Transform* t = a4->m->h->inner->tr;
    m40 = t->m40;
    m50 = t->m50;
    m54 = t->m54;
    m58 = t->m58;
    m5C = t->m5C;
    block40[0] = m40;
    block40[1] = m50;
    block40[2] = m54;
    block40[3] = m58;
    self->obj70 = fn_1_9BBF4(self->unk0, self->obj74, self, block40, m58, m54,
                            m50, m40);

    t = a4->m->h->inner->tr;
    self->f50 = t->m40;
    self->f60 = t->m50;
    self->f64 = t->m54;
    self->f68 = t->m58;
    self->f6C = t->m5C;
    return self;
}

void* fn_1_BDDE4(Bomb* self, s16 count) {
    if (self != 0) {
        self->vt = lbl_1_data_114D8;
        self->vt30 = lbl_1_data_114D8 + 0x10;
        (*(void (**)(void*))(*(char**)self->obj70 + 0x30))(self->obj70);
        fn_1_230F80(lbl_1_bss_60E68, self->obj74);
        self->obj74 = 0;
        fn_1_B77C4(self, 0);
        if (count > 0)
            fn_80006E00(self);
    }
    return self;
}

void fn_1_BDE80(Bomb* self) {
    Target* target = (Target*)self->target;
    if (target != 0) {
        f32 dx = target->x - self->x;
        f32 dy = target->y - self->y;
        f32 dz = target->z - self->z;
        if (((dz * dz) + ((dx * dx) + (dy * dy))) < lbl_1_rodata_152E0) {
            Transform* o = ((Mgr2*)((char*)self->obj70))->h->inner->tr;
            if (((o->m18 * self->az) + ((o->m10 * self->ax) + (o->m14 * self->ay))) <
                lbl_1_rodata_152D8)
                self->target = 0;
        }
    }
    if (self->target != 0) {
        Transform* o = ((Target*)((char*)self->target))->m->h->inner->tr;
        self->aimX = o->m30;
        self->aimY = o->m34;
        self->aimZ = o->m38;
        self->aimW = o->m3C;
        fn_1_B782C(o, o->m34, o->m38, o->m3C);
        return;
    }
    Transform* o = ((Mgr2*)((char*)self->obj70))->h->inner->tr;
    f32 f7 = o->m10;
    f32 f6 = o->m14;
    f32 f5 = o->m18;
    f32 f4 = o->m1C;
    f32 f3 = f7 * lbl_1_rodata_152E4;
    f32 f2 = f6 * lbl_1_rodata_152E4;
    f32 f1 = f5 * lbl_1_rodata_152E4;
    self->aimX += f3;
    self->aimY += f2;
    self->aimZ += f1;
    fn_1_B782C(o, f1, f2, f3);
}
}
