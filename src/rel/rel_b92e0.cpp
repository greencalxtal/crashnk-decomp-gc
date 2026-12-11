// REL unit .text 0xB92E0..0xB9ECC (weapons: missile item update/spawn).
//
// fn_1_B92E0 is the missile constructor: fn_1_B7744 base ctor, vtable pair
// from lbl_1_data_1113C, zero block, the "Missile" sound/effect object at
// +0x74 through fn_1_231B68, the linked object at +0x70 through fn_1_9C624,
// transform copy from the +0x78 sub-object's +0x94 inner and the +0xB8
// registration offset. fn_1_B9448 is the deleting destructor.
// fn_1_B94E4 updates the +0xA0 aim vector from the target transform
// (1000.0f when the dot product is negative, the cached -1.5f scale
// otherwise, 100.0f without a target) and fn_1_B9804 ages it by the
// +0x90 speed toward the +0x74/+0x78 limits. fn_1_B98C0/fn_1_B9BE8 spawn an
// effect: they build a basis from the +0x94 inner transform, rotate a
// (1,0,0) axis by cos/sin of pi/2 through fn_1_5AF9C, allocate a 0x38-byte
// object through the lbl_1_bss_730 allocator and fill it with vtable
// lbl_1_data_11118, position, basis, the +0x40 object and the +0x44 flag.
// fn_1_B9B3C copies the basis row and the negated +0x0 lane out. The
// rotation passed to fn_1_5AF9C is one aggregate: the cos scalar at +0x0 and
// the sin-scaled (1,0,0) axis at +0x10.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0b92e0.s).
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
typedef signed char s8;
typedef float f32;
typedef double f64;

struct Inner {
    u8 pad0[0x10];
    f32 f10;       // 0x10
    f32 f14;       // 0x14
    f32 f18;       // 0x18
    f32 f1C;       // 0x1C
    u8 pad20[0x30 - 0x20];
    f32 f30;       // 0x30
    f32 f34;       // 0x34
    f32 f38;       // 0x38
    f32 f3C;       // 0x3C
    f32 f40;       // 0x40
    u8 pad44[0x50 - 0x44];
    f32 f50;       // 0x50
    f32 f54;       // 0x54
    f32 f58;       // 0x58
    f32 f5C;       // 0x5C
    u8 pad60[0x94 - 0x60];
    Inner* p94;    // 0x94
};

struct Holder {
    Inner* p0;     // 0x00
};

struct Sub {
    u8 pad0[0x2C];
    Holder* p2C;   // 0x2C
};

struct Obj {
    void* p0;      // 0x00
    void* vt4;     // 0x04
    u8 pad8[0x10 - 8];
    f32 f10;       // 0x10
    f32 f14;       // 0x14
    f32 f18;       // 0x18
    u8 pad1C[0x30 - 0x1C];
    void* vt30;    // 0x30
    u8 pad34[0x3C - 0x34];
    s32 unk3C;     // 0x3C
    Obj* p40;      // 0x40
    u8 b44;        // 0x44
    u8 pad45[0x50 - 0x45];
    f32 f50;       // 0x50
    u8 pad54[0x60 - 0x54];
    f32 f60;       // 0x60
    f32 f64;       // 0x64
    f32 f68;       // 0x68
    f32 f6C;       // 0x6C
    Sub* p70;      // 0x70
    void* p74;     // 0x74
    Sub* p78;      // 0x78
    u8 pad7C[4];
    f32 f80;       // 0x80
    f32 f84;       // 0x84
    f32 f88;       // 0x88
    u8 pad8C[0x90 - 0x8C];
    f32 f90;       // 0x90
    u8 b94;        // 0x94
    u8 pad95[0xA0 - 0x95];
    f32 fA0;       // 0xA0
    f32 fA4;       // 0xA4
    f32 fA8;       // 0xA8
    f32 fAC;       // 0xAC
    void* pB0;     // 0xB0
    u8 padB4[0xB8 - 0xB4];
    s32 pB8;       // 0xB8
};

struct Sub2 {
    u8 pad0[4];
    u8* p4;        // 0x04
};

struct Sub2b {
    u8 pad0[8];
    s32 unk8;      // 0x08
    s32 unkC;      // 0x0C
};

struct Rotation {
    f32 scalar;    // 0x00
    f32 pad4[3];
    f32 vector[4]; // 0x10
};

struct World {
    u8 pad0[0x34];
    f32 f34;       // 0x34
    f32 f38;       // 0x38
    u8 pad3C[0x54 - 0x3C];
    f32 f54;       // 0x54
    f32 f58;       // 0x58
    u8 pad5C[0x70 - 0x5C];
    void* p70;     // 0x70
    f32 f74;       // 0x74
    f32 f78;       // 0x78
};

struct Mgr {
    u8 pad0[0x60];
    u32 u60;       // 0x60
};

struct Effect {
    void* p0;      // 0x00
    void* vt4;     // 0x04
    u16 h8;        // 0x08
    u8 padA[2];
    f32 fC;        // 0x0C
    f32 f10;       // 0x10
    f32 f14;       // 0x14
    f32 f18;       // 0x18
    void* p1C;     // 0x1C
    f32 f20;       // 0x20
    f32 f24;       // 0x24
    f32 f28;       // 0x28
    f32 f2C;       // 0x2C
    u8 b30;        // 0x30
    u8 pad31[3];
    u8 b34;        // 0x34
    u8 b35;        // 0x35
};

struct Alloc2 {
    u8 pad0[0x1C];
    void* (*fn1C)(void* self, s32 size);    // 0x1C
};

struct Bss730 {
    u8 pad0[0x54];
    void* p54;     // 0x54
};

struct ArgObj {
    u8 pad0[0x04];
    void* vt4;     // 0x04
    u8 pad8[0x88 - 8];
    void* p88;     // 0x88
    u8 pad8C[0xDC - 0x8C];
    s32 unkDC;     // 0xDC
    u8 padE0[0x158 - 0xE0];
    u32 unk158;    // 0x158
};

struct Target {
    u8 pad0[0x88];
    void* p88;     // 0x88
    u8 pad8C[0xDC - 0x8C];
    s32 unkDC;     // 0xDC
};

extern "C" {
extern char lbl_1_data_11110[];
extern char lbl_1_data_11118[];
extern char lbl_1_data_1113C[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern void* lbl_1_bss_60E68;
extern u8* lbl_1_bss_3ECE4;
extern u8* lbl_1_bss_84C0;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_48F78;
extern Mgr* lbl_1_bss_27C0;
extern f32 lbl_1_bss_2D974;
extern s8 lbl_1_bss_2D978;
extern f32 lbl_1_rodata_15200;
extern f32 lbl_1_rodata_15204;
extern f32 lbl_1_rodata_15208;
extern f32 lbl_1_rodata_1520C;
extern f32 lbl_1_rodata_15210;
extern f32 lbl_1_rodata_15214;
extern f32 lbl_1_rodata_15218;
extern f32 lbl_1_rodata_1521C;
extern f32 lbl_1_rodata_15230;
extern f64 lbl_1_rodata_15228;

void fn_1_B7744(void* self, void* a2, s32 a3, void* a4, s32 a5, s32 a6,
                void* a7, f32 f1, f32 f2);
void fn_1_B77C4(void* self, s32 a);
void fn_1_B6EBC(void* self, f32 v);
void fn_1_B6EC4(void* self, const f32* v);
void fn_1_B782C(void* self);
void fn_1_B79AC(void* self);
void fn_1_B9F48(void* self, s32 a);
void* fn_1_231B68(void* mgr, char* name, void* a, f32* block, void** addr,
                  void* obj, f32 x, f32 y);
void* fn_1_9C624(void* a, void* b, void* c);
u8 fn_1_C15BC(void* p, s32 a);
void fn_1_230F80(void* mgr, void* obj);
void fn_80006E00(void* p);
void fn_1_5AF9C(f32* out, f32* vector, Rotation* rotation);
f64 cos(f64 x);
f64 sin(f64 x);
void* fn_1_136A10(void* a, s32 b);
void fn_1_E0280(void* a, void* b, void* c, f32 d);
void fn_1_1698D0(void* mgr, void* obj);
void fn_1_C1530(void* p, s32 a, s32 b);
void fn_1_B9B3C(f32* out, f32* m);

void* fn_1_B92E0(Obj* self, void* a2, void* a3, void* a4) {
    fn_1_B7744(self, a2, 0x24, a3, 3, 8, a4, lbl_1_rodata_15200,
               lbl_1_rodata_15204);
    self->vt4 = lbl_1_data_1113C;
    self->vt30 = lbl_1_data_1113C + 0x10;
    self->pB0 = 0;
    f32 block[3];
    block[0] = lbl_1_rodata_15208;
    block[1] = lbl_1_rodata_15208;
    block[2] = lbl_1_rodata_15208;
    World* w = (World*)lbl_1_bss_3ECE4;
    self->p74 = fn_1_231B68(lbl_1_bss_60E68, lbl_1_data_11110, a3, block,
                           &lbl_1_bss_60E68, w, w->f38, w->f34);
    self->p70 = (Sub*)fn_1_9C624(self->p0, self->p74, self);
    Inner* in = ((Sub*)((Obj*)a4)->p78)->p2C->p0->p94;
    self->f50 = in->f40;
    self->f60 = in->f50;
    self->f64 = in->f54;
    self->f68 = in->f58;
    self->f6C = in->f5C;
    void* p = w->p70;
    if (p != 0)
        self->pB8 = (s32)p + ((Sub2b*)((Sub2*)lbl_1_bss_84C0)->p4)->unkC;
    else
        self->pB8 = 0;
    return self;
}

void* fn_1_B9448(Obj* self, s16 flag) {
    if (self != 0) {
        self->vt4 = lbl_1_data_1113C;
        self->vt30 = lbl_1_data_1113C + 0x10;
        void** obj = (void**)self->p70;
        void** vt = (void**)*obj;
        ((void (*)(void*))vt[0x30 / 4])(obj);
        fn_1_230F80(lbl_1_bss_60E68, self->p74);
        self->p74 = 0;
        fn_1_B77C4(self, 0);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}

void fn_1_B94E4(Obj* self, void* unused) {
    if (self->pB0 != 0) {
        if (fn_1_C15BC(((ArgObj*)self->pB0)->p88, 4) == 0) {
            Inner* m = ((Sub*)self->p70)->p2C->p0;
            f32 dot = m->f10 * self->f80 + m->f14 * self->f84 +
                      m->f18 * self->f88;
            if (dot < 0.0f) {
                fn_1_B6EC4(self, &m->f10);
                fn_1_B9F48(self, 0);
                m = ((Sub*)self->p70)->p2C->p0;
                self->fA0 = m->f10;
                self->fA4 = m->f14;
                self->fA8 = m->f18;
                self->fAC = m->f1C;
                self->fA0 *= 1000.0f;
                self->fA4 *= 1000.0f;
                self->fA8 *= 1000.0f;
                self->fA0 += self->f10;
                self->fA4 += self->f14;
                self->fA8 += self->f18;
            } else {
                if (lbl_1_bss_2D978 == 0) {
                    lbl_1_bss_2D978 = 1;
                    lbl_1_bss_2D974 = -1.5f;
                }
                Sub* s = ((Obj*)self->pB0)->p78;
                Inner* m2 = s->p2C->p0;
                self->fA0 = m2->f10;
                self->fA4 = m2->f14;
                self->fA8 = m2->f18;
                self->fAC = m2->f1C;
                self->fA0 *= lbl_1_bss_2D974;
                self->fA4 *= lbl_1_bss_2D974;
                self->fA8 *= lbl_1_bss_2D974;
                Inner* m3 = m2->p94;
                self->fA0 += m3->f30;
                self->fA4 += m3->f34;
                self->fA8 += m3->f38;
            }
        }
    } else {
        Inner* m = ((Sub*)self->p70)->p2C->p0;
        self->fA0 = m->f10;
        self->fA4 = m->f14;
        self->fA8 = m->f18;
        self->fAC = m->f1C;
        self->fA0 *= 100.0f;
        self->fA4 *= 100.0f;
        self->fA8 *= 100.0f;
        self->fA0 += self->f10;
        self->fA4 += self->f14;
        self->fA8 += self->f18;
    }
    fn_1_B782C(self);
}

void fn_1_B9804(Obj* self) {
    Sub2b* s = (Sub2b*)((Sub2*)lbl_1_bss_84C0)->p4;
    if (self->pB8 != 0 && self->pB8 < s->unkC) {
        World* w = (World*)lbl_1_bss_3ECE4;
        f32 v = self->f90 - 0.001f * w->f74 * (f32)(u32)s->unk8;
        if (!(v < w->f78))
            v = w->f78;
        fn_1_B6EBC(self, v);
    }
    fn_1_B79AC(self);
}

s32 fn_1_B98C0(Obj* self, void* a2) {
    u8 ok;
    if (self->b94 != 0)
        ok = 0;
    else {
        ok = 1;
        self->b94 = 1;
    }
    if (ok == 0)
        return 0;
    Inner* in = ((Sub*)self->p70)->p2C->p0->p94;
    f32 m[16] = {0};
    m[0] = in->f40;
    m[4] = in->f50;
    m[5] = in->f54;
    m[6] = in->f58;
    m[7] = in->f5C;
    Rotation rot;
    rot.scalar = (f32)cos(lbl_1_rodata_15228);
    rot.vector[0] = 1.0f;
    rot.vector[1] = 0.0f;
    rot.vector[2] = 0.0f;
    f32 s = (f32)sin(lbl_1_rodata_15228);
    rot.vector[0] *= s;
    rot.vector[1] *= s;
    rot.vector[2] *= s;
    f32 out[8];
    fn_1_5AF9C(out, m, &rot);
    u8 b44 = self->b44;
    Obj* p40 = self->p40;
    f32 v[4];
    fn_1_B9B3C(v, m);
    void* holder = fn_1_136A10(((Bss730*)lbl_1_bss_730)->p54, 1);
    Effect* e = (Effect*)((Alloc2*)holder)->fn1C(holder, 0x38);
    if (e != 0) {
        e->p0 = holder;
        e->vt4 = lbl_1_data_1D70;
        e->h8 = 8;
        e->vt4 = lbl_1_data_1E1B0;
        e->fC = self->f10;
        e->f10 = self->f14;
        e->f14 = self->f18;
        e->f18 = lbl_1_rodata_15230;
        e->vt4 = lbl_1_data_12588;
        e->p1C = p40;
        e->f20 = v[0];
        e->f24 = v[1];
        e->f28 = v[2];
        e->f2C = v[3];
        e->b30 = b44;
        e->vt4 = lbl_1_data_11118;
        e->b34 = 0;
        e->b35 = 0;
    }
    World* w = (World*)lbl_1_bss_3ECE4;
    fn_1_E0280(e, 0, w, self->b44 != 0 ? w->f58 : w->f54);
    fn_1_1698D0(lbl_1_bss_48F78, e);
    return 1;
}

void fn_1_B9B3C(f32* out, f32* m) {
    out[0] = m[4];
    out[1] = m[5];
    out[2] = m[6];
    out[3] = -m[0];
}

void fn_1_B9BE8(Obj* self, ArgObj* arg) {
    if ((Obj*)arg == self->p40)
        return;
    u8 ok;
    if (self->b94 != 0)
        ok = 0;
    else {
        ok = 1;
        self->b94 = 1;
    }
    if (ok == 0)
        return;
    Inner* in = ((Sub*)self->p70)->p2C->p0->p94;
    f32 m[16] = {0};
    m[0] = in->f40;
    m[4] = in->f50;
    m[5] = in->f54;
    m[6] = in->f58;
    m[7] = in->f5C;
    Rotation rot;
    rot.scalar = (f32)cos(lbl_1_rodata_15228);
    rot.vector[0] = 1.0f;
    rot.vector[1] = 0.0f;
    rot.vector[2] = 0.0f;
    f32 s = (f32)sin(lbl_1_rodata_15228);
    rot.vector[0] *= s;
    rot.vector[1] *= s;
    rot.vector[2] *= s;
    f32 out[8];
    fn_1_5AF9C(out, m, &rot);
    u8 b44 = self->b44;
    Obj* p40 = self->p40;
    f32 v[4];
    fn_1_B9B3C(v, m);
    void* holder = fn_1_136A10(((Bss730*)lbl_1_bss_730)->p54, 1);
    Effect* e = (Effect*)((Alloc2*)holder)->fn1C(holder, 0x38);
    if (e != 0) {
        e->p0 = holder;
        e->vt4 = lbl_1_data_1D70;
        e->h8 = 8;
        e->vt4 = lbl_1_data_1E1B0;
        e->fC = self->f10;
        e->f10 = self->f14;
        e->f14 = self->f18;
        e->f18 = lbl_1_rodata_15230;
        e->vt4 = lbl_1_data_12588;
        e->p1C = p40;
        e->f20 = v[0];
        e->f24 = v[1];
        e->f28 = v[2];
        e->f2C = v[3];
        e->b30 = b44;
        e->vt4 = lbl_1_data_11118;
        e->b34 = 0;
        e->b35 = 0;
    }
    World* w = (World*)lbl_1_bss_3ECE4;
    fn_1_E0280(e, arg, w, self->b44 != 0 ? w->f58 : w->f54);
    fn_1_1698D0(lbl_1_bss_48F78, e);
    Obj* t = self->p40;
    if (t != 0 && (((ArgObj*)t)->unk158 == (u32)arg ||
                   (lbl_1_bss_27C0->u60 != 0 &&
                    ((ArgObj*)t)->unkDC == arg->unkDC)))
        fn_1_C1530(arg->p88, 0x14, 0);
    else
        ((void (*)(void*, s32, u8))((void**)arg->vt4)[0x2C / 4])(
            arg, self->unk3C, self->b44);
}
}
