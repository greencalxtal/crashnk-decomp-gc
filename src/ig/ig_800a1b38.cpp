// ig unit .text 0x800A1B38-0x800A2234: axis-aligned box (min at +8, max at
// +0x14) against a segment {origin +8, direction +0x14, length +0x20}, another
// box, a sphere {centre +8, radius +0x14} and points; box growing.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

#pragma auto_inline off

extern "C" {
extern int __float_max[];
extern const igF32 lbl_801E6FC8; // 0.0f
extern const igF32 lbl_801E6FCC; // 0.0000005f

igS32 fn_800A19B0(igF32* self, igF32* other);
igS32 fn_800A9EF0(void* self, void* box);
igS32 fn_800B0F94(void* a, void* b);
igS32 fn_800A1FA8(igF32* self, const igF32* point);
void fn_800A21B8(igF32* self, const igF32* point);
}

static inline igF32 absf(igF32 x) {
    union {
        igF32 f;
        igU32 u;
    } v;
    v.f = x;
    v.u &= 0x7FFFFFFF;
    return v.f;
}

extern "C" igS32 fn_800A1B38(igF32* self, igF32* seg) {
    if (fn_800A1FA8(self, seg + 2) == 2)
        return 1;
    igF32 tMin = -*(igF32*)__float_max;
    igF32 tMax = *(igF32*)__float_max;
    for (igS32 i = 0; i < 3; i++) {
        igF32 d = seg[5 + i];
        if (absf(d) < lbl_801E6FCC) {
            igF32 o = seg[2 + i];
            if (self[5 + i] < o || o < self[2 + i])
                return 0;
        } else {
            igF32 o = seg[2 + i];
            igF32 t0 = (self[2 + i] - o) / d;
            igF32 t1 = (self[5 + i] - o) / d;
            if (t0 > t1) {
                igF32 t = t1;
                t1 = t0;
                t0 = t;
            }
            if (t0 > tMin)
                tMin = t0;
            if (t1 < tMax)
                tMax = t1;
            if (tMin > tMax || tMax < lbl_801E6FC8)
                return 0;
        }
    }
    return absf(tMin) <= seg[8];
}

extern "C" igS32 fn_800A1C98(igF32* self, void* other) {
    if (self[2] > self[5])
        return 0;
    return (igU8)fn_800A9EF0(other, self) != 0;
}

extern "C" igS32 fn_800A1CE8(igF32* self, igF32* other) {
    if (self[2] > self[5] || other[2] > other[5])
        return 0;
    if ((igU8)fn_800B0F94(self, other)) {
        if (self[2] <= other[2] && self[5] >= other[5] && self[3] <= other[3] &&
            self[6] >= other[6] && self[4] <= other[4] && self[7] >= other[7])
            return 2;
        return 1;
    }
    return 0;
}

extern "C" igS32 fn_800A1DDC(igF32* self, igF32* sphere) {
    if (!(igU8)fn_800A19B0(self, sphere))
        return 0;
    igF32 x = sphere[2];
    igF32 y = sphere[3];
    igF32 z = sphere[4];
    igF32 r = sphere[5];
    igF32 rr = r * r;
    igF32 x0 = x - self[2];
    igF32 y0 = y - self[3];
    igF32 z0 = z - self[4];
    igF32 x1 = x - self[5];
    igF32 y1 = y - self[6];
    igF32 z1 = z - self[7];
    if (rr > x0 * x0 || rr > y0 * y0 || rr > z0 * z0 || rr > x1 * x1 ||
        rr > y1 * y1 || rr > z1 * z1)
        return 1;
    return 2;
}

extern "C" igS32 fn_800A1EBC(igF32* self, igF32* seg) {
    if (self[2] > self[5])
        return 0;
    igU8 a = fn_800A1FA8(self, seg + 2) != 0;
    igF32 end[3];
    end[0] = seg[8] * seg[5] + seg[2];
    end[1] = seg[8] * seg[6] + seg[3];
    end[2] = seg[8] * seg[7] + seg[4];
    igU8 b = fn_800A1FA8(self, end) != 0;
    if (a && b)
        return 2;
    if (a || b || (igU8)fn_800A1B38(self, seg))
        return 1;
    return 0;
}

extern "C" igS32 fn_800A1FA8(igF32* self, const igF32* p) {
    if (self[2] <= p[0] && p[0] <= self[5] && self[3] <= p[1] &&
        p[1] <= self[6] && self[4] <= p[2] && p[2] <= self[7])
        return 2;
    return 0;
}

extern "C" void fn_800A2024(igF32* self, igF32* seg) {
    fn_800A21B8(self, seg + 2);
    igF32 end[3];
    end[0] = seg[8] * seg[5] + seg[2];
    end[1] = seg[8] * seg[6] + seg[3];
    end[2] = seg[8] * seg[7] + seg[4];
    fn_800A21B8(self, end);
}

extern "C" void fn_800A20A0(igF32* self, const igF32* other) {
    if (self[2] > other[2])
        self[2] = other[2];
    if (self[3] > other[3])
        self[3] = other[3];
    if (self[4] > other[4])
        self[4] = other[4];
    if (self[5] < other[5])
        self[5] = other[5];
    if (self[6] < other[6])
        self[6] = other[6];
    if (self[7] < other[7])
        self[7] = other[7];
}

extern "C" void fn_800A211C(igF32* self, const igF32* sphere) {
    igF32 r = sphere[5];
    if (r < lbl_801E6FC8)
        return;
    igF32 x = sphere[2];
    igF32 y = sphere[3];
    igF32 z = sphere[4];
    igF32 x0 = x - r, y0 = y - r, z0 = z - r;
    igF32 x1 = x + r, y1 = y + r, z1 = z + r;
    if (self[2] > x0)
        self[2] = x0;
    if (self[3] > y0)
        self[3] = y0;
    if (self[4] > z0)
        self[4] = z0;
    if (self[5] < x1)
        self[5] = x1;
    if (self[6] < y1)
        self[6] = y1;
    if (self[7] < z1)
        self[7] = z1;
}

extern "C" void fn_800A21B8(igF32* self, const igF32* p) {
    if (self[2] > p[0])
        self[2] = p[0];
    if (self[3] > p[1])
        self[3] = p[1];
    if (self[4] > p[2])
        self[4] = p[2];
    if (self[5] < p[0])
        self[5] = p[0];
    if (self[6] < p[1])
        self[6] = p[1];
    if (self[7] < p[2])
        self[7] = p[2];
}
