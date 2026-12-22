// REL unit .text 0x1DB30..0x1DF34: activation of a camera: refused while the
// player's side or front segment hits the world; unless only testing, pick the
// orbit direction at random and take the player's matrix.
// Names are local placeholders: only offsets and call targets are verified.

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

struct Rng {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual s32 next(s32 range);  // 0x14
};

struct Glob730 {
    u8 pad0[0x98];
    Rng rng;  // 0x98
};

extern "C" Glob730* lbl_1_bss_730;

struct Params {
    u8 pad0[0x20];
    f32 radius;  // 0x20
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

extern "C" void* lbl_1_bss_12C5C;

extern "C" Player* fn_1_4ED10(void* mgr, s32 index);
extern "C" void fn_800A66FC(Mtx* m);
extern "C" void fn_1_59DE8(Player* player, Mtx* out);
extern "C" void fn_800A6E3C(Mtx* dst, const Mtx* src);
extern "C" u8 fn_1_13ED8(const Vec3* start, const Vec3* end, f32 radius, u32 mask, Vec3* hit);

extern "C" s32 fn_1_1DB30(OrbitCam* self, u8 testOnly) {
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (!player || !(player->flags & 4)) {
        return 0;
    }

    Mtx m;
    fn_800A66FC(&m);
    fn_1_59DE8(player, &m);

    Vec3 rightEnd(0.0f, 0.0f, 0.0f);
    rightEnd += m.right;
    rightEnd += m.pos;
    Vec3 rightStart(0.0f, 0.0f, 0.0f);
    rightStart -= m.right;
    rightStart += m.pos;
    Vec3 frontEnd(0.0f, 0.0f, 0.0f);
    frontEnd += m.forward;
    frontEnd += m.pos;
    Vec3 frontStart(0.0f, 0.0f, 0.0f);
    frontStart -= m.forward;
    frontStart += m.pos;

    Vec3 hit(0.0f, 0.0f, 0.0f);
    u8 blocked = 0;
    if (fn_1_13ED8(&rightStart, &rightEnd, self->params->radius, 0x08000000, &hit) ||
        fn_1_13ED8(&frontStart, &frontEnd, self->params->radius, 0x08000000, &hit)) {
        blocked = 1;
    }
    if (blocked) {
        return 0;
    }

    if (!testOnly) {
        self->clockwise = lbl_1_bss_730->rng.next(2) > 0;
        fn_800A6E3C(&self->mtx, &m);
        self->hasMtx = 1;
    }
    return 1;
}
