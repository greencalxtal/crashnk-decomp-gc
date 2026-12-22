// REL unit .text 0x18248..0x18E40 (Camera): the chase camera's view matrix.
//
// fn_1_18248 pushes the camera back along its view axis while an effect timer
// runs; fn_1_18384 turns the kart matrix into the smoothed camera matrix (up
// vector blended towards the track normal, then low-pass filtered).
// Names are local placeholders: only offsets, constants and call targets are
// from retail. Statement and declaration order set the stack slots and
// registers.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;

    // Access through a cast keeps the temporaries in memory, as retail does.
    f32& operator[](int i) { return ((f32*)this)[i]; }
    const f32& operator[](int i) const { return ((const f32*)this)[i]; }

    Vec3() {}
    Vec3(f32 ax, f32 ay, f32 az) { (*this)[0] = ax; (*this)[1] = ay; (*this)[2] = az; }
    Vec3(const Vec3& o) { (*this)[0] = o[0]; (*this)[1] = o[1]; (*this)[2] = o[2]; }
    Vec3& operator=(const Vec3& o) {
        (*this)[0] = o[0];
        (*this)[1] = o[1];
        (*this)[2] = o[2];
        return *this;
    }
    Vec3& operator+=(const Vec3& o) {
        (*this)[0] += o[0];
        (*this)[1] += o[1];
        (*this)[2] += o[2];
        return *this;
    }
    Vec3& operator-=(const Vec3& o) {
        (*this)[0] -= o[0];
        (*this)[1] -= o[1];
        (*this)[2] -= o[2];
        return *this;
    }
    Vec3& operator*=(f32 s) {
        (*this)[0] *= s;
        (*this)[1] *= s;
        (*this)[2] *= s;
        return *this;
    }
    f32 LengthSq() const {
        f32 xx = (*this)[0] * (*this)[0];
        f32 yy = (*this)[1] * (*this)[1];
        f32 zz = (*this)[2] * (*this)[2];
        return zz + (xx + yy);
    }
};

struct Mat4 {
    f32 m[4][4];

    void Row(s32 i, Vec3& dst) const {
        f32 x, z, y;
        x = m[i][0];
        y = m[i][1];
        z = m[i][2];
        Vec3 r(x, y, z);
        dst = r;
    }
    Vec3& Pos() { return *(Vec3*)m[3]; }
};

struct CameraConfig {
    u8 pad00[0x34];
    f32 speedLo;        // 0x34
    f32 speedHi;        // 0x38
    f32 followRate;     // 0x3C
    u8 pad40[0x18];
    f32 blend58;        // 0x58
    u8 useFrameTime;    // 0x5C
    u8 clampDown;       // 0x5D
    u8 clampUp;         // 0x5E
    u8 pad5F;
    f32 blendMax;       // 0x60
    Vec3 offset;        // 0x64
    u8 pad70[0xC4 - 0x70];
    f32 fadeIn;         // 0xC4
    f32 fadeOut;        // 0xC8
    u8 padCC[0xF4 - 0xCC];
    f32 airBase;        // 0xF4
    f32 airRise;        // 0xF8
    f32 airFall;        // 0xFC
    f32 blendRate;      // 0x100
    u8 pad104[0x1E0 - 0x104];
    f32 pushSpeed;      // 0x1E0
    f32 pushBase;       // 0x1E4
};

struct Camera {
    u8 pad00[8];
    s32 player;         // 0x08
    CameraConfig* cfg;  // 0x0C
    u8 pad10[8];
    Vec3 up;            // 0x18
    u8 pad24[0x48 - 0x24];
    Mat4 basis;         // 0x48
    u8 pad88[8];
    f32 fadeA;          // 0x90
    f32 fadeB;          // 0x94
    u8 fading;          // 0x98
    u8 pad99[0x138 - 0x99];
    f32 blend;          // 0x138
    f32 airTime;        // 0x13C
    u8 pad140[0x164 - 0x140];
    f32 pushTime;       // 0x164
};

struct KartState {
    u8 pad000[0x3E0];
    s32 state;          // 0x3E0
    u8 pad3E4[0x4A8 - 0x3E4];
    f32 speed4A8;       // 0x4A8

    u8 InAir() const { return state == 6 || state == 5; }
    f32 AirSpeed() const { return InAir() ? speed4A8 : 0.0f; }
};

struct Kart {
    u8 pad00[4];
    KartState* state;   // 0x04
};

struct FrameTicks {
    u8 pad00[8];
    u32 ms;             // 0x08
};

struct FrameClock {
    u8 pad00[4];
    FrameTicks* ticks;  // 0x04
};

// Function-local statics of retail, addressed from the TU's .bss base.
struct CameraStatics {
    u8 pad000[0x4D4];
    f32 followFps;      // 0x4D4
    s8 followFpsInit;   // 0x4D8
    u8 pad4D9[3];
    f32 blendFps;       // 0x4DC
    s8 blendFpsInit;    // 0x4E0
};

extern "C" {
extern FrameClock* lbl_1_bss_84C0;
extern void* lbl_1_bss_12C5C;
extern CameraStatics lbl_1_bss_50A0;

void fn_800A6E3C(Mat4* dst, const Mat4* src);
void fn_800A82D4(s32* status, Mat4* dst, const Mat4* src);
void fn_800A8D18(const Mat4* m, const Vec3* in, Vec3* out, u32 count);
Kart* fn_1_4EDD8(void* list, s32 index);
void fn_1_18E40(Mat4* m, const Vec3* up);
void fn_1_1B96C(Camera* self, const Vec3* from, const Vec3* to, u8 fading,
                Vec3* out, f32 a, f32 b, f32 fadeOut, f32 fadeIn);
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static inline f32 FrameSeconds() {
    return 0.001f * (f32)lbl_1_bss_84C0->ticks->ms;
}

static inline void Normalize(Vec3& v) {
    f32 inv = 1.0f / sqrtf(v.LengthSq());
    v *= inv;
}

static inline f32 Ramp(f32 x, f32 lo, f32 hi) {
    if (hi - lo > 0.0f) {
        f32 t = (x - lo) / (hi - lo);
        return MAX(MIN(t, 1.0f), 0.0f);
    }
    return x < lo ? 0.0f : 1.0f;
}

extern "C" void fn_1_18248(Camera* self, u8 active, const Mat4* src, Mat4* dst) {
    if (active) {
        self->pushTime += FrameSeconds();
    } else {
        self->pushTime = 0.0f;
        fn_800A6E3C(dst, src);
        return;
    }
    Vec3 push;
    Vec3 row;
    src->Row(2, row);
    push = row;
    push *= self->cfg->pushSpeed * self->pushTime + self->cfg->pushBase;
    fn_800A6E3C(dst, src);
    dst->Pos() += push;
}

extern "C" void fn_1_18384(Camera* self, const Mat4* kart, const Vec3* heading,
                           u8 follow, u8 airborne, u8 falling, u8 unused,
                           f32 speed, Mat4* out) {
    CameraStatics* statics = &lbl_1_bss_50A0;
    fn_800A6E3C(out, kart);

    f32 step;
    Vec3 dir = *heading;
    Normalize(dir);
    Vec3 offset = self->cfg->offset;

    if (!follow) {
        fn_800A8D18(out, &offset, &offset, 1);
        fn_800A6E3C(&self->basis, kart);
    } else {
        Mat4 inverse;
        s32 status;
        fn_800A6E3C(&inverse, out);
        fn_800A82D4(&status, &inverse, &inverse);
        Vec3 local = dir;
        fn_800A8D18(&inverse, &local, &local, 1);
        if (local.z < 0.999f && local.z > -0.999f) {
            local.z = 0.0f;
            Normalize(local);
        }
        Vec3 world = local;
        fn_800A8D18(out, &world, &world, 1);
        fn_800A6E3C(&self->basis, kart);
        fn_1_18E40(&self->basis, &world);
        fn_800A8D18(&self->basis, &offset, &offset, 1);
    }
    out->Pos() += offset;

    Vec3 kartUp;
    Vec3 up;
    Vec3 from;
    Vec3 to;
    Vec3 row;
    f32 rx, ry, rz;
    rx = out->m[1][0];
    ry = out->m[1][1];
    rz = out->m[1][2];
    row = Vec3(rx, ry, rz);
    kartUp = row;
    f32 blend = Ramp(speed, self->cfg->speedLo, self->cfg->speedHi);
    if (!airborne && !falling) {
        blend = MIN(blend, self->cfg->blendMax);
        self->airTime = 0.0f;
    }
    if (follow) {
        blend = 1.0f;
    }
    if (airborne) {
        blend = self->cfg->blend58;
        self->airTime = fn_1_4EDD8(lbl_1_bss_12C5C, self->player)->state->AirSpeed();
    }
    if (falling) {
        blend = self->cfg->airBase;
        blend += self->airTime * (self->airTime > 0.0f ? self->cfg->airRise : self->cfg->airFall);
    }

    f32 rate = self->cfg->blendRate;
    if (self->cfg->useFrameTime) {
        f32 dt = FrameSeconds();
        if (!statics->blendFpsInit) {
            statics->blendFpsInit = 1;
            statics->blendFps = 150.0f;
        }
        rate *= dt * statics->blendFps;
        rate = MIN(rate, 1.0f);
    }
    f32 cur, t;
    cur = self->blend;
    step = blend - cur;
    step *= rate;
    t = cur + step;
    self->blend = t;

    Vec3 sum;
    Vec3 b;
    Vec3 a = kartUp;
    a *= 1.0f - t;
    b = dir;
    b *= t;
    sum = a;
    sum += b;
    up = sum;

    f32 followRate = self->cfg->followRate;
    if (self->cfg->useFrameTime) {
        f32 dt = FrameSeconds();
        if (!statics->followFpsInit) {
            statics->followFpsInit = 1;
            statics->followFps = 150.0f;
        }
        followRate *= dt * statics->followFps;
        followRate = MIN(followRate, 1.0f);
    }
    Vec3 next;
    Vec3 delta = up;
    delta -= self->up;
    delta *= followRate;
    next = self->up;
    next += delta;
    up = next;
    Normalize(up);
    self->up = up;

    from.x = up.x;
    from.y = up.y;
    from.z = up.z;
    to.x = up.x;
    to.y = up.y;
    to.z = up.z;
    if (self->cfg->clampDown) {
        from.z = MIN(from.z, 0.0f);
        Normalize(from);
    }
    if (self->cfg->clampUp) {
        from.z = MAX(from.z, 0.0f);
        Normalize(from);
    }
    fn_1_1B96C(self, &from, &to, self->fading, &up, self->fadeA, self->fadeB,
               self->cfg->fadeOut, self->cfg->fadeIn);
    Normalize(up);
    fn_1_18E40(out, &up);
}
