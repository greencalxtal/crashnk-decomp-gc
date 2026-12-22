// REL unit .text 0x16504..0x16FF0 (Camera): chase camera reset (fn_1_16504),
// position update (fn_1_16590) and wall collision (fn_1_16B5C).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same arithmetic and calls;
// the rest of the difference is scheduling, registers and stack temporaries.
// Names are local placeholders: only offsets and call targets are from retail.
// Axes: z is up, y is forward.
//
// Vec3 keeps an array and hands out references, and the operators take their
// left side by value: mwcc then keeps the temporaries on the stack like retail.

#include "fake_tgmath.h"

typedef float f32;
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

struct Vec3 {
    f32 v[3];
    const f32& X() const { return v[0]; }
    const f32& Y() const { return v[1]; }
    const f32& Z() const { return v[2]; }
    void set(const f32& ax, const f32& ay, const f32& az) { v[0] = ax; v[1] = ay; v[2] = az; }
    Vec3() {}
    Vec3(const f32& ax, const f32& ay, const f32& az) { set(ax, ay, az); }
    Vec3(const Vec3& o) { set(o.X(), o.Y(), o.Z()); }
    Vec3& operator=(const Vec3& o) { v[0] = o.X(); v[1] = o.Y(); v[2] = o.Z(); return *this; }
    void scale(f32 s) { v[0] *= s; v[1] *= s; v[2] *= s; }
    void add(const Vec3& o) { v[0] += o.v[0]; v[1] += o.v[1]; v[2] += o.v[2]; }
    void sub(const Vec3& o) { v[0] -= o.v[0]; v[1] -= o.v[1]; v[2] -= o.v[2]; }
    f32 length() const {
        f32 xx = v[0] * v[0], yy = v[1] * v[1], zz = v[2] * v[2];
        return sqrtf(xx + yy + zz);
    }
    void normalize() { scale(1.0f / length()); }
};

static inline Vec3 operator+(Vec3 a, const Vec3& b) { a.add(b); return a; }
static inline Vec3 operator-(const Vec3& a, const Vec3& b) { Vec3 r(a); r.sub(b); return r; }
static inline Vec3 operator*(Vec3 a, f32 s) { a.scale(s); return a; }

struct Matrix {
    f32 m[4][4];
    Vec3 translation() const { return Vec3(m[3][0], m[3][1], m[3][2]); }
};

struct Params {
    u8 pad0[8];
    Vec3 nearOffset;        // 0x008
    Vec3 farOffset;         // 0x014
    f32 minSpeed;           // 0x020
    f32 maxSpeed;           // 0x024
    u8 pad28[0x18];
    Vec3 altOffset;         // 0x040
    f32 blend;              // 0x04C
    f32 altBlend;           // 0x050
    u8 pad54[8];
    u8 scaleBlendByTime;    // 0x05C
    u8 pad5D[0x1F];
    f32 wallPull;           // 0x07C
    f32 wallProbe;          // 0x080
    f32 minWallAngle;       // 0x084
    f32 maxWallAngle;       // 0x088
    u8 pad8C[0x5C];
    Vec3 finishOffset;      // 0x0E8
    u8 padF4[0xD8];
    f32 enterTime;          // 0x1CC
    f32 exitTime;           // 0x1D0
    Vec3 stateOffset;       // 0x1D4
    u8 pad1E0[0x30];
    f32 startHeight;        // 0x210
    f32 startTime;          // 0x214
};

struct Camera {
    void* pool;             // 0x000
    const void* vtable;     // 0x004
    void* target;           // 0x008
    Params* params;         // 0x00C
    u8 pad10[8];
    Vec3 unk18;             // 0x018
    Vec3 offset;            // 0x024
    Vec3 unk30;             // 0x030
    Vec3 up;                // 0x03C
    u8 pad48[0xEE];
    u8 finished;            // 0x136
    u8 pad137[0x15];
    s32 state;              // 0x14C 0 off, 1 entering, 2 on, 3 leaving
    f32 stateTime;          // 0x150
    u8 pad154[0x168];
    f32 startElapsed;       // 0x2BC
};

struct Game {
    u8 pad0[0x180];
    s32 mode;               // 0x180
    u8 pad184[0xC8];
    s32 phase;              // 0x24C
};

struct Clock { u8 pad0[8]; u32 frameMs; };
struct ClockOwner { u8 pad0[4]; Clock* clock; };

extern "C" {
extern const f32 lbl_1_rodata_13E28; // 0.0f
extern const f32 lbl_1_rodata_13E2C; // 1.0f
extern Game* lbl_1_bss_28B0;
extern ClockOwner* lbl_1_bss_84C0;
extern f32 lbl_1_bss_5574;
extern signed char lbl_1_bss_5578;

u8 fn_1_612AC(void* racer);
void fn_1_17F40(Camera* self, Vec3* pos, Vec3* in, Vec3* out);
u8 fn_1_13ED8(Vec3* start, Vec3* end, f32 mode, u32 mask, Vec3* out);
}

static inline f32 Min(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 Clamp01(f32 t) { return Min(t, 1.0f) > 0.0f ? Min(t, 1.0f) : 0.0f; }
static inline f32 Fraction(const f32& v, const f32& lo, const f32& hi) {
    f32 range = hi - lo;
    f32 t;
    if (range > 0.0f) {
        t = (v - lo) / range;
        t = Clamp01(t);
    } else {
        t = v < lo ? 0.0f : 1.0f;
    }
    return t;
}
static inline Vec3 Lerp(const Vec3& a, const Vec3& b, f32 t) {
    return a * (1.0f - t) + b * t;
}
static inline f32 FrameSeconds() { return 0.001f * (f32)lbl_1_bss_84C0->clock->frameMs; }
static inline f32 Abs(f32 v) { return v < 0.0f ? -v : v; }

extern "C" void fn_1_16504(Camera* self, void* target) {
    self->target = target;
    self->offset = self->params ? self->params->nearOffset : Vec3(lbl_1_rodata_13E28, lbl_1_rodata_13E28, lbl_1_rodata_13E28);
    self->unk30.set(lbl_1_rodata_13E28, lbl_1_rodata_13E28, lbl_1_rodata_13E28);
    self->unk18.set(lbl_1_rodata_13E28, lbl_1_rodata_13E2C, lbl_1_rodata_13E28);
    self->up.set(lbl_1_rodata_13E28, lbl_1_rodata_13E28, lbl_1_rodata_13E2C);
}

// Moves the camera offset towards the one wanted for the speed and state.
extern "C" void fn_1_16590(Camera* self, void* racer, Matrix* mat, u8 alt, Vec3* out, f32 speed) {
    Vec3 want;
    if (!alt) {
        Params* p = self->params;
        want = Lerp(p->nearOffset, p->farOffset, Fraction(speed, p->minSpeed, p->maxSpeed));
    } else {
        want = self->params->altOffset;
    }
    Vec3 pos = mat->translation();
    fn_1_17F40(self, &pos, &want, &want);

    f32 blend = alt ? self->params->altBlend : self->params->blend;
    if (fn_1_612AC(racer)) {
        blend = 0.0f;
        want = self->params->finishOffset;
        if (!self->finished) self->offset = want;
        self->finished = 1;
    } else {
        if (self->finished) self->offset = want;
        self->finished = 0;
    }

    if (self->state != 0) {
        // Uninitialised in retail too for a state above 3 (f30 is never loaded).
        f32 t;
        switch (self->state) {
        case 0: t = 0.0f; break;
        case 1: t = self->stateTime / self->params->enterTime; break;
        case 2: t = 1.0f; break;
        case 3: t = 1.0f - self->stateTime / self->params->exitTime; break;
        }
        want = Lerp(want, self->params->stateOffset, t);
    }

    if (lbl_1_bss_28B0->mode != 4) {
        switch (lbl_1_bss_28B0->phase) {
        case 0: case 1: case 2: case 3: case 4: case 5:
            self->startElapsed = 0.0f;
            break;
        default:
            self->startElapsed += FrameSeconds();
            break;
        }
        if (self->startElapsed < self->params->startTime) {
            want.v[2] += self->params->startHeight *
                      ((self->params->startTime - self->startElapsed) / self->params->startTime);
        }
    }

    f32 t = blend;
    if (self->params->scaleBlendByTime) {
        f32 dt = FrameSeconds();
        if (!lbl_1_bss_5578) {
            lbl_1_bss_5578 = 1;
            lbl_1_bss_5574 = 150.0f;
        }
        t = Min(t * (dt * lbl_1_bss_5574), 1.0f);
    }
    *out = self->offset + (want - self->offset) * t;
    self->offset = *out;
}

// Pulls the camera position in front of a wall between it and the target.
// *lift gets the height the pull added.
extern "C" void fn_1_16B5C(Camera* self, Vec3* pos, Vec3* dir, Vec3* out, f32* lift, f32 angle) {
    f32 rise = 0.0f;
    Vec3 pull = *dir;
    Vec3 result = *pos;
    Vec3 end = *pos;
    pull.normalize();
    pull.scale(self->params->wallPull);
    end.sub(pull);
    Vec3 start = *dir;
    start.normalize();
    start.scale(self->params->wallProbe);
    start.add(*pos);
    Vec3 hitPos;
    u8 hit = 0;
    if (Abs(angle) < self->params->maxWallAngle) {
        hit = fn_1_13ED8(&start, &end, 0.0f, 0x3FFFFE, &hitPos);
    }
    if (hit) {
        result = hitPos;
        result.add(pull);
        f32 t = 1.0f - Fraction(Abs(angle), self->params->minWallAngle, self->params->maxWallAngle);
        result = Lerp(*pos, result, t);
        rise = result.v[2] - pos->v[2];
    }
    *out = result;
    *lift = rise;
}
