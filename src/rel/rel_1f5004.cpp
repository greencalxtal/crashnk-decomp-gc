// REL unit .text 0x1F5004..0x1F5768.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame particle/effect emitter. arg0 holds a countdown at +8, the
// emitter config at +0x10, the trail state at +0x14 and an index at +0x1C.
// When the countdown reaches zero it picks a random index, builds a random
// orientation (three sin/cos pairs through fn_1_13A57C), lays the rotated
// offsets into the trail matrix and a random scale, seeds the four trail
// scales, then decays them once per configured iteration while advancing the
// trail list through fn_1_1F444C. Names are local placeholders: only offsets,
// call targets and the virtual slot are verified from retail.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" {
void fn_1_13A57C(f32* outSin, f32* outCos, f32 angle);
void fn_1_1F444C(void* trail, f32* vec, f32 value);
void fn_1_1F4C24(void* object, f32* vec, s32 index);
}

struct RandObj;

struct RandVt {
    u8 pad00[0x2C];
    s32 (*method)(RandObj*);  // 0x2C
};

struct RandObj {
    RandVt* vtable;  // 0x00
};

extern RandObj lbl_1_bss_59A68;

static inline s32 rnd() {
    RandObj* self = &lbl_1_bss_59A68;
    return self->vtable->method(self);
}

static inline f32 randf() {
    return (f32)rnd() / 2147483648.0f;
}

struct Sub {
    u8 pad00[0x28];
    f32 f28;     // 0x28
    u8 pad2C[4];
    s32 count;   // 0x30
    f32* table;  // 0x34
    u8 pad38[4];
    s32 iterations;  // 0x3C
    f32 f40;     // 0x40
    f32 f44;     // 0x44
    f32 f48;     // 0x48
    f32 f4C;     // 0x4C
    f32 f50;     // 0x50
    f32 f54;     // 0x54
    f32 f58;     // 0x58
    f32 f5C;     // 0x5C
    f32 f60;     // 0x60
    f32 f64;     // 0x64
    f32 f68;     // 0x68
    f32 threshold;  // 0x6C
    f32 f70;     // 0x70
};

struct Trail {
    u8 pad00[0x70];
    f32 f70;  // 0x70
    f32 f74;  // 0x74
    f32 f78;  // 0x78
    f32 f7C;  // 0x7C
    f32 f80;  // 0x80
    f32 f84;  // 0x84
    f32 f88;  // 0x88
    f32 f8C;  // 0x8C
    f32 f90;  // 0x90
    f32 f94;  // 0x94
    f32 f98;  // 0x98
    f32 f9C;  // 0x9C
    f32 fA0;  // 0xA0
    f32 fA4;  // 0xA4
    u8 padA8[0x38];
    f32 fE0;  // 0xE0
    f32 fE4;  // 0xE4
    f32 fE8;  // 0xE8
    f32 fEC;  // 0xEC
};

struct Cmd {
    u8 pad00[8];
    f32 f08;             // 0x08
    void* f0C;           // 0x0C
    Sub* sub;            // 0x10
    Trail* trail;        // 0x14
    u8 f18;              // 0x18
    u8 pad19[3];
    s32 index;           // 0x1C
    f32 f20;             // 0x20
    f32 f24;             // 0x24
    f32 f28;             // 0x28
    u8 f2C;              // 0x2C
    u8 pad2D[3];
    void (*callback)(void*);  // 0x30
};

struct In {
    f32 f00;  // 0x00
    f32 f04;  // 0x04
    f32 f08;  // 0x08
    f32 f0C;  // 0x0C
    f32 f10;  // 0x10
    f32 f14;  // 0x14
    f32 f18;  // 0x18
    f32 f1C;  // 0x1C
    f32 f20;  // 0x20
    f32 f24;  // 0x24
    f32 f28;  // 0x28
    f32 f2C;  // 0x2C
    f32 f30;  // 0x30
    f32 f34;  // 0x34
    f32 f38;  // 0x38
};

extern "C" void fn_1_1F5004(Cmd* cmd, In* in, f32 dt) {
    Sub* sub = cmd->sub;
    if (cmd->f18 == 0) {
        cmd->f08 = sub->f28;
        return;
    }
    cmd->f08 -= dt;
    if (cmd->f08 == 0.0f) {
        Trail* trail = cmd->trail;
        s32 n = sub->count - 1;
        cmd->index = (n == 0) ? 0 : rnd() % n;

        f32 a = sub->f68;
        f32 lo = -a;
        f32 s1, c1;
        fn_1_13A57C(&s1, &c1, (a - lo) * randf() + lo);

        f32 x0 = in->f00 * s1;
        f32 x1 = in->f04 * s1;
        f32 x2 = in->f08 * s1;
        f32 y0 = in->f20 * c1;
        f32 y1 = in->f24 * c1;
        f32 y2 = in->f28 * c1;
        f32 v0 = x2 + y2;
        f32 v1 = x1 + y1;
        f32 v2 = x0 + y0;

        f32 sx0 = sub->f50;
        f32 sx1 = sub->f54;
        f32 sx = (sx1 - sx0) * randf() + sx0;

        f32 sy0 = sub->f58;
        f32 sy1 = sub->f5C;
        f32 sy = (sy1 - sy0) * randf() + sy0;

        f32 pz = in->f38 + in->f18 * sy;
        f32 py = in->f34 + in->f14 * sy;
        f32 px = in->f30 + in->f10 * sy;
        f32 wz = pz - (x2 + y2) * sx;
        f32 wy = py - (x1 + y1) * sx;
        f32 wx = px - (x0 + y0) * sx;

        f32 s2, c2;
        fn_1_13A57C(&s2, &c2, 3.1415927f * randf() + 0.0f);
        f32 s3, c3;
        fn_1_13A57C(&s3, &c3, 1.8849556f * randf() + -2.5132742f);

        f32 r0 = 0.0f * s2;
        f32 r1 = 0.0f * c2;
        f32 r2 = 1.0f * c2;
        f32 m0 = r1 + 1.0f * s2;
        f32 m1 = r2 + r0;
        f32 m2 = r1 + r0;
        f32 n0 = m1 * c3;
        f32 n1 = m0 * c3;
        f32 n2 = m2 * c3;
        f32 o0 = 1.0f * s3;
        f32 o1 = 0.0f * s3;
        f32 q0 = n0 + o1;
        f32 q1 = n1 + o1;
        f32 q2 = n2 + o0;

        f32 z0 = sub->f40;
        f32 z1 = sub->f44;
        f32 sz = (z1 - z0) * randf() + z0;
        f32 zz0 = sub->f60;
        f32 zz1 = sub->f64;
        f32 sz2 = (zz1 - zz0) * randf() + zz0;

        f32 k = sub->f70;
        f32 e0 = q2 * sz;
        f32 e1 = q1 * sz;
        f32 e2 = q0 * sz;
        f32 f7 = -sz2;
        f32 g0 = q0 * f7;
        f32 g1 = q2 * f7;
        f32 g2 = q1 * f7;
        f32 h0 = g0 * k;
        f32 h1 = g2 * k;
        f32 h2 = g1 * k;
        f32 i0 = h0 * k;
        f32 i1 = h1 * k;
        f32 i2 = h2 * k;
        f32 j0 = wx + e2 * k;
        f32 j1 = wy + e1 * k;
        f32 j2 = wz + e0 * k;
        cmd->f20 = j0 + i0 * 0.5f;
        cmd->f24 = j1 + i1 * 0.5f;
        cmd->f28 = j2 + i2 * 0.5f;
        trail->f74 = wx;
        trail->f78 = wy;
        trail->f7C = wz;
        trail->f80 = e2;
        trail->f84 = e1;
        trail->f88 = e0;
        trail->f8C = g0;
        trail->f90 = g1;
        trail->f94 = g2;
        trail->fE0 = sub->table[cmd->index * 4 + 0];
        trail->fE4 = sub->table[cmd->index * 4 + 1];
        trail->fE8 = sub->table[cmd->index * 4 + 2];
        trail->fEC = sub->table[cmd->index * 4 + 3];
        trail->f98 = 1.0f;
        trail->f9C = 1.0f;
        trail->fA0 = 1.0f;
        trail->fA4 = 1.0f;
        trail->f70 = 0.0f;
        for (u32 i = 0; i < (u32)sub->iterations; i++) {
            trail->f98 -= sub->f4C;
            trail->f9C -= sub->f4C;
            trail->fA0 -= sub->f4C;
            f32 old = trail->fA4;
            trail->fA4 = old - sub->f4C;
            fn_1_1F444C(cmd->trail, &trail->f70, old);
            trail->f70 += sub->f48;
        }
        f32 t = cmd->f08;
        f32 period = cmd->sub->f28;
        cmd->f08 = period * (1.0f - (f32)(s32)(t / period)) + t;
        cmd->f2C = 1;
        return;
    }
    if (cmd->f08 == sub->threshold && cmd->f2C != 0) {
        cmd->f2C = 0;
        fn_1_1F4C24(cmd->f0C, &cmd->f20, cmd->index);
        if (cmd->callback != 0) {
            cmd->callback(&cmd->f20);
        }
    }
}
