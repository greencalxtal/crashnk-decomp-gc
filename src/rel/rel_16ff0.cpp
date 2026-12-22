// REL unit .text 0x16FF0..0x177B8 (tu_016504): camera look-ahead and smoothed
// offset.
//
// EQUIVALENT, not matching: retail uses inline vector classes with many stack
// temporaries; this writes the same arithmetic on plain floats.
//
// Names are local placeholders: only offsets and arithmetic are from retail.

#include "fake_tgmath.h"

typedef signed char s8;
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct M44 {
    f32 m[16];
};

struct CameraDef {
    u8 pad000[0x5C];
    u8 frameScaled; /* 0x5C */
    u8 pad05D[0x1B];
    u8 useClip; /* 0x78 */
    u8 pad079[0x13];
    u8 useLead; /* 0x8C */
    u8 pad08D[3];
    Vec3 eye;      /* 0x90 */
    f32 hitRadius; /* 0x9C */
    f32 leadLo;    /* 0xA0 */
    f32 leadHi;    /* 0xA4 */
    f32 leadScale; /* 0xA8 */
    u8 useSmooth;  /* 0xAC */
    u8 pad0AD[3];
    f32 smoothFast; /* 0xB0 */
    f32 smoothLo;   /* 0xB4 */
    f32 smoothHi;   /* 0xB8 */
    u8 pad0BC[0x24];
    u8 limitLead; /* 0xE0 */
    u8 pad0E1[3];
    f32 limitTime; /* 0xE4 */
};

struct Camera {
    u8 pad00[0xC];
    CameraDef* def; /* 0x0C */
    u8 pad10[0x20];
    Vec3 offset; /* 0x30 */
    u8 pad3C[0x50];
    f32 time; /* 0x8C */
};

struct Clock {
    u8 pad00[8];
    u32 frameMs; /* 0x08 */
};

struct Game {
    u8 pad00[4];
    Clock* clock; /* 0x04 */
};

extern "C" {
extern f32 lbl_1_data_2488; /* 1.0 */
extern s8 lbl_1_bss_5578;
extern f32 lbl_1_bss_5574;
extern Game* lbl_1_bss_84C0;

void fn_800A6E3C(M44* dst, const M44* src);
void fn_800A82D4(s32* status, M44* dst, const M44* src);
void fn_800A8D9C(const M44* m, const Vec3* in, Vec3* out, u32 count);
u8 fn_1_13ED8(const Vec3* start, const Vec3* end, s32 mask, Vec3* hit, f32 radius);
void fn_1_16FF0(Camera* self, const M44* m, const Vec3* dir, const Vec3* pos, Vec3* out, f32* outDist, f32 speed);
void fn_1_17410(Camera* self, const M44* m, const Vec3* pos, const Vec3* target, Vec3* out, f32 speed);
}

/* 0 below lo, 1 above hi, linear between (a step at lo when hi <= lo). */
static inline f32 Ramp(f32 value, f32 lo, f32 hi) {
    f32 v = value < 0.0f ? -value : value;
    f32 range = hi - lo;
    if (range > 0.0f) {
        f32 t = (v - lo) / range;
        if (t > 0.0f) {
            return t < 1.0f ? t : 1.0f;
        }
        return 0.0f;
    }
    return v < lo ? 0.0f : 1.0f;
}

void fn_1_16FF0(Camera* self, const M44* m, const Vec3* dir, const Vec3* pos, Vec3* out, f32* outDist, f32 speed) {
    Vec3 p = *pos;
    Vec3 eye = self->def->eye;
    Vec3 hit;
    u8 found = 0;

    fn_800A8D9C(m, &eye, &eye, 1);
    if ((speed < 0.0f ? -speed : speed) < self->def->leadHi) {
        found = fn_1_13ED8(&eye, &p, 0x08000000, &hit, self->def->hitRadius);
    }
    if (found) {
        f32 u = 1.0f - Ramp(speed, self->def->leadLo, self->def->leadHi);
        f32 v = 1.0f - u;
        Vec3 blend;
        blend.x = p.x * v + hit.x * u;
        blend.y = p.y * v + hit.y * u;
        blend.z = p.z * v + hit.z * u;

        f32 dx = blend.x - p.x;
        f32 dy = blend.y - p.y;
        f32 dz = blend.z - p.z;
        f32 dist = sqrtf(dz * dz + (dx * dx + dy * dy));

        Vec3 d = *dir;
        f32 scale = dist * self->def->leadScale;
        f32 inv = 1.0f / sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
        out->x = blend.x + d.x * inv * scale;
        out->y = blend.y + d.y * inv * scale;
        out->z = blend.z + d.z * inv * scale;
        *outDist = dist;
    } else {
        *out = p;
        *outDist = 0.0f;
    }
}

void fn_1_17410(Camera* self, const M44* m, const Vec3* pos, const Vec3* target, Vec3* out, f32 speed) {
    M44 inverse;
    s32 status;
    fn_800A6E3C(&inverse, m);
    fn_800A82D4(&status, &inverse, &inverse);

    Vec3 local = *pos;
    fn_800A8D9C(&inverse, &local, &local, 1);
    Vec3 delta;
    delta.x = local.x - target->x;
    delta.y = local.y - target->y;
    delta.z = local.z - target->z;

    CameraDef* def = self->def;
    f32 t = Ramp(speed, def->smoothLo, def->smoothHi);
    f32 rate = lbl_1_data_2488 * (1.0f - t) + def->smoothFast * t;
    if (def->frameScaled) {
        f32 seconds = 0.001f * (f32)lbl_1_bss_84C0->clock->frameMs;
        if (!lbl_1_bss_5578) {
            lbl_1_bss_5578 = 1;
            lbl_1_bss_5574 = 150.0f;
        }
        rate *= seconds * lbl_1_bss_5574;
        if (rate >= 1.0f) {
            rate = 1.0f;
        }
    }

    Vec3 next = self->offset;
    next.x += (delta.x - next.x) * rate;
    next.y += (delta.y - next.y) * rate;
    next.z += (delta.z - next.z) * rate;
    Vec3 world;
    world.x = target->x + next.x;
    world.y = target->y + next.y;
    world.z = target->z + next.z;
    self->offset = next;
    fn_800A8D9C(m, &world, &world, 1);
    *out = world;
}
