// REL unit .text 0x18F78..0x19370 (Camera): smoothed track normal.
//
// fn_1_18F78 averages the last N ground normals from a ring buffer, blends the
// z component and returns the vector with its length; short vectors fall back
// to the last good one. Names are local placeholders: only offsets, constants
// and call targets are from retail.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;

    // Access through a cast keeps the temporaries in memory, as retail does.
    f32& operator[](int i) { return ((f32*)this)[i]; }
    const f32& operator[](int i) const { return ((const f32*)this)[i]; }

    Vec3() {}
    Vec3(f32 ax, f32 ay, f32 az) { (*this)[0] = ax; (*this)[1] = ay; (*this)[2] = az; }
    Vec3& operator=(const Vec3& o) {
        (*this)[0] = o[0];
        (*this)[1] = o[1];
        (*this)[2] = o[2];
        return *this;
    }
    Vec3& operator+=(const Vec3& o) {
        (*this)[0] += o[0];
        (*this)[1] += o[1];
        (*this)[2] += o[2];
        return *this;
    }
    Vec3& operator*=(f32 s) {
        (*this)[0] *= s;
        (*this)[1] *= s;
        (*this)[2] *= s;
        return *this;
    }
    f32 LengthSq() const {
        f32 xx = (*this)[0] * (*this)[0];
        f32 yy = (*this)[1] * (*this)[1];
        f32 zz = (*this)[2] * (*this)[2];
        return zz + (xx + yy);
    }
};

struct CameraConfig {
    u8 pad00[0x5F];
    u8 flattenZ;        // 0x5F
    u8 pad60[0xCC - 0x60];
    f32 fadeIn;         // 0xCC
    f32 fadeOut;        // 0xD0
    u8 padD4[0xDC - 0xD4];
    s32 sampleCount;    // 0xDC
};

struct Camera {
    u8 pad00[8];
    s32 player;         // 0x08
    CameraConfig* cfg;  // 0x0C
    u8 pad10[0x88 - 0x10];
    u8 holding;         // 0x88
    u8 pad89[0x9C - 0x89];
    f32 fadeA;          // 0x9C
    f32 fadeB;          // 0xA0
    u8 fading;          // 0xA4
    u8 padA5[3];
    Vec3 samples[10];   // 0xA8
    s32 sampleIndex;    // 0x120
    u8 samplesFull;     // 0x124
    u8 pad125[3];
    Vec3 last;          // 0x128
};

struct GroundInfo {
    u8 pad00[0x74];
    Vec3 normal;        // 0x74
};

struct KartState {
    u8 pad000[0x3E0];
    s32 state;          // 0x3E0
};

struct Kart {
    u8 pad00[4];
    KartState* state;   // 0x04
};

extern "C" {
extern void* lbl_1_bss_12C5C;
extern f32 lbl_1_bss_5584; // function-local static: minimum length
extern s8 lbl_1_bss_5588;  // its init guard

Kart* fn_1_4EDD8(void* list, s32 index);
void fn_1_1B8B8(Camera* self, const f32* from, const f32* to, u8 fading, f32* out,
                f32 a, f32 b, f32 fadeOut, f32 fadeIn);
}

// r6 and r7 are passed by the caller and never read.
extern "C" void fn_1_18F78(Camera* self, GroundInfo* ground, u8 hold, s32 unused6,
                           void* unused7, Vec3* out, f32* outLength) {
    out->x = ground->normal.x;
    out->y = ground->normal.y;
    out->z = ground->normal.z;
    self->samples[self->sampleIndex] = *out;
    self->sampleIndex++;
    if (self->sampleIndex >= self->cfg->sampleCount) {
        self->samplesFull = 1;
        self->sampleIndex = 0;
    }
    if (self->samplesFull) {
        Vec3 sum(0.0f, 0.0f, 0.0f);
        s32 count = self->cfg->sampleCount;
        for (s32 i = 0; i < count; i++) {
            sum += self->samples[i];
        }
        sum *= 1.0f / (f32)self->cfg->sampleCount;
        *out = sum;
    }

    f32 from = out->z;
    f32 to = out->z;
    if (self->cfg->flattenZ) {
        from = 0.0f;
    }
    fn_1_1B8B8(self, &from, &to, self->fading, &out->z, self->fadeA, self->fadeB,
               self->cfg->fadeOut, self->cfg->fadeIn);

    *outLength = sqrtf(out->LengthSq());
    if (!lbl_1_bss_5588) {
        lbl_1_bss_5588 = 1;
        lbl_1_bss_5584 = 0.5f;
    }
    if (*outLength <= lbl_1_bss_5584 || (hold && self->holding)) {
        *out = self->last;
        *outLength = sqrtf(out->LengthSq());
        if (hold) {
            self->holding = 1;
        }
    }
    if (!hold) {
        self->holding = 0;
    }

    if (fn_1_4EDD8(lbl_1_bss_12C5C, self->player)->state->state == 3) {
        out->x = -out->x;
        out->y = -out->y;
        out->z = -out->z;
        *outLength *= -1.0f;
    }
    self->last = *out;
}
