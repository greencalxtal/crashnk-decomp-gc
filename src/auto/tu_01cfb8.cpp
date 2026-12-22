// REL unit .text 0x1CFB8..0x1D350: update of the object-attached camera. The
// first frame looks down from far below the world; afterwards the camera sits
// on the target's matrix, unless the target moved faster than the limit since
// the last frame (a cut), in which case the view is left alone.
// Names are local placeholders: only offsets and call targets are verified.

#include "fake_tgmath.h"

#pragma pool_data off

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    // Going through double reproduces retail's frsp of each copied component.
    void set(double ax, double ay, double az) { x = ax; y = ay; z = az; }
    Vec3& operator+=(const Vec3& o) {
        x = (f32)(double)x + (f32)(double)o.x;
        y = (f32)(double)y + (f32)(double)o.y;
        z = (f32)(double)z + (f32)(double)o.z;
        return *this;
    }
    Vec3& operator-=(const Vec3& o) {
        x = (f32)(double)x - (f32)(double)o.x;
        y = (f32)(double)y - (f32)(double)o.y;
        z = (f32)(double)z - (f32)(double)o.z;
        return *this;
    }
};

static inline f32 length(const Vec3& v) {
    f32 xx = v.x * v.x;
    f32 yy = v.y * v.y;
    f32 zz = v.z * v.z;
    f32 sum = xx + yy;
    sum = zz + sum;
    return sqrtf(sum);
}

struct Mtx {
    Vec4 right;    // 0x00
    Vec4 forward;  // 0x10
    Vec4 up;       // 0x20
    Vec4 pos;      // 0x30
    Vec3 getPos() const { Vec3 r(*(const Vec3*)&pos); return r; }
};

static inline Vec4 copyRow(const Vec4& row) {
    return row;
}

static inline void copyXyz(Vec3& out, const Vec4& row) {
    // One row copy per component: retail keeps these as dead stores.
    out.x = copyRow(row).x;
    out.y = copyRow(row).y;
    out.z = copyRow(row).z;
}

struct Params {
    void* pool;     // 0x00
    void* vtbl;     // 0x04
    f32 maxSpeed;  // 0x08
};

struct Camera {
    void* pool;      // 0x00
    void* vtbl;      // 0x04
    s32 player;      // 0x08
    Params* params;  // 0x0C
    void* target;    // 0x10
    u8 first;        // 0x14
    u8 pad15[3];
    Vec3 lastPos;  // 0x18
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
extern "C" void fn_800A66FC(Mtx* m);
extern "C" void fn_1_203D8(void* target, Mtx* out);
extern "C" void fn_800A7B64(void* out, const Vec3& eye, const Vec3& target, const Vec3& up);

extern "C" void fn_1_1CFB8(Camera* self, void* out) {
    if (self->first) {
        self->first = 0;
        fn_800A7B64(out, Vec3(0.0f, 0.0f, -1000.0f), Vec3(0.0f, 0.0f, -1001.0f),
                    Vec3(0.0f, 1.0f, 0.0f));
        self->lastPos.set(0.0f, 0.0f, -1000.0f);
    } else if (self->target) {
        Mtx m;
        fn_800A66FC(&m);
        fn_1_203D8(self->target, &m);
        Vec3 pos;
        const Vec3& p = m.getPos();
        pos.set(p.x, p.y, p.z);
        Vec3 movedStorage;
        Vec3& moved = movedStorage;
        moved = pos;
        moved -= self->lastPos;
        self->lastPos = pos;
        f32 seconds = 0.001f * (f32)lbl_1_bss_84C0->rec->delta;
        if (!(length(moved) / seconds > self->params->maxSpeed)) {
            Vec3 eye;
            copyXyz(eye, m.pos);
            Vec3 target;
            copyXyz(target, m.forward);
            target += eye;
            Vec3 up;
            copyXyz(up, m.up);
            fn_800A7B64(out, eye, target, up);
        }
    }
}
