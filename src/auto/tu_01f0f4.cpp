// REL unit .text 0x1F0F4..0x1F9D8: update of the target camera. It looks at the
// player from behind the nearest other kart; fn_1_1F884 picks that kart and
// fn_1_1F92C checks that it is still in the player list.
// Names are local placeholders: only offsets and call targets are verified.

#include "target_cam.h"

#pragma pool_data off

struct TimeRec {
    u8 pad0[8];
    u32 delta;  // 0x08, milliseconds
};

struct TimeHolder {
    void* f0;
    TimeRec* rec;  // 0x04
};

// Function-local statics of fn_1_1F0F4 and their init guards.
struct Statics {
    u8 pad0[0x38C];
    f32 halfRay;      // 0x38C: half length of the collision ray
    s8 halfRayInit;   // 0x390
    u8 pad391[3];
    f32 rate;         // 0x394: smoothing rate per second
    s8 rateInit;      // 0x398
};

extern "C" TimeHolder* lbl_1_bss_84C0;
extern "C" Statics lbl_1_bss_6940;

extern "C" void fn_800A8D9C(const Mtx* m, const Vec3* in, Vec3* out, s32 count);
extern "C" u8 fn_1_13ED8(const Vec3* start, const Vec3* end, f32 radius, u32 mask, Vec3* hit);
extern "C" void fn_800A7B64(void* out, const Vec3* eye, const Vec3* target, const Vec3* up);
extern "C" Player* fn_1_1FC10(TargetCam* self, Player* player);
extern "C" bool fn_1_1F92C(TargetCam* self);

extern "C" void fn_1_1F0F4(TargetCam* self, void* out) {
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (!player || !(player->flags & 4)) {
        return;
    }
    if (!self->target || !fn_1_1F92C(self)) {
        return;
    }
    u8 snap = self->snap;
    self->snap = 0;

    Mtx own;
    fn_800A66FC(&own);
    fn_1_59DE8(player, &own);
    Mtx other;
    fn_800A66FC(&other);
    fn_1_59DE8(self->target, &other);

    Vec3 eye = self->params->eye;
    Vec3 lookAt = self->params->target;
    fn_800A8D9C(&own, &lookAt, &lookAt, 1);

    // eye.y is the distance behind the other kart, eye.z the height over it.
    Vec3 base = eye;
    base.y = 0.0f;
    base.x = 0.0f;
    fn_800A8D9C(&other, &base, &base, 1);
    Vec3 dir = base;
    dir -= lookAt;
    dir *= 1.0f / length(dir);
    dir *= eye.y;
    eye = base;
    eye += dir;

    if (!lbl_1_bss_6940.halfRayInit) {
        lbl_1_bss_6940.halfRayInit = 1;
        lbl_1_bss_6940.halfRay = 2.0f;
    }
    Vec3 up;
    const Vec3& u = other.getUp();
    up.set(u.x, u.y, u.z);
    Vec3 start = up;
    Vec3 end = up;
    start *= lbl_1_bss_6940.halfRay;
    end *= -1.0f * lbl_1_bss_6940.halfRay;
    start += eye;
    end += eye;
    Vec3 hit;
    if (fn_1_13ED8(&start, &end, self->params->radius, 0x3FFFFE, &hit)) {
        Vec3 push = up;
        push *= self->params->pushOut;
        hit += push;
        Vec3 diff = hit;
        diff -= end;
        if (length(diff) > lbl_1_bss_6940.halfRay) {
            eye = hit;
        }
    }

    Vec3 toEye = eye;
    toEye -= lookAt;
    f32 dist = length(toEye);
    lookAt.z += self->params->raise * dist;

    if (!snap) {
        f32 seconds = 0.001f * (f32)lbl_1_bss_84C0->rec->delta;
        if (!lbl_1_bss_6940.rateInit) {
            lbl_1_bss_6940.rateInit = 1;
            lbl_1_bss_6940.rate = 150.0f;
        }
        f32 step = self->params->follow * (seconds * lbl_1_bss_6940.rate);
        f32 t = step < 1.0f ? step : 1.0f;
        Vec3 move = lookAt;
        move -= self->lookAt;
        move *= t;
        lookAt = self->lookAt;
        lookAt += move;
    }
    self->eyePos = eye;
    self->lookAt = lookAt;

    Vec3 viewUp;
    const Vec3& v = own.getUp();
    viewUp.set(v.x, v.y, v.z);
    fn_800A7B64(out, &eye, &lookAt, &viewUp);
}

extern "C" bool fn_1_1F884(TargetCam* self, bool isCurrent) {
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (!player || !(player->flags & 4)) {
        return 0;
    }
    Player* other = fn_1_1FC10(self, player);
    if (other) {
        if (isCurrent) {
            self->snap = self->target != other;
        } else {
            self->snap = 1;
        }
        self->target = other;
    }
    return other != 0;
}

extern "C" bool fn_1_1F92C(TargetCam* self) {
    return targetListed(self);
}
