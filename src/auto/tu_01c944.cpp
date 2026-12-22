// REL unit .text 0x1C944..0x1CD8C: rail camera. fn_1_1C944 binds the path
// object of the loaded level, fn_1_1CA0C picks the first path point within
// range of the player, fn_1_1CBF4 tells whether the player is still in range.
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
struct Level {
    u8 pad0[4];
    void* scene;  // 0x04
};

struct Node {
    u8 pad0[8];
    void* child;  // 0x08
};

extern "C" Level* lbl_1_bss_2C318;
extern "C" void* lbl_1_bss_4A23C;
extern "C" void* lbl_1_bss_4929C;
extern "C" void* fn_1_196CF0(void* scene, void* type, s32 index);
extern "C" u8 fn_8005A5AC(void* object, void* type);

extern "C" void fn_1_1C944(RailCam* self) {
    void* scene = lbl_1_bss_2C318->scene;
    Node* node = 0;
    if (scene) {
        void* found = fn_1_196CF0(scene, lbl_1_bss_4A23C, 0);
        if (!(found && fn_8005A5AC(found, lbl_1_bss_4A23C))) {
            found = 0;
        }
        node = (Node*)found;
    }
    if (node) {
        void* child = node->child;
        if (!(child && fn_8005A5AC(child, lbl_1_bss_4929C))) {
            child = 0;
        }
        self->path = (Path*)child;
    }
}

extern "C" u8 fn_1_1CA0C(RailCam* self) {
    if (!self->path) {
        return 0;
    }
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (!player || !(player->flags & 4)) {
        return 0;
    }
    Mtx m;
    fn_800A66FC(&m);
    fn_1_59DE8(player, &m);
    Vec3 pos = m.pos;
    s32 found = -1;
    for (s32 i = 0; i < self->path->list->count; i++) {
        f32 dist = length(pos - self->path->list->points[i]);
        if (dist < self->params->radius && dist < 9999.0f) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        self->point = found;
        return 1;
    }
    return 0;
}

extern "C" u8 fn_1_1CBF4(RailCam* self) {
    if (!self->path) {
        return 0;
    }
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (!player || !(player->flags & 4)) {
        return 0;
    }
    Mtx m;
    fn_800A66FC(&m);
    fn_1_59DE8(player, &m);
    Vec3 pos = m.pos;
    return length(pos - self->path->list->points[self->point]) < self->params->radius;
}
