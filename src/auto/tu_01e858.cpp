// REL unit .text 0x1E858..0x1EE34: update of the smoothed follow camera. The
// forward axis eases towards the player's one; when the line from below the
// player to the eye hits the world, eye and target move together to the hit
// point pushed out along the up axis.
// Names are local placeholders: only offsets and call targets are verified.

#include "fake_tgmath.h"

#pragma pool_data off

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3& operator=(const Vec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    Vec3& operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
};

struct Mtx {
    Vec3 right;    // 0x00
    f32 rightW;    // 0x0C
    Vec3 forward;  // 0x10
    f32 forwardW;  // 0x1C
    Vec3 up;       // 0x20
    f32 upW;       // 0x2C
    Vec3 pos;      // 0x30
    f32 posW;      // 0x3C
};

// Retail does not fuse the sum.
static inline f32 length(const Vec3& v) {
    f32 xx = v.x * v.x;
    f32 yy = v.y * v.y;
    f32 zz = v.z * v.z;
    f32 sum = xx + yy;
    sum = zz + sum;
    return sqrtf(sum);
}

struct Params {
    void* pool;   // 0x00
    void* vtbl;   // 0x04
    Vec3 eye;     // 0x08
    Vec3 target;  // 0x14
    f32 radius;   // 0x20
    f32 pushOut;  // 0x24
    f32 follow;   // 0x28
};

struct SmoothCam {
    void* pool;      // 0x00
    void* vtbl;      // 0x04
    s32 player;      // 0x08
    Params* params;  // 0x0C
    Vec3 dir;        // 0x10
};

struct PlayerState {
    u8 pad0[0x34];
    u8 f34;  // 0x34
};

struct Player {
    u8 pad0[8];
    PlayerState* state;  // 0x08
    u8 pad0C[4];
    u32 flags;  // 0x10
};

struct TimeRec {
    u8 pad0[8];
    u32 delta;  // 0x08, milliseconds
};

struct TimeHolder {
    void* f0;
    TimeRec* rec;  // 0x04
};

// Function-local statics of this function, inside the bss object at 0x65A0.
struct Statics {
    u8 pad0[0x38C];
    f32 halfRay;   // 0x38C
    s8 rayInit;    // 0x390
    u8 pad391[3];
    f32 rate;      // 0x394
    s8 rateInit;   // 0x398
};

extern "C" TimeHolder* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_12C5C;
extern "C" Statics lbl_1_bss_65A0;

extern "C" Player* fn_1_4ED10(void* mgr, s32 index);
extern "C" void fn_800A66FC(Mtx* m);
extern "C" void fn_1_59DE8(Player* player, Mtx* out);
extern "C" void fn_800A8D9C(const Mtx* m, const Vec3* in, Vec3* out, s32 count);
extern "C" u8 fn_1_13ED8(const Vec3* start, const Vec3* end, f32 radius, u32 mask, Vec3* hit);
extern "C" void fn_800A7B64(void* out, const Vec3* eye, const Vec3* target, const Vec3* up);
extern "C" void fn_1_18E40(Mtx* m, const Vec3* forward);

extern "C" void fn_1_1E858(SmoothCam* self, void* out) {
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (!player || !(player->flags & 4)) {
        return;
    }
    if (player->state->f34) {
        return;
    }

    Mtx m;
    fn_800A66FC(&m);
    fn_1_59DE8(player, &m);

    Vec3 dir = m.forward;
    f32 seconds = 0.001f * (f32)lbl_1_bss_84C0->rec->delta;
    if (!lbl_1_bss_65A0.rateInit) {
        lbl_1_bss_65A0.rateInit = 1;
        lbl_1_bss_65A0.rate = 150.0f;
    }
    f32 t = self->params->follow * (seconds * lbl_1_bss_65A0.rate);
    t = t < 1.0f ? t : 1.0f;
    Vec3 step = dir;
    step -= self->dir;
    step *= t;
    Vec3 eased = self->dir;
    eased += step;
    dir = eased;
    fn_1_18E40(&m, &dir);
    self->dir = dir;

    Vec3 eye = self->params->eye;
    Vec3 target = self->params->target;
    fn_800A8D9C(&m, &target, &target, 1);
    fn_800A8D9C(&m, &eye, &eye, 1);
    if (!lbl_1_bss_65A0.rayInit) {
        lbl_1_bss_65A0.rayInit = 1;
        lbl_1_bss_65A0.halfRay = 2.0f;
    }

    Vec3 up = m.up;
    Vec3 start = up;
    Vec3 end = up;
    start *= lbl_1_bss_65A0.halfRay;
    end *= -1.0f * lbl_1_bss_65A0.halfRay;
    start += eye;
    end += eye;
    Vec3 hit;
    if (fn_1_13ED8(&start, &end, self->params->radius, 0x3FFFFE, &hit)) {
        Vec3 push = up;
        push *= self->params->pushOut;
        hit += push;
        Vec3 diff = hit;
        diff -= end;
        if (length(diff) > lbl_1_bss_65A0.halfRay) {
            Vec3 move = hit;
            move -= eye;
            eye += move;
            target += move;
        }
    }
    Vec3 viewUp = m.up;
    fn_800A7B64(out, &eye, &target, &viewUp);
}
