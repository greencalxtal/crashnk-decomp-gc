// REL unit .text 0x1E14C..0x1E580: update of the side camera. It looks at the
// player from the parameter offsets, mirrored in x unless keepSide is set; when
// the line from below the player to the eye hits the world, the eye moves to the
// hit point pushed out along the up axis.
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
};

struct SideCam {
    void* pool;      // 0x00
    void* vtbl;      // 0x04
    s32 player;      // 0x08
    Params* params;  // 0x0C
    u8 keepSide;     // 0x10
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

extern "C" void* lbl_1_bss_12C5C;
extern "C" f32 lbl_1_bss_6594;  // function-local static: half length of the ray
extern "C" s8 lbl_1_bss_6598;   // its init guard

extern "C" Player* fn_1_4ED10(void* mgr, s32 index);
extern "C" void fn_800A66FC(Mtx* m);
extern "C" void fn_1_59DE8(Player* player, Mtx* out);
extern "C" void fn_800A8D9C(const Mtx* m, const Vec3* in, Vec3* out, s32 count);
extern "C" u8 fn_1_13ED8(const Vec3* start, const Vec3* end, f32 radius, u32 mask, Vec3* hit);
extern "C" void fn_800A7B64(void* out, const Vec3* eye, const Vec3* target, const Vec3* up);

extern "C" void fn_1_1E14C(SideCam* self, void* out) {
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

    Vec3 eye = self->params->eye;
    Vec3 target = self->params->target;
    if (!self->keepSide) {
        eye.x *= -1.0f;
        target.x *= -1.0f;
    }
    fn_800A8D9C(&m, &target, &target, 1);
    if (!lbl_1_bss_6598) {
        lbl_1_bss_6598 = 1;
        lbl_1_bss_6594 = 2.0f;
    }
    fn_800A8D9C(&m, &eye, &eye, 1);

    Vec3 up = m.up;
    Vec3 start = up;
    Vec3 end = up;
    start *= lbl_1_bss_6594;
    end *= -1.0f * lbl_1_bss_6594;
    start += eye;
    end += eye;
    Vec3 hit;
    if (fn_1_13ED8(&start, &end, self->params->radius, 0x3FFFFE, &hit)) {
        Vec3 push = up;
        push *= self->params->pushOut;
        hit += push;
        Vec3 diff = hit;
        diff -= end;
        if (length(diff) > lbl_1_bss_6594) {
            eye = hit;
        }
    }
    Vec3 viewUp = m.up;
    fn_800A7B64(out, &eye, &target, &viewUp);
}
