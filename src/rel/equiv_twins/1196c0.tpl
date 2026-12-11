//@ group: fn_1_1196C0
//@ reference: fn_1_1196C0
// 632 B, 3 copies. Lifetime tick + steering update. The life counter at +8 is
// decremented by dt and clamped at 0 (setting the active flag +0x10); while
// active, the target point (+0x14..+0x1C) is diffed against the position
// returned by the +4 callback table's slot +0x10, the distance is normalised
// (hardware rsqrt refined three times, then x*y) and compared with
// speed * scale * dt: within the step the target is handed to slot +0x0C and
// the flag cleared, otherwise the direction is scaled and the new position is
// passed to slot +0x0C. The +4 table entries are called with self as the first
// argument (a function-pointer table, not a C++ vtable), reproduced here.
#include "rel/twins.h"

struct Eq1196C0Self;

struct Eq1196C0Cb {
    void (*f0)();
    void (*f4)();
    void (*f8)();
    void (*setPos)(void* self, void* v);     // +0x0C
    void* (*getPos)(void* self);             // +0x10
};

struct Eq1196C0Self {
    u8 pad0[4];
    Eq1196C0Cb* cb;     // 0x04
    s32 f8;             // 0x08 life
    float fC;           // 0x0C speed
    u8 f10;             // 0x10 active
    u8 pad11[3];
    float f14;          // 0x14
    float f18;          // 0x18
    float f1C;          // 0x1C
    u8 pad20[4];
    u8 f24;             // 0x24 busy flag
};

struct Eq1196C0Vec {
    float x, y, z;
};

union Eq1196C0Conv {
    double d;
    u32 w[2];
};

union Eq1196C0Bits {
    float f;
    u32 u;
};

extern "C" {
extern double ${s1};    // 2^52 conversion constant
extern float ${s2};     // dt scale
extern float ${s3};     // distance epsilon
extern double ${s4};    // 0.5
extern double ${s5};    // 1.5
extern float ${s6};     // 1.0
}

extern "C" void ${name}(Eq1196C0Self* self, int dt) {
    if (self->f8 > 0) {
        self->f8 -= dt;
        if (self->f8 <= 0) {
            self->f10 = 1;
            self->f8 = 0;
        }
    }
    if (self->f10 != 0) {
        Eq1196C0Vec v;
        v.x = self->f14;
        v.y = self->f18;
        v.z = self->f1C;
        Eq1196C0Conv c;
        c.w[0] = 0x43300000;
        c.w[1] = (u32)dt ^ 0x80000000;
        float dtf = (float)(c.d - ${s1});
        float step = self->fC * (${s2} * dtf);
        Eq1196C0Vec* pos = (Eq1196C0Vec*)self->cb->getPos(self);
        v.x -= pos->x;
        v.y -= pos->y;
        v.z -= pos->z;
        float d2 = v.x * v.x + v.y * v.y + v.z * v.z;
        float d = d2;
        if (d2 > ${s3}) {
            double y = __frsqrte(d2);
            y = (${s4} * y) * (${s5} - d2 * y * y);
            y = (${s4} * y) * (${s5} - d2 * y * y);
            y = (${s4} * y) * (${s5} - d2 * y * y);
            d = (float)(d2 * y);
        }
        float inv = ${s6} / d;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
        if (d <= step) {
            self->f24 = 1;
            self->cb->setPos(self, &self->f14);
            self->f24 = 0;
            self->f10 = 0;
        } else {
            self->f24 = 1;
            v.x *= step;
            v.y *= step;
            v.z *= step;
            Eq1196C0Vec* p = (Eq1196C0Vec*)self->cb->getPos(self);
            v.x += p->x;
            v.y += p->y;
            v.z += p->z;
            self->cb->setPos(self, &v);
            self->f24 = 0;
        }
    }
}
