// REL unit .text 0x1DBD08..0x1DC1D0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame effect update. arg0 is the effect object (vtable at +0, the inner
// object at +0x104, a Vec3 source at +0x118 and the normalised progress at
// +0x11C); arg1 is a flag that picks which global handle the inner object is
// compared against; f1..f3 are the frame delta and two blend weights. The
// global state lbl_1_bss_54298 lazily initialises its constants (a value and
// an "initialised" byte per slot), blends the progress between two rates,
// clamps it to [0, 1], scales the transform, and refreshes the inner object's
// parameters through fn_1_205430 and its vtable.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

extern "C" void fn_1_205430(void* self, s32 a, s32 b, f32 value);

struct Inner;

struct InnerVt {
    u8 pad00[0x78];
    void (*release)(Inner*);  // 0x78
};

struct Inner {
    InnerVt* vtable;  // 0x00
    u8 pad04[8];
    void* handle;  // 0x0C
};

struct Self;

struct SelfVt {
    u8 pad00[0x9C];
    void* (*getTransform)(Self*);  // 0x9C
    f32* (*getValue)(Self*);       // 0xA0
};

struct Self {
    SelfVt* vtable;  // 0x00
    u8 pad04[0x100];
    Inner* inner;  // 0x104
    u8 pad108[0x10];
    f32* src;    // 0x118
    f32 f11C;    // 0x11C
};

struct Transform {
    u8 pad00[0x14];
    f32 f14;  // 0x14
    f32 f18;  // 0x18
    u8 pad1C[0x20];
    f32 f3C;  // 0x3C
    f32 f40;  // 0x40
    f32 f44;  // 0x44
    u8 pad48[0x54];
    f32 f9C;  // 0x9C
    f32 fA0;  // 0xA0
};

struct State {
    u8 pad000[0x388];
    void* p388;  // 0x388
    void* p38C;  // 0x38C
    f32 f390; s8 b394; u8 pad395[3];
    f32 f398; s8 b39C; u8 pad39D[3];
    f32 f3A0; s8 b3A4; u8 pad3A5[3];
    f32 f3A8; s8 b3AC; u8 pad3AD[3];
    f32 f3B0; s8 b3B4; u8 pad3B5[3];
    f32 f3B8; s8 b3BC; u8 pad3BD[3];
    f32 f3C0; s8 b3C4; u8 pad3C5[3];
    f32 f3C8; s8 b3CC; u8 pad3CD[3];
    f32 f3D0; s8 b3D4; u8 pad3D5[3];
    f32 f3D8; s8 b3DC; u8 pad3DD[3];
    f32 f3E0; s8 b3E4; u8 pad3E5[3];
    f32 f3E8; s8 b3EC; u8 pad3ED[3];
    f32 f3F0; s8 b3F4; u8 pad3F5[3];
    f32 f3F8; s8 b3FC; u8 pad3FD[3];
    f32 f400; s8 b404; u8 pad405[3];
    f32 f408; s8 b40C; u8 pad40D[3];
    f32 f410; s8 b414; u8 pad415[3];
    f32 f418; s8 b41C; u8 pad41D[3];
};

extern State lbl_1_bss_54298;

extern const f32 lbl_1_rodata_172D0;  // 0.0
extern const f32 lbl_1_rodata_172D4;  // 0.1
extern const f32 lbl_1_rodata_172DC;  // 0.35
extern const f32 lbl_1_rodata_172E4;  // 1.0
extern const f32 lbl_1_rodata_172E8;  // 20.0
extern const f32 lbl_1_rodata_172EC;  // 0.3
extern const f32 lbl_1_rodata_172F0;  // 2.0
extern const f32 lbl_1_rodata_172F4;  // 0.5
extern const f32 lbl_1_rodata_172F8;  // 4.0
extern const f32 lbl_1_rodata_172FC;  // 10.0
extern const f32 lbl_1_rodata_17300;  // 0.73
extern const f32 lbl_1_rodata_17304;  // 0.125
extern const f32 lbl_1_rodata_17308;  // 0.09

static inline void lazyInit(f32& value, s8& guard, const f32& init) {
    if (guard == 0) {
        guard = 1;
        value = init;
    }
}

static inline f32 minF(f32 value, f32 limit) {
    return value < limit ? value : limit;
}

static inline f32 maxF(f32 value, f32 limit) {
    return value < limit ? limit : value;
}

extern "C" int fn_1_1DBD08(Self* self, u8 flag, f32 dt, f32 f2, f32 f3) {
    State* st = &lbl_1_bss_54298;
    lazyInit(st->f390, st->b394, lbl_1_rodata_172F4);
    lazyInit(st->f398, st->b39C, lbl_1_rodata_172E4);
    lazyInit(st->f3A0, st->b3A4, lbl_1_rodata_172D0);
    lazyInit(st->f3A8, st->b3AC, lbl_1_rodata_172DC);
    lazyInit(st->f3B0, st->b3B4, lbl_1_rodata_172D0);
    lazyInit(st->f3B8, st->b3BC, lbl_1_rodata_172D0);
    lazyInit(st->f3C0, st->b3C4, lbl_1_rodata_172D0);
    lazyInit(st->f3C8, st->b3CC, lbl_1_rodata_172EC);
    lazyInit(st->f3D0, st->b3D4, lbl_1_rodata_172E8);
    lazyInit(st->f3D8, st->b3DC, lbl_1_rodata_172F8);
    lazyInit(st->f3E0, st->b3E4, lbl_1_rodata_172FC);
    lazyInit(st->f3E8, st->b3EC, lbl_1_rodata_17300);
    lazyInit(st->f3F0, st->b3F4, lbl_1_rodata_172E4);

    Transform* xf = (Transform*)self->vtable->getTransform(self);
    f32* out = self->vtable->getValue(self);

    f32 ratio = f2 / st->f3D0;
    f3 = maxF(f3, lbl_1_rodata_172D0);

    self->f11C += dt * (f3 * st->f3D8) - dt * ((lbl_1_rodata_172E4 - f3) * st->f3E0);

    f32 progress = self->f11C;
    if (progress >= lbl_1_rodata_172E4) {
        progress = lbl_1_rodata_172E4;
    }
    if (progress <= lbl_1_rodata_172D0) {
        progress = lbl_1_rodata_172D0;
    }
    self->f11C = progress;

    f32* src = self->src;
    xf->f3C = src[0];
    xf->f40 = src[1];
    xf->f44 = src[2];

    xf->f44 -= minF(st->f3C0 * ratio, st->f3C8);

    f32 scale = st->f390 * self->f11C + st->f398;
    xf->f3C *= scale;
    xf->f40 *= scale;
    xf->f44 *= scale;

    lazyInit(st->f3F8, st->b3FC, lbl_1_rodata_17304);
    lazyInit(st->f400, st->b404, lbl_1_rodata_172D4);
    lazyInit(st->f408, st->b40C, lbl_1_rodata_17308);
    lazyInit(st->f410, st->b414, lbl_1_rodata_172F0);
    lazyInit(st->f418, st->b41C, lbl_1_rodata_172E4);

    *out = st->f3A8 * (st->f400 - minF(st->f3A0 * self->f11C, st->f408));

    fn_1_205430(self, 0, -1, dt);

    xf->f9C = st->f3B0 * self->f11C + st->f3F0;
    xf->f14 = st->f3B8 * self->f11C + st->f3F8;
    xf->f18 = st->f3B8 * self->f11C + st->f3F8;
    xf->fA0 = st->f418 * self->f11C + st->f410;

    if (flag != 0) {
        if (self->inner->handle != st->p38C) {
            self->inner->vtable->release(self->inner);
        }
    } else {
        if (self->inner->handle != st->p388) {
            self->inner->vtable->release(self->inner);
        }
    }
    return 1;
}
