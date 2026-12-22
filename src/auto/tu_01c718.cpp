// REL unit .text 0x1C718..0x1C8E8: update of the rail camera. It looks from
// the current path point at the player; the aim point is raised in proportion
// to the distance between them.
// Names are local placeholders: only offsets and call targets are verified.

#include "fake_tgmath.h"

// Retail distance sums are not fused.
#pragma fp_contract off

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
};

static inline Vec3 operator-(const Vec3& a, const Vec3& b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline f32 length(const Vec3& v) {
    return sqrtf(v.z * v.z + (v.x * v.x + v.y * v.y));
}

struct Mtx {
    f32 m[12];
    Vec3 pos;  // 0x30
    f32 w;     // 0x3C
};

struct PointList {
    u8 pad0[8];
    s32 count;  // 0x08
    u8 pad0C[4];
    Vec3* points;  // 0x10
};

struct Path {
    u8 pad0[0x1C];
    PointList* list;  // 0x1C
};

struct Params {
    u8 pad0[8];
    f32 radius;  // 0x08
    f32 height;  // 0x0C
};

struct RailCam {
    void* pool;      // 0x00
    void* vtbl;      // 0x04
    s32 player;      // 0x08
    Params* params;  // 0x0C
    Path* path;      // 0x10
    s32 point;       // 0x14
};

struct Player {
    u8 pad0[0x10];
    u32 flags;  // 0x10
};

extern "C" void* lbl_1_bss_12C5C;
extern "C" Player* fn_1_4ED10(void* mgr, s32 index);
extern "C" void fn_800A66FC(Mtx* m);
extern "C" void fn_1_59DE8(Player* player, Mtx* out);
extern "C" void fn_800A7B64(void* out, const Vec3* eye, const Vec3* target, const Vec3* up);

extern "C" void fn_1_1C718(RailCam* self, void* out) {
    if (self->path) {
        Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
        if (player && (player->flags & 4)) {
            Mtx m;
            fn_800A66FC(&m);
            fn_1_59DE8(player, &m);
            Vec3 up(0.0f, 0.0f, 1.0f);
            Vec3 pos = m.pos;
            Vec3 eye = self->path->list->points[self->point];
            f32 dist = length(pos - eye);
            pos.z += self->params->height * dist;
            fn_800A7B64(out, &eye, &pos, &up);
        }
    }
}
