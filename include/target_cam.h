// Shared by auto/tu_01f0f4.cpp and auto/tu_01f9e4.cpp: the camera that watches
// the player from behind another kart. Names are local placeholders: only
// offsets and call targets are verified.

#ifndef TARGET_CAM_H
#define TARGET_CAM_H

#include "fake_tgmath.h"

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
    Vec3 getPos() const { Vec3 r(pos); return r; }
};

struct PlayerState {
    u8 pad0[0x30];
    u8 f30;  // 0x30
    u8 pad31[3];
    u8 f34;  // 0x34
    u8 pad35[0x66];
    u8 f9B;  // 0x9B
};

struct Player {
    u8 pad0[8];
    PlayerState* state;  // 0x08
    u8 pad0C[4];
    u32 flags;  // 0x10
};

struct Params {
    void* pool;     // 0x00
    void* vtbl;     // 0x04
    Vec3 eye;       // 0x08
    Vec3 target;    // 0x14
    f32 radius;     // 0x20
    f32 pushOut;    // 0x24
    f32 follow;     // 0x28
    f32 minDist;    // 0x2C
    f32 maxDist;    // 0x30
    f32 raise;      // 0x34
};

struct TargetCam {
    void* pool;      // 0x00
    void* vtbl;      // 0x04
    s32 player;      // 0x08
    Params* params;  // 0x0C
    u8 snap;         // 0x10, skip the smoothing on the next update
    u8 pad11[3];
    Player* target;  // 0x14
    Vec3 eyePos;     // 0x18
    Vec3 lookAt;     // 0x24
};

struct ListNode {
    ListNode* next;  // 0x00
    u8 pad4[4];
    Player* player;  // 0x08
};

struct ListIt {
    ListNode* node;
    ListIt() : node(0) {}
    bool operator!=(ListIt o) const { return node != o.node; }
    void next() { node = node->next; }
};

extern "C" void* lbl_1_bss_12C5C;
extern "C" u32 lbl_1_bss_14254;  // list of players

extern "C" ListIt fn_1_E340(u32 list);    // begin
extern "C" ListIt fn_1_1F9D8(u32 list);   // end
extern "C" Player* fn_1_4ED10(void* mgr, s32 index);
extern "C" void fn_800A66FC(Mtx* m);
extern "C" void fn_1_59DE8(Player* player, Mtx* out);

// Forgets the target if it left the player list.
static inline bool targetListed(TargetCam* self) {
    u32 list = lbl_1_bss_14254;
    ListIt it;
    it = fn_1_E340(list);
    while (it != fn_1_1F9D8(list)) {
        if (it.node->player == self->target) {
            return true;
        }
        it.next();
    }
    self->target = 0;
    return false;
}

#endif
