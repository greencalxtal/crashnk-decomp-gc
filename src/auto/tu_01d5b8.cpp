// REL unit .text 0x1D5B8..0x1DAD4: update of the orbit camera. It circles the
// player at the parameter offsets; when the line from below the player to the
// eye hits the world, the eye moves to the hit point pushed out along the up
// axis.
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
    void set(double ax, double ay, double az) { x = ax; y = ay; z = az; }
    Vec3& operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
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

struct Mtx {
    Vec3 right;    // 0x00
    f32 rightW;    // 0x0C
    Vec3 forward;  // 0x10
    f32 forwardW;  // 0x1C
    Vec3 up;       // 0x20
    f32 upW;       // 0x2C
    Vec3 pos;      // 0x30
    f32 posW;      // 0x3C
    Vec3 getUp() const { Vec3 r(up); return r; }
};

static inline Vec3 zAxis() {
    Vec3 r(0.0f, 0.0f, 1.0f);
    return r;
}

struct Params {
    void* pool;   // 0x00
    void* vtbl;   // 0x04
    Vec3 eye;     // 0x08
    Vec3 target;  // 0x14
    f32 radius;   // 0x20
    f32 pushOut;  // 0x24
    f32 spin;     // 0x28, degrees per second
};

struct OrbitCam {
    void* pool;      // 0x00
    void* vtbl;      // 0x04
    s32 player;      // 0x08
    Params* params;  // 0x0C
    f32 angle;       // 0x10
    u8 clockwise;    // 0x14
    u8 hasMtx;       // 0x15
    u8 pad16[2];
    Mtx mtx;  // 0x18
};

struct PlayerState {
    u8 pad0[0x34];
    u8 f34;  // 0x34
    u8 pad35[0x7E];
    u8 fB3;  // 0xB3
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

extern "C" TimeHolder* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_12C5C;
extern "C" f32 lbl_1_bss_61FC;  // function-local static: half length of the ray
extern "C" s8 lbl_1_bss_6200;   // its init guard

extern "C" Player* fn_1_4ED10(void* mgr, s32 index);
extern "C" void fn_800A66FC(Mtx* m);
extern "C" void fn_1_59DE8(Player* player, Mtx* out);
extern "C" void fn_800A6E3C(Mtx* dst, const Mtx* src);
extern "C" void fn_800A7610(Mtx* m, const Vec3* axis, f32 angle);
extern "C" void fn_800A8D9C(const Mtx* m, const Vec3* in, Vec3* out, s32 count);
extern "C" u8 fn_1_13ED8(const Vec3* start, const Vec3* end, f32 radius, u32 mask, Vec3* hit);
extern "C" void fn_800A7B64(void* out, const Vec3* eye, const Vec3* target, const Vec3* up);

extern "C" void fn_1_1D5B8(OrbitCam* self, void* out) {
    PlayerState* state;
    Player* player;
    Player* p = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (!p || !(p->flags & 4)) {
        return;
    }
    player = p;
    state = player->state;
    f32 seconds = 0.001f * (f32)lbl_1_bss_84C0->rec->delta;
    if (state->f34) {
        return;
    }

    Mtx m;
    fn_800A66FC(&m);
    fn_1_59DE8(player, &m);
    if (!self->hasMtx) {
        self->hasMtx = 1;
        fn_800A6E3C(&self->mtx, &m);
    } else if (state->fB3) {
        fn_800A6E3C(&m, &self->mtx);
    }

    const Vec3& axis = zAxis();
    fn_800A7610(&m, &axis, 0.017453292f * (self->clockwise ? self->angle : -self->angle));
    self->angle += self->params->spin * seconds;
    if (self->angle > 360.0f) {
        self->angle -= 360.0f;
    }

    Vec3 eye = self->params->eye;
    Vec3 target = self->params->target;
    fn_800A8D9C(&m, &target, &target, 1);
    if (!lbl_1_bss_6200) {
        lbl_1_bss_6200 = 1;
        lbl_1_bss_61FC = 2.0f;
    }
    fn_800A8D9C(&m, &eye, &eye, 1);

    // The references keep retail's stack copies.
    Vec3 upStorage;
    Vec3& up = upStorage;
    const Vec3& u = m.getUp();
    up.set(u.x, u.y, u.z);
    Vec3 start = up;
    Vec3 end = up;
    start *= lbl_1_bss_61FC;
    end *= -1.0f * lbl_1_bss_61FC;
    start += eye;
    end += eye;
    Vec3 hit;
    if (fn_1_13ED8(&start, &end, self->params->radius, 0x3FFFFE, &hit)) {
        Vec3 pushStorage;
        Vec3& push = pushStorage;
        push = up;
        push *= self->params->pushOut;
        hit += push;
        Vec3 diffStorage;
        Vec3& diff = diffStorage;
        diff = hit;
        diff -= end;
        if (length(diff) > lbl_1_bss_61FC) {
            eye = hit;
        }
    }
    Vec3 viewUp;
    const Vec3& v = m.getUp();
    viewUp.set(v.x, v.y, v.z);
    fn_800A7B64(out, &eye, &target, &viewUp);
}
