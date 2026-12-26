// Engine unit .text 0x800A99AC..0x800AA650: collision primitives over a plane
// (normal + distance + an index) and a 8-float argument block (3 points
// packed as xyz/xyz/xy). fn_800A99AC registers every test with the broad
// phase callbacks; fn_800A9C14/fn_800A9D7C build a plane from a point and a
// direction and normalize it; fn_800A9EA4 projects a point; fn_800A9EF0..
// fn_800AA618 are the narrow-phase predicates.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igF64 f64;
typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;

extern "C" {
extern void* lbl_80239928;
extern void* lbl_80239A88;
extern void* lbl_80239AB0;
extern f32 lbl_801E7038;  // 0.0f
extern f32 lbl_801E7050;  // 1.0f
extern f32 lbl_801E7054;  // small epsilon
extern void fn_800A15E8(void* self, s32 mask, f32* out);
extern void fn_800A2394(void);
extern void fn_800ACF80(void);
extern s32 fn_800AD7AC(void* normal, void* arg, f32 a, f32 b, f32 c, f32 d);
extern void fn_800AD880(f32* out, f32* normal, s32 arg, f32 d);
extern void fn_800AD8E4(f32* out, f32* in, s32 arg);
extern void fn_800AA650(void);
extern void fn_800AA654(void);
extern void fn_800AA6A8(void);
extern void fn_800AA710(void);
extern void fn_800AA784(void);
extern void fn_800AA7A4(void);
extern void fn_800AA7A8(void);
extern void fn_800AA7B0(void);
// Broad-phase registration helpers (variadic because each kind passes a
// different number of arguments).
extern void fn_800B0BFC(void* a, void* b, ...);
extern void fn_800B0C5C(void* a, void* b, ...);
extern void fn_800B0CBC(void* a, void* b, ...);
extern void fn_800B0D1C(void* a, void* b, ...);
extern void fn_800B0D58(void* a, void* b, ...);
extern void fn_800B0D94(void* a, void* b, ...);
extern void fn_800B0DD0(void* a, void* b, ...);
extern void fn_800B0E0C(void* a, void* b, ...);
extern void fn_800B0E48(void* a, void* b, ...);
extern void fn_800B0E84(void* a, void* b, ...);
extern void fn_800B0EC0(void* a, void* b, ...);
extern void fn_800B0EFC(void* a, void* b, ...);
}

struct Vec3 {
    f32 x, y, z;
};

// The plane/collision object: normal at +8, distance at +0x14, index at +0x18.
struct Plane {
    u8 _00[0x08];
    f32 nx, ny, nz;  // 0x08, 0x0C, 0x10
    f32 d;           // 0x14
    s32 idx;         // 0x18
};

// The argument block: two xyz points at 0..8 and 0xC..14, then xy at 18/1C
// and a fourth float at 0x20.
struct Blk {
    f32 x0, y0, z0;  // 0x00
    f32 x1, y1, z1;  // 0x0C
    f32 x2, y2;      // 0x18
    f32 w;           // 0x20
};

extern "C" s32 fn_800AA5C8(Plane* self, Vec3* p);
extern "C" s32 fn_800A9EF0(Plane* self, Blk* b);
extern "C" s32 fn_800A9F60(Plane* self, Blk* b);
extern "C" s32 fn_800A9FBC(Plane* self, Blk* b);
extern "C" s32 fn_800AA02C(Plane* self, Blk* b);
extern "C" s32 fn_800AA0A8(Plane* self, Blk* b);
extern "C" s32 fn_800AA19C(Plane* self, Blk* b);
extern "C" s32 fn_800AA498(Plane* self, Blk* b);
extern "C" s32 fn_800AA50C(Plane* self, Blk* b);
extern "C" void fn_800AA618(Plane* self, Vec3* p);

static inline f32 fabsf_(f32 x) {
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u &= 0x7FFFFFFF;
    return v.f;
}

// sqrt(x) through frsqrte and three Newton steps (retail inlines the same).
static inline f32 sqrt_approx(f32 x) {
    f64 e = __frsqrte(x);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    e = 0.5 * e * -(x * (e * e) - 3.0);
    return (f32)(x * e);
}

// Normalizes a 3-vector in place and returns 1/length.
static inline f32 normalize3(f32* v) {
    f32 len2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    f32 len = len2;
    if (len2 > 0.0f)
        len = sqrt_approx(len2);
    f32 s = 1.0f / len;
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
    return s;
}

extern "C" void fn_800A99AC(void) {
    void* r31;
    if (lbl_80239928 == 0 || !(*(u32*)((char*)lbl_80239928 + 0x24) & 4))
        fn_800A2394();
    r31 = lbl_80239A88;
    fn_800B0BFC(r31, lbl_80239928, fn_800A9EF0, &lbl_80239928);
    fn_800B0BFC(lbl_80239A88, lbl_80239A88, fn_800A9FBC);
    if (lbl_80239AB0 == 0 || !(*(u32*)((char*)lbl_80239AB0 + 0x24) & 4))
        fn_800ACF80();
    r31 = lbl_80239A88;
    fn_800B0BFC(r31, lbl_80239AB0, fn_800A9F60, &lbl_80239AB0);
    fn_800B0CBC(lbl_80239A88, lbl_80239928, fn_800AA19C, &lbl_80239928);
    fn_800B0CBC(lbl_80239A88, lbl_80239A88, fn_800AA0A8);
    fn_800B0CBC(lbl_80239A88, lbl_80239AB0, fn_800AA498, &lbl_80239AB0);
    fn_800B0C5C(lbl_80239A88, lbl_80239A88, fn_800AA650);
    fn_800B0C5C(lbl_80239A88, lbl_80239928, fn_800AA654, &lbl_80239928);
    fn_800B0C5C(lbl_80239A88, lbl_80239AB0, fn_800AA6A8, &lbl_80239AB0);
    fn_800B0D1C(lbl_80239A88, fn_800AA02C, &lbl_80239A88);
    fn_800B0D94(lbl_80239A88, fn_800AA50C, &lbl_80239A88);
    fn_800B0D58(lbl_80239A88, fn_800AA710, &lbl_80239A88);
    fn_800B0E0C(lbl_80239A88, fn_800AA5C8, &lbl_80239A88);
    fn_800B0DD0(lbl_80239A88, fn_800AA618, &lbl_80239A88);
    fn_800B0E48(lbl_80239A88, fn_800AA784, &lbl_80239A88);
    fn_800B0E84(lbl_80239A88, fn_800AA7A4, &lbl_80239A88);
    fn_800B0EC0(lbl_80239A88, fn_800AA7A8, &lbl_80239A88);
    fn_800B0EFC(lbl_80239A88, fn_800AA7B0, &lbl_80239A88);
}

extern "C" void fn_800A9C14(Plane* self, s32 arg) {
    struct { f32 spC; f32 sp10; f32 sp14; } atC; // contiguous in retail, read through its address
    f32 d = self->d;
    atC.spC = d * self->nx;
    atC.sp10 = d * self->ny;
    atC.sp14 = d * self->nz;
    fn_800AD880(&self->nx, &self->nx, arg, d);
    fn_800AD8E4(&atC.spC, &atC.spC, arg);
    f32 inv = normalize3(&self->nx);
    f32 nx = self->nx;
    f32 nz = self->nz;
    self->d = nz * atC.sp14 + (nx * atC.spC + self->ny * atC.sp10);
    self->idx = fn_800AD7AC(&self->nx, &lbl_801E7050, atC.spC, nx, atC.sp14, nz);
    (void)inv;
}

extern "C" void fn_800A9D7C(Plane* self, Vec3* arg1, Vec3* arg2) {
    self->nx = arg2->x;
    self->ny = arg2->y;
    self->nz = arg2->z;
    normalize3(&self->nx);
    f32 nx = self->nx;
    f32 nz = self->nz;
    self->d = nz * arg1->z + (nx * arg1->x + self->ny * arg1->y);
    self->idx = fn_800AD7AC(&self->nx, arg1, nz, arg1->x, nx, arg1->z);
}

extern "C" void fn_800A9EA4(Plane* self, Vec3* p, Vec3* out) {
    f32 t = -(((self->nz * p->z) + ((self->nx * p->x) + (self->ny * p->y))) -
              self->d);
    out->x = t * self->nx + p->x;
    out->y = t * self->ny + p->y;
    out->z = t * self->nz + p->z;
}

extern "C" s32 fn_800A9EF0(Plane* self, Blk* b) {
    Vec3 v;
    if (b->z0 > b->z1)
        return 0;
    fn_800A15E8(b, ~self->idx & 7, (f32*)&v);
    return fn_800AA5C8(self, &v) == 2;
}

extern "C" s32 fn_800A9F60(Plane* self, Blk* b) {
    if (b->z1 < 0.0f)
        return 0;
    f32 t = self->nx * b->z0 + self->ny * b->x1 + self->nz * b->y1;
    return (t - self->d) <= b->z1;
}

extern "C" s32 fn_800A9FBC(Plane* self, Blk* b) {
    f32 dx = self->nx + b->x0;
    f32 dy = self->ny + b->y0;
    f32 dz = self->nz + b->z0;
    if (dz * dz + (dx * dx + dy * dy) < lbl_801E7054)
        return lbl_801E7038 <= self->d + b->z1;
    return 1;
}

extern "C" s32 fn_800AA02C(Plane* self, Blk* b) {
    f32 t = self->nz * b->z0 + (self->nx * b->x0 + self->ny * b->y0);
    f32 r = t - self->d;
    if (r <= 0.0f)
        return 1;
    f32 q = self->nx * b->x2 + self->ny * b->x1 + self->nz * b->y2;
    return (b->w * q + r) <= 0.0f;
}

extern "C" s32 fn_800AA0A8(Plane* self, Blk* b) {
    f32 t = self->nx * b->x0 + self->ny * b->y0 + self->nz * b->z0;
    if (fabsf_(t - lbl_801E7050) < lbl_801E7054) {
        if (b->z1 > self->d)
            return 2;
        return 0;
    }
    if (fabsf_(t + lbl_801E7050) < lbl_801E7054) {
        Vec3 v;
        v.x = b->z1 * b->x0;
        v.y = b->z1 * b->y0;
        v.z = b->z1 * b->z0;
        return fn_800AA5C8(self, &v) != 0 ? 2 : 0;
    }
    return 1;
}

extern "C" s32 fn_800AA19C(Plane* self, Blk* b) {
    Vec3 v;
    if (b->z0 > b->z1)
        return 0;
    switch (self->idx) {
    case 7:
        if (fn_800AA5C8(self, (Vec3*)((char*)b + 8)) != 0)
            return 2;
        return fn_800AA5C8(self, (Vec3*)((char*)b + 0x14)) != 0;
    case 6:
        v.x = b->z0;
        v.y = b->x1;
        v.z = b->y2;
        if (fn_800AA5C8(self, &v) != 0)
            return 2;
        v.x = b->z1;
        v.y = b->x2;
        v.z = b->y1;
        return fn_800AA5C8(self, &v) != 0;
    case 5:
        v.x = b->z0;
        v.y = b->x2;
        v.z = b->y1;
        if (fn_800AA5C8(self, &v) != 0)
            return 2;
        v.x = b->z1;
        v.y = b->x1;
        v.z = b->y2;
        return fn_800AA5C8(self, &v) != 0;
    case 4:
        v.x = b->z0;
        v.y = b->x2;
        v.z = b->y2;
        if (fn_800AA5C8(self, &v) != 0)
            return 2;
        v.x = b->z1;
        v.y = b->x1;
        v.z = b->y1;
        return fn_800AA5C8(self, &v) != 0;
    case 3:
        v.x = b->z1;
        v.y = b->x1;
        v.z = b->y1;
        if (fn_800AA5C8(self, &v) != 0)
            return 2;
        v.x = b->z0;
        v.y = b->x2;
        v.z = b->y2;
        return fn_800AA5C8(self, &v) != 0;
    case 2:
        v.x = b->z1;
        v.y = b->x1;
        v.z = b->y2;
        if (fn_800AA5C8(self, &v) != 0)
            return 2;
        v.x = b->z0;
        v.y = b->x2;
        v.z = b->y1;
        return fn_800AA5C8(self, &v) != 0;
    case 1:
        v.x = b->z1;
        v.y = b->x2;
        v.z = b->y1;
        if (fn_800AA5C8(self, &v) != 0)
            return 2;
        v.x = b->z0;
        v.y = b->x1;
        v.z = b->y2;
        return fn_800AA5C8(self, &v) != 0;
    case 0:
        if (fn_800AA5C8(self, (Vec3*)((char*)b + 0x14)) != 0)
            return 2;
        return fn_800AA5C8(self, (Vec3*)((char*)b + 8)) != 0;
    default:
        return 0;
    }
}

extern "C" s32 fn_800AA498(Plane* self, Blk* b) {
    if (b->z1 < 0.0f)
        return 0;
    f32 t = self->nx * b->z0 + self->ny * b->x1 + self->nz * b->y1 - self->d;
    if (t <= -b->z1)
        return 2;
    return t <= b->z1;
}

extern "C" s32 fn_800AA50C(Plane* self, Blk* b) {
    Vec3 v;
    v.x = b->z0 + b->z1;
    v.y = b->x1 + b->x2;
    v.z = b->y1 + b->y2;
    u8 a = fn_800AA5C8(self, (Vec3*)((char*)b + 8)) == 2;
    u8 c = fn_800AA5C8(self, &v) == 2;
    if (a && c)
        return 2;
    if (a || c)
        return 1;
    return 0;
}

extern "C" s32 fn_800AA5C8(Plane* self, Vec3* p) {
    f32 t = self->nx * p->x + self->ny * p->y + self->nz * p->z - self->d;
    return t <= 0.0f ? 2 : 0;
}

extern "C" void fn_800AA618(Plane* self, Vec3* p) {
    f32 t = p->z * self->nz + (p->x * self->nx + p->y * self->ny);
    if (self->d < t)
        self->d = t;
}
