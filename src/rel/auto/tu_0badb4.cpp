// main_rel unit .text 0xBADB4..0xBB2D4: two effect spawns of a weapon object
// (fn_1_BADB4 on timeout, fn_1_BB02C on a hit, which also notifies the other
// object). Same shape as fn_1_B98C0/fn_1_B9BE8 in rel_b92e0.cpp.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Xform {
    u8 pad0[0x40];
    f32 f40;          // 0x40
    u8 pad44[0x50 - 0x44];
    f32 f50;          // 0x50
    f32 f54;          // 0x54
    f32 f58;          // 0x58
    f32 f5C;          // 0x5C
};
struct Inner { u8 pad0[0x94]; Xform* tr; };
struct Sub70 { Inner* f0; };
struct Holder70 { u8 pad0[0x2C]; Sub70* f2C; };

struct Obj {
    void* p0;
    void** vt;        // 0x04
    u8 pad8[0x10 - 8];
    f32 f10, f14, f18;
    u8 pad1C[0x3C - 0x1C];
    s32 f3C;          // 0x3C
    Obj* p40;         // 0x40
    u8 b44;           // 0x44
    u8 pad45[3];
    s32 f48;          // 0x48
    u8 pad4C[0x70 - 0x4C];
    Holder70* p70;    // 0x70
    u8 pad74[0x94 - 0x74];
    u8 b94;           // 0x94
};

struct Rotation {
    f32 scalar;
    f32 pad[3];
    f32 vector[4];
};

struct Effect {
    void* p0;
    void* vt4;
    u16 h8;
    u8 padA[2];
    f32 fC, f10, f14, f18;
    void* p1C;
    f32 f20, f24, f28, f2C;
    u8 b30;
    u8 pad31[3];
    u8 b34;
    u8 b35;
};

struct Alloc2 {
    u8 pad0[0x1C];
    void* (*fn1C)(void* self, s32 size);
};
struct Mgr730 { u8 pad0[0x54]; void* p54; };
struct World {
    u8 pad0[0x4C4];
    f32 f4C4;
    u8 pad4C8[4];
    f32 f4CC;
};

extern "C" {
extern char lbl_1_data_11118[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern Mgr730* lbl_1_bss_730;
extern World* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_48F78;
extern f32 lbl_1_rodata_15250;
extern f32 lbl_1_rodata_15258;
extern f64 lbl_1_rodata_15268;
extern f32 lbl_1_rodata_15270;

f64 cos(f64 x);
f64 sin(f64 x);
void fn_1_5AF9C(f32* out, f32* vector, Rotation* rotation);
void fn_1_BAD08(f32* out, const f32* in);
void* fn_1_136A10(void* a, s32 b);
void fn_1_E0280(void* self, void* a2, f32 radius);
void fn_1_1698D0(void* mgr, void* obj);
}

static inline u8 claim(Obj* self) {
    if (self->b94 != 0)
        return 0;
    self->b94 = 1;
    return 1;
}

static inline Effect* makeEffect(Obj* self) {
    Xform* in = self->p70->f2C->f0->tr;
    // retail fills only m[0] and m[4..7]; the other lanes stay uninitialised
    f32 m[8];
    m[0] = in->f40;
    m[4] = in->f50;
    m[5] = in->f54;
    m[6] = in->f58;
    m[7] = in->f5C;
    Rotation rot;
    rot.vector[0] = lbl_1_rodata_15258;
    rot.vector[1] = lbl_1_rodata_15250;
    rot.vector[2] = lbl_1_rodata_15250;
    rot.scalar = (f32)cos(lbl_1_rodata_15268);
    f32 s = (f32)sin(lbl_1_rodata_15268);
    rot.vector[0] *= s;
    rot.vector[1] *= s;
    rot.vector[2] *= s;
    f32 out[8];
    fn_1_5AF9C(out, m, &rot);
    u8 b44 = self->b44;
    Obj* p40 = self->p40;
    f32 v[4];
    fn_1_BAD08(v, m);
    void* holder = fn_1_136A10(lbl_1_bss_730->p54, 1);
    Effect* e = (Effect*)(*(Alloc2**)holder)->fn1C(holder, 0x38);
    if (e != 0) {
        e->p0 = holder;
        e->vt4 = lbl_1_data_1D70;
        e->h8 = 8;
        e->vt4 = lbl_1_data_1E1B0;
        e->fC = self->f10;
        e->f10 = self->f14;
        e->f14 = self->f18;
        e->f18 = lbl_1_rodata_15270;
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
    return e;
}

extern "C" s32 fn_1_BADB4(Obj* self) {
    if (!claim(self))
        return 0;
    Effect* e = makeEffect(self);
    f32 radius = self->b44 != 0 ? lbl_1_bss_3ECE4->f4CC : lbl_1_bss_3ECE4->f4C4;
    e->b34 = 1;
    fn_1_E0280(e, 0, radius);
    fn_1_1698D0(lbl_1_bss_48F78, e);
    return 1;
}

extern "C" void fn_1_BB02C(Obj* self, Obj* other) {
    if (other == self->p40 && self->f48 < 1000)
        return;
    if (!claim(self))
        return;
    Effect* e = makeEffect(self);
    e->b34 = 1;
    f32 radius = self->b44 != 0 ? lbl_1_bss_3ECE4->f4CC : lbl_1_bss_3ECE4->f4C4;
    fn_1_E0280(e, other, radius);
    fn_1_1698D0(lbl_1_bss_48F78, e);
    ((void (*)(Obj*, Obj*, s32, u8))other->vt[0x2C / 4])(other, self->p40,
                                                      self->f3C, self->b44);
}
