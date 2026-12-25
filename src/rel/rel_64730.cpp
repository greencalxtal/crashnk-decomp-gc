// REL unit .text 0x64730..0x653A8: AI path-follower helpers (kart "driver"
// object, layout in include/rel/drv_64170.h). The driver holds a path handle,
// the current/next path node with their points, a plane built from the kart
// direction, a look-ahead point, and the pad input block that fn_1_64C58 copies,
// edits and hands to fn_1_53C40.
//
// EQUIVALENT, not matching (see the EQUIVALENT doc): same calls, field offsets
// and constants as retail; only offsets, constants and call targets are
// verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"
#include "rel/drv_64170.h"

extern "C" {
void fn_1_53C40(Drv* self, DrvPad* pad);
void fn_1_6554C(Drv* self);
void fn_1_755AC(DrvPath* path, DrvVec* out, int node, f32 t);
int fn_1_75748(DrvPath* path, DrvVec* pos, f32 t);
int fn_1_757EC(DrvPath* path, int node);
double fn_80082188(double);
void fn_800A9D7C(void* plane, DrvVec* point, DrvVec* dir);
void fn_800A9EA4(void* plane, DrvVec* point, DrvVec* out);
void fn_800AD76C(DrvVec* v, DrvVec* b);
}

static inline u8 isSideState(Drv* self) {
    int st = self->kart->state;
    u8 r = 0;
    if (st == 6 || st == 5) r = 1;
    return r;
}

static inline f32 len2(const DrvVec& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static inline f32 len3(const DrvVec& v) {
    return sqrtf(len2(v));
}

static inline DrvVec vget(const DrvVec& v) {
    DrvVec r = v;
    return r;
}

extern "C" {

void fn_1_647E0(Drv* self);

// Sets the path handle and, when non-null, resets the node indices.
void fn_1_64730(Drv* self, DrvPath* path) {
    self->path = path;
    if (self->path != 0) {
        self->node = 0;
        self->node2 = 0;
        self->node3 = 0;
        fn_1_6554C(self);
        fn_1_647E0(self);
    }
}

// Requests a reverse/reset (+0x204, +0x206) unless one is pending or the
// kart is in state 5/6.
void fn_1_64784(Drv* self) {
    if (self->b206 != 0) return;
    if (self->b204 != 0) return;
    if (self->b205 != 0) return;
    if (isSideState(self)) return;
    self->b206 = 1;
    self->b204 = 1;
}

// Re-seeds the path position: nearest node to the kart, its successor, the
// plane through the node along the body direction, and the squared distance.
void fn_1_647E0(Drv* self) {
    if (self->path != 0) {
        DrvVec pos = vget(self->pos);
        self->node = fn_1_75748(self->path, &pos, self->pathT);
        fn_1_755AC(self->path, &self->nodePos, self->node, self->pathT);
        self->node2 = fn_1_757EC(self->path, self->node);
        fn_1_755AC(self->path, &self->nextPos, self->node2, self->pathT);
        DrvBody* body = self->kart->holder->body;
        self->nrm = body->up;
        self->nrm.x *= -1.0f;
        self->nrm.y *= -1.0f;
        self->nrm.z *= -1.0f;
        DrvVec dir = self->nrm;
        DrvVec p = self->nodePos;
        fn_800A9D7C(self->plane, &p, &dir);
        DrvVec d;
        d.x = self->nextPos.x - self->nodePos.x;
        d.y = self->nextPos.y - self->nodePos.y;
        d.z = self->nextPos.z - self->nodePos.z;
        self->segLen2 = len2(d);
        self->b209 = 0;
    }
}

// Computes the look-ahead vector (+0x1E4 length squared, +0x1E8 target).
void fn_1_64994(Drv* self) {
    DrvBody* body = self->kart->holder->body;
    DrvVec v;
    if (self->f1F8 < 0.0000005f) {
        v = body->vel;
        f32 xx = v.x * v.x;
        f32 yy = v.y * v.y;
        f32 zz = v.z * v.z;
        f32 inv = 1.0f / sqrtf(zz + (xx + yy));
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    } else {
        v = body->dir;
    }
    f32 s = self->lookLen;
    v.x *= s;
    v.y *= s;
    v.z *= s;
    // separate squares: retail does not fuse these multiply-adds
    f32 xx = v.x * v.x;
    f32 yy = v.y * v.y;
    f32 zz = v.z * v.z;
    self->lookRad2 = zz + (xx + yy);
    self->look = self->pos;
    self->look.x += v.x;
    self->look.y += v.y;
    self->look.z += v.z;
}

// Returns non-zero when the kart is within reach of the current segment end:
// closer than the look-ahead radius to node +0x190, or nearer than the
// segment length (+0x1AC) to node +0x1A0.
u8 fn_1_64B48(Drv* self) {
    DrvVec pos = self->pos;
    DrvVec a = self->nodePos;
    DrvVec d;
    d.x = a.x - pos.x;
    d.y = a.y - pos.y;
    d.z = a.z - pos.z;
    if (len2(d) < self->lookRad2) return 1;
    DrvVec b = self->nextPos;
    DrvVec e;
    e.x = b.x - pos.x;
    e.y = b.y - pos.y;
    e.z = b.z - pos.z;
    return len2(e) < self->segLen2;
}

static void fn_1_64D34(Drv* self, DrvPad* pad);
static void fn_1_64E68(Drv* self, DrvPad* pad);
static void fn_1_64EF4(Drv* self, DrvPad* pad);

// Builds the pad input from the stored one, steering (+0x1FC), throttle
// (+0x200) and flags, then submits it.
void fn_1_64C58(Drv* self) {
    DrvPad pad = self->pad;
    fn_1_64D34(self, &pad);
    fn_1_64E68(self, &pad);
    fn_1_64EF4(self, &pad);
    if (pad.b[2] != 0) {
        pad.b[2] = 0;
    } else {
        pad.b[2] = self->b208;
    }
    fn_1_53C40(self, &pad);
}

static inline f32 clamp1(f32 x) {
    f32 m = x < 1.0f ? x : 1.0f;
    if (m > -1.0f) return x < 1.0f ? x : 1.0f;
    return -1.0f;
}

// Steering axis: the angle at +0x1FC, remapped by the kart state.
static void fn_1_64D34(Drv* self, DrvPad* pad) {
    int st = self->kart->state;
    f32 r;
    if (st == 6) {
        r = clamp1(2.0f * self->angle + 1.0f);
    } else if (st == 5) {
        r = clamp1(2.0f * self->angle - 1.0f);
    } else {
        r = clamp1(self->angle);
    }
    pad->f[0] = -r;
    pad->f[1] = pad->f[0];
}

// Throttle/brake axes from +0x200 and the button byte from +0x207.
static void fn_1_64E68(Drv* self, DrvPad* pad) {
    f32 v = self->throttle;
    if (v >= 0.0f) {
        f32 a = v < 1.0f ? v : 1.0f;
        pad->f[2] = a;
        pad->f[3] = 0.0f;
    } else {
        f32 b = 2.0f * -v;
        f32 a = b < 1.0f ? b : 1.0f;
        pad->f[2] = 0.0f;
        pad->f[3] = a;
    }
    pad->f[4] = 0.0f;
    pad->b[1] = self->b207;
}

static void fn_1_64EF4(Drv* self, DrvPad* pad) {
    if (self->b204 != 0) {
        if (isSideState(self)) {
            pad->b[0] = 0;
            return;
        }
        pad->b[0] = 1;
        return;
    }
    pad->b[0] = self->b206;
}

// Steering angle to the next node: angle (+0x1FC) between the in-plane vectors
// kart->node(+0x190) and kart->look-ahead(+0x1E8), signed by the side of the
// plane normal (+0x1B0).
void fn_1_64F4C(Drv* self) {
    DrvVec pos = self->pos;
    DrvVec proj;
    fn_800A9EA4(self->plane, &pos, &proj);
    DrvVec n;
    n.x = self->nodePos.x - proj.x;
    n.y = self->nodePos.y - proj.y;
    n.z = self->nodePos.z - proj.z;
    DrvVec target = self->look;
    DrvVec tproj;
    fn_800A9EA4(self->plane, &target, &tproj);
    DrvVec m;
    m.x = tproj.x - proj.x;
    m.y = tproj.y - proj.y;
    m.z = tproj.z - proj.z;
    f32 l1 = len3(n);
    f32 l2 = len3(m);
    f32 c = (n.x * m.x + n.y * m.y + n.z * m.z) / (l1 * l2);
    f32 c2 = -1.0f;
    if (c > -1.0f) c2 = c;
    if (c2 < 1.0f) {
        if (c > -1.0f) {
        } else {
            c = -1.0f;
        }
    } else {
        c = 1.0f;
    }
    self->angle = (f32)fn_80082188(c);
    if (self->b206 != 0) {
        if (!isSideState(self)) {
            f32 lim = 0.0000005f + self->kart->minAngle;
            if (self->angle < lim) self->angle = lim;
        }
    }
    DrvVec cr = n;
    fn_800AD76C(&cr, &m);
    if (cr.x * self->nrm.x + cr.y * self->nrm.y + cr.z * self->nrm.z > 0.0f) {
        self->angle = -self->angle;
    }
}
}
