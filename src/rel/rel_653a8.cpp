// main_rel unit .text 0x653A8-0x65C60: the driver's throttle solver
// (fn_1_653A8), the path-follow step that builds the look-ahead frame
// (fn_1_6554C), the lookahead-state flag updates (fn_1_6581C, fn_1_65970)
// and the lateral-offset projection (fn_1_65A50).
//
// EQUIVALENT, not matching (see the equivalents log): same calls, argument
// values, field offsets, constants and branch structure as the retail
// disassembly. sqrt is sqrtf (retail runs frsqrte with three Newton steps and
// multiplies by x; same value within an ulp). Dead stack spills are omitted.
//
// Constants are the rodata labels (lbl_1_rodata_*); their values are not named.

#include "fake_tgmath.h"
#include "rel/drv_64170.h"

#define F32AT(p, o) (*(f32*)((u8*)(p) + (o)))

extern f32 lbl_1_rodata_147F8;
extern f32 lbl_1_rodata_14804;
extern f32 lbl_1_rodata_14818;
extern f32 lbl_1_rodata_14824;
extern f32 lbl_1_rodata_14828;
extern f32 lbl_1_rodata_1482C;
extern f32 lbl_1_rodata_14830;
extern f32 lbl_1_rodata_14834;
extern f32 lbl_1_rodata_14838;
extern f32 lbl_1_rodata_1483C;

extern "C" {
void fn_1_755AC(DrvPath* path, DrvVec* out, int node, f32 t);
f32 fn_1_942A4(void* k);
int fn_1_941F4(void* k, f32 margin);
void fn_800A9D7C(void* plane, DrvVec* point, DrvVec* dir);
}

// Throttle for the kart state: states 5/6 use the stored value at +0x1F4,
// otherwise a clamped lateral term. State 4 zeroes it.
extern "C" void fn_1_653A8(Drv* self) {
    DrvKart* k = self->kart;
    if (k->state == 4) {
        self->throttle = lbl_1_rodata_147F8;
        return;
    }
    f32 f6;
    if (k->state == 6 || k->state == 5) {
        f6 = F32AT(self, 0x1F4);
    } else {
        f32 a = self->angle;
        if (a < lbl_1_rodata_147F8) a = -a;
        f32 f1 = F32AT(k, 0x470) - F32AT(self, 0x17C) * a;
        if (f1 < lbl_1_rodata_14824) f1 = lbl_1_rodata_14824;
        f6 = F32AT(self, 0x1F4);
        if (f6 >= f1) f6 = f1;
    }
    if (self->b205 != 0 && f6 > F32AT(self, 0x188)) f6 = F32AT(self, 0x188);

    f32 f3 = f6 - self->f1F8;
    if (f3 < lbl_1_rodata_14828) {
        f32 a = f3;
        if (a < lbl_1_rodata_147F8) a = -a;
        self->throttle = f3 / F32AT(k, 0x470) + f3 * a;
    } else if (f3 < lbl_1_rodata_147F8) {
        self->throttle = lbl_1_rodata_147F8;
    } else {
        f32 f5 = f3;
        if (f5 > lbl_1_rodata_147F8) f5 = sqrtf(f5);
        self->throttle = f6 / F32AT(k, 0x470) + f5;
    }
}

// Look-ahead frame: scaled up vector, the plane through the node point,
// the segment length and the node-relative direction to the path point.
extern "C" void fn_1_6554C(Drv* self) {
    if (self->b205 != 0) {
        f32 f1 = F32AT(self, 0x1D8);
        if (f1 > lbl_1_rodata_1482C) {
            self->pathT = lbl_1_rodata_14818;
        } else if (f1 < lbl_1_rodata_14830) {
            self->pathT = lbl_1_rodata_14804;
        } else {
            self->pathT = lbl_1_rodata_147F8;
        }
        self->lookLen = F32AT(self, 0x184);
    } else {
        self->pathT = F32AT(self, 0x1D8);
        self->lookLen = F32AT(self, 0x180);
    }

    fn_1_755AC(self->path, &self->nextPos, self->node2, self->pathT);

    DrvKart* k = self->kart;
    f32 c = lbl_1_rodata_14804;
    DrvBody* body = k->holder->body;
    DrvVec up = body->up;
    self->nrm.x = up.x * c;
    self->nrm.y = up.y * c;
    self->nrm.z = up.z * c;

    DrvVec np = self->nodePos;
    DrvVec nrm = self->nrm;
    fn_800A9D7C(self->plane, &np, &nrm);

    f32 dx = self->nextPos.x - self->nodePos.x;
    f32 dy = self->nextPos.y - self->nodePos.y;
    f32 dz = self->nextPos.z - self->nodePos.z;
    self->segLen2 = dx * dx + dy * dy + dz * dz;

    DrvVec pos;
    fn_1_755AC(self->path, &pos, self->node3, self->pathT);
    self->dirTo = pos;
    self->dirTo.x -= self->nodePos.x;
    self->dirTo.y -= self->nodePos.y;
    self->dirTo.z -= self->nodePos.z;

    f32 len = self->dirTo.x * self->dirTo.x + self->dirTo.y * self->dirTo.y +
              self->dirTo.z * self->dirTo.z;
    if (len > lbl_1_rodata_147F8) len = sqrtf(len);
    f32 inv = lbl_1_rodata_14818 / len;
    self->dirTo.x *= inv;
    self->dirTo.y *= inv;
    self->dirTo.z *= inv;
}

// Lookahead-state flag at +0x206 for kart states 5/6 and the state-4 bump.
extern "C" void fn_1_6581C(Drv* self) {
    DrvKart* k = self->kart;
    int st = k->state;
    if (st == 6 || st == 5) {
        if (self->b205 != 0) {
            self->b206 = 0;
        } else if (fn_1_941F4(k, lbl_1_rodata_14834)) {
            self->b206 = 0;
        } else if (st == 6) {
            f32 a = self->angle;
            if (a > F32AT(self, 0x178) || a < -F32AT(self, 0x174)) self->b206 = 0;
        } else {
            f32 a = self->angle;
            if (a < -F32AT(self, 0x178) || a > F32AT(self, 0x174)) self->b206 = 0;
        }
    } else if (self->b204 == 0) {
        u8 keep = 0;
        if (st == 4 && k->bump > lbl_1_rodata_147F8) keep = 1;
        if (!keep) self->b206 = 0;
    }
}

// Flag at +0x207: the speed at +0x1F4 above the kart's +0x470 limit and the
// kart speed above the blended threshold.
extern "C" void fn_1_65970(Drv* self) {
    DrvKart* k = self->kart;
    int st = k->state;
    self->b207 = 0;
    if (st == 6 || st == 5) {
        f32 f1 = F32AT(self, 0x1F4);
        f32 f2 = F32AT(k, 0x470);
        if (f1 > f2) {
            f32 f3 = f1 - f2;
            f2 = f3 / (lbl_1_rodata_14838 - f2);
            f32 f31 = f2 * lbl_1_rodata_1482C + lbl_1_rodata_1482C;
            if (f31 > lbl_1_rodata_1483C) f31 = lbl_1_rodata_1483C;
            if (fn_1_942A4(k) > f31) self->b207 = 1;
        }
    }
}

// Lateral offset: the node-to-position vector with its component along the
// path direction removed, stored in the kart at +0x510; +0x51C gets 1.0.
extern "C" void fn_1_65A50(Drv* self) {
    if (self->b209 == 0) return;
    DrvKart* k = self->kart;
    f32 vx = self->nodePos.x - self->pos.x;
    f32 vy = self->nodePos.y - self->pos.y;
    f32 vz = self->nodePos.z - self->pos.z;
    f32 dot = vy * self->dirTo.y + vx * self->dirTo.x;
    dot = vz * self->dirTo.z + dot;
    f32 m = -dot;
    F32AT(k, 0x510) = self->dirTo.x * m + vx;
    F32AT(k, 0x514) = self->dirTo.y * m + vy;
    F32AT(k, 0x518) = self->dirTo.z * m + vz;
    F32AT(k, 0x51C) = lbl_1_rodata_14818;
}
