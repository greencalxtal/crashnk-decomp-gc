// main_rel unit .text 0x290B40-0x2919C0 (Havok motion block: the body
// update, the snapshot/integrate helpers and the rotation/inertia setters).
//
// Equivalent, not matching: the retail functions keep the same operations in
// a different order of fused multiply-adds and register allocation.
//
// Uninitialised reads in retail (stack words or caller-set f0/f30/f31) are
// taken as 0.0f, the project convention (rel_292208.cpp, rel_292918.cpp).
// Stack words that are only copied through (matrix column 3) are zeroed here.

#include "fake_tgmath.h"

typedef float Mtx34[3][4];
typedef float Mtx43[4][3];
typedef float f32;

// Body layout from the retail disassembly; offsets in the comments.
struct Hk787Motion {
    void* vt;                       // 0x000
    unsigned char pad04[0x14];
    unsigned char flags18;          // 0x018, bit 0x80 set / 0x40 cleared by fn_1_290C98
    unsigned char pad19[0x17];
    float pos[4];                   // 0x030 (pos[3] only copied through)
    float quat[4];                  // 0x040
    float r50[4];                   // 0x050 (r50[3] is the w lane)
    float vel[4];                   // 0x060
    float ang[4];                   // 0x070
    float v80[3];                   // 0x080
    unsigned char pad8c[0x04];
    float v90[4];                   // 0x090
    unsigned char pada0[0x04];
    float invDt;                    // 0x0A4 (1 / dt)
    unsigned char padA8[0x08];
    float prev[3][4];               // 0x0B0
    float rot[4][3];                // 0x0E0
    unsigned char pad110[0x10];
    float out[3][4];                // 0x120
    float s150[5];                  // 0x150 (snapshot, s150[4] = quat[0])
    unsigned char pad164[0x0C];
    float s170[4];                  // 0x170 (snapshot of r50)
    unsigned char pad180[0x30];
    float dt;                       // 0x1B0
    unsigned char pad1B4[0x0C];
    float cur[3][4];                // 0x1C0
    float vel34[3][4];              // 0x1F0
    unsigned char pad220[0x68];
    int cap288;                     // 0x288
    int count;                      // 0x28C
    void** items;                   // 0x290
    int counter;                    // 0x294
    unsigned char pad298[0x08];
    float acc[4];                   // 0x2A0 (acc[3] is read by fn_1_2913B0 only)
};

extern "C" {
void fn_1_2396A0(void* dst, const void* src, int n);
void fn_1_2F10CC(Mtx34 m);
void fn_1_2F10FC(Mtx34 m, const float* v);
void fn_1_2F1188(Mtx34 m);
void fn_1_2F1488(Mtx34 dst, const Mtx34 a, const Mtx34 b);
void fn_1_2F1AE4(Mtx34 d, const Mtx43 a, const Mtx34 b);
void fn_1_2F2114(void* rot, void* quat);
void fn_1_17D24(float* q, float* v);
void fn_1_17E3C(float* out, float* rot, float* v);
void fn_1_5B004(void* a, void* b);
void fn_1_290890(void* self);
void fn_1_293394(void* self);
extern const float lbl_1_rodata_1B060;  // 0.0f
extern const float lbl_1_rodata_1B070;  // 1.0f
extern const float lbl_1_rodata_1B078;  // scale used by fn_1_291764
extern f32 __float_nan;
}

// Per-item scale field (+0x134) of the objects in the body's item list.
static inline float& ItemF134(void* item) {
    return *(float*)((char*)item + 0x134);
}

// Square root as the retail Newton path: positives go through sqrtf, negatives
// give NaN, zero and NaN pass through.
static float RetailSqrt(float x) {
    if (x > 0.0f) return sqrtf(x);
    if (x < 0.0f) return __float_nan;
    return x;
}

extern "C" void fn_1_290B40(Mtx34 out, Hk787Motion* self, const float* target) {
    float d[3];
    d[0] = target[0] - self->pos[0];
    d[1] = target[1] - self->pos[1];
    d[2] = target[2] - self->pos[2];

    Mtx34 skew;
    fn_1_2F10FC(skew, d);
    Mtx34 s = {};
    fn_1_2F10CC(s);
    s[0][0] = self->invDt;
    s[1][1] = self->invDt;
    s[2][2] = self->invDt;
    Mtx34 t1, t2;
    fn_1_2F1488(t1, skew, self->out);
    fn_1_2F1488(t2, t1, skew);
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            s[r][c] = s[r][c] - t2[r][c];
        }
    }
    fn_1_2396A0(out, s, 0x30);
}

extern "C" void fn_1_290C98(Hk787Motion* self, float dt) {
    const float zero = lbl_1_rodata_1B060;
    if (zero == self->dt) {
        return;
    }
    float ratio = dt / self->dt;
    self->dt = dt;
    self->invDt = lbl_1_rodata_1B070 / self->dt;

    if (zero == dt) {
        self->invDt = zero;
        self->flags18 = (unsigned char)((self->flags18 | 0x80) & ~0x40);
        fn_1_2F10CC(self->prev);
        int n = self->count;
        for (int i = 0; i < n; i++) {
            ItemF134(self->items[i]) = zero;
        }
        return;
    }

    int n = self->count;
    for (int i = 0; i < n; i++) {
        ItemF134(self->items[i]) = ItemF134(self->items[i]) * ratio;
    }

    Mtx34 tmp = {};
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            tmp[r][c] = self->vel34[r][c] * dt;
        }
    }
    fn_1_2396A0(self->cur, tmp, 0x30);

    float tr = self->cur[0][0] + self->cur[1][1];
    tr = self->cur[2][2] + tr;
    if (zero == tr) {
        return;
    }
    fn_1_2396A0(self->prev, self->cur, 0x30);
    fn_1_2F1188(self->prev);
}

extern "C" void fn_1_2910CC(Hk787Motion* self, const float* a, const float* b) {
    for (int i = 0; i < 4; i++) {
        self->pos[i] = a[i];
    }
    self->quat[0] = b[0];
    for (int i = 0; i < 4; i++) {
        self->r50[i] = b[4 + i];
    }
    for (int i = 0; i < 4; i++) {
        self->s150[i] = self->pos[i];
    }
    self->s150[4] = self->quat[0];
    for (int i = 0; i < 4; i++) {
        self->s170[i] = self->r50[i];
    }
    fn_1_290890(self);
}

extern "C" void fn_1_2912EC(float* rot, float* p, const float* a) {
    float d[4];
    d[0] = p[0] - a[0];
    d[1] = p[1] - a[1];
    d[2] = p[2] - a[2];
    d[3] = 0.0f;  // retail stores the unset f5 as the fourth lane
    float v[3];
    fn_1_17E3C(v, rot, d);
    p[0] = p[0] + (v[0] - d[0]);
    p[1] = p[1] + (v[1] - d[1]);
    p[2] = p[2] + (v[2] - d[2]);
}

extern "C" void fn_1_29117C(Hk787Motion* self, const float* a, const float* b) {
    float tmp[4];
    tmp[0] = a[0] + self->acc[0];
    tmp[1] = a[1] + self->acc[1];
    tmp[2] = a[2] + self->acc[2];
    tmp[3] = 0.0f;  // retail: uninitialised stack word, only copied through
    fn_1_2912EC((float*)b, tmp, a);

    for (int i = 0; i < 4; i++) {
        self->pos[i] = tmp[i];
    }
    for (int i = 0; i < 4; i++) {
        self->s150[i] = self->pos[i];
    }
    for (int i = 0; i < 3; i++) {
        self->rot[3][i] = self->pos[i];
    }
    fn_1_290890(self);
    fn_1_293394(self);

    self->quat[0] = b[0];
    for (int i = 0; i < 4; i++) {
        self->r50[i] = b[4 + i];
    }
    fn_1_2F2114(self->rot, self->quat);
    self->s150[4] = self->quat[0];
    for (int i = 0; i < 4; i++) {
        self->s170[i] = self->r50[i];
    }
    fn_1_290890(self);
    fn_1_293394(self);
    fn_1_290890(self);
    fn_1_293394(self);
}

extern "C" void fn_1_2913B0(Hk787Motion* self, float* outA, float* outB) {
    float v[4];
    for (int i = 0; i < 4; i++) {
        v[i] = self->acc[i];
    }
    fn_1_17D24(self->quat, v);

    outA[0] = self->pos[0] - v[0];
    outA[1] = self->pos[1] - v[1];
    outA[2] = self->pos[2] - v[2];
    outA[3] = 0.0f;  // retail reads the caller's f31 here; 0.0f by convention

    outB[0] = self->quat[0];
    for (int i = 0; i < 4; i++) {
        outB[4 + i] = self->r50[i];
    }
}

extern "C" void fn_1_291498(Hk787Motion* self, float* out) {
    out[0] = self->pos[0];
    out[1] = self->pos[1];
    out[2] = self->pos[2];
    out[3] = self->r50[0];
    out[4] = self->r50[1];
    out[5] = self->r50[2];
    out[6] = self->quat[0];
    out[7] = self->dt * self->vel[0];
    out[8] = self->dt * self->vel[1];
    out[9] = self->dt * self->vel[2];
    out[10] = self->ang[0];
    out[11] = self->ang[1];
    out[12] = self->ang[2];
}

// Inverse of fn_1_291498: takes the 13-float state and sets the body from it.
extern "C" void fn_1_29153C(Hk787Motion* self, const float* in) {
    const float w = 0.0f;  // retail stores the caller's f0 as the w lanes
    const float zero = lbl_1_rodata_1B060;

    self->pos[0] = in[0];
    self->pos[1] = in[1];
    self->pos[2] = in[2];
    self->r50[0] = in[3];
    self->r50[1] = in[4];
    self->r50[2] = in[5];
    self->r50[3] = w;
    self->quat[0] = in[6];

    float s = self->r50[0] * self->r50[0] + self->r50[1] * self->r50[1];
    s = self->r50[2] * self->r50[2] + s;
    float len2 = self->quat[0] * self->quat[0] + s;
    float len = RetailSqrt(len2);

    self->quat[0] = self->quat[0] / len;
    float inv = lbl_1_rodata_1B070 / len;
    self->r50[0] = self->r50[0] * inv;
    self->r50[1] = self->r50[1] * inv;
    self->r50[2] = self->r50[2] * inv;

    self->vel[0] = self->invDt * in[7];
    self->vel[1] = self->invDt * in[8];
    self->vel[2] = self->invDt * in[9];
    self->vel[3] = w;
    self->ang[0] = in[10];
    self->ang[1] = in[11];
    self->ang[2] = in[12];
    self->ang[3] = w;

    fn_1_290890(self);
    self->v80[0] = zero;
    self->v80[1] = zero;
    self->v80[2] = zero;
    self->v90[0] = zero;
    self->v90[1] = zero;
    self->v90[2] = zero;
    self->v90[3] = zero;
}

extern "C" void fn_1_291764(Hk787Motion* self, float* out) {
    // Rotation block: scalar at +0, vector at +0x10 (fn_1_5B004 in/out).
    float a[8] = {};
    a[0] = lbl_1_rodata_1B060;
    a[4] = self->ang[0];
    a[5] = self->ang[1];
    a[6] = self->ang[2];
    a[7] = self->ang[3];
    fn_1_5B004(a, self->quat);

    const float K = lbl_1_rodata_1B078;
    out[0] = self->vel[0];
    out[1] = self->vel[1];
    out[2] = self->vel[2];
    out[3] = K * a[4];
    out[4] = K * a[5];
    out[5] = K * a[6];
    out[6] = K * a[0];
    out[7] = self->v80[0];
    out[8] = self->v80[1];
    out[9] = self->v80[2];

    // out[10..12] = R^T * v90, R = self->out (3x4, 3x3 part used).
    const float v90 = self->v90[0];
    const float v94 = self->v90[1];
    const float v98 = self->v90[2];
    out[10] = self->out[2][0] * v98 + (self->out[0][0] * v90 + self->out[1][0] * v94);
    out[11] = self->out[2][1] * v98 + (self->out[0][1] * v90 + self->out[1][1] * v94);
    out[12] = self->out[2][2] * v98 + (self->out[0][2] * v90 + self->out[1][2] * v94);
}

extern "C" void fn_1_2918AC(Hk787Motion* self, const float* in) {
    self->v80[0] = in[7];
    self->v80[1] = in[8];
    self->v80[2] = in[9];

    Mtx34 d;
    fn_1_2F1AE4(d, self->rot, self->cur);
    Mtx34 t;
    fn_1_2396A0(t, d, 0x30);

    const float i10 = in[10];
    const float i11 = in[11];
    const float i12 = in[12];
    self->v90[0] = t[2][0] * i12 + (t[0][0] * i10 + t[1][0] * i11);
    self->v90[1] = t[2][1] * i12 + (t[0][1] * i10 + t[1][1] * i11);
    self->v90[2] = t[2][2] * i12 + (t[0][2] * i10 + t[1][2] * i11);
    self->v90[3] = 0.0f;  // retail stores the caller's f30 here
}
