// ig unit .text 0x800F8FB4-0x800F9738: builds a 4x4 orientation matrix from an up axis and a view
// direction (rows: right, up, forward, then 0 0 0 1).
#include "fake_tgmath.h"

typedef signed long s32;

struct V3_800f8fb4 {
    float x, y, z;
};

extern "C" {
void fn_800AD72C(V3_800f8fb4* out, const V3_800f8fb4* a, const V3_800f8fb4* b);
extern const float lbl_801E79F0;  // 0.0f
extern const float lbl_801E7A08;  // 1.0f
extern const double lbl_801E7A10; // parallel-axis threshold
}

static inline float dot(const V3_800f8fb4& a, const V3_800f8fb4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline void normalize(V3_800f8fb4& v) {
    float scale = lbl_801E7A08 / sqrtf(dot(v, v));
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}

/* Retail clears the sign bit in memory; done on the whole word here so it does
 * not depend on the byte order. */
static inline float absf(float value) {
    union {
        float f;
        unsigned int u;
    } v;
    v.f = value;
    v.u &= 0x7FFFFFFF;
    return v.f;
}

static inline int parallel(const V3_800f8fb4& a, const V3_800f8fb4& b) {
    return absf(absf(dot(a, b)) - lbl_801E7A08) < lbl_801E7A10;
}

extern "C" void fn_800F8FB4(float* out, const V3_800f8fb4* upIn, const V3_800f8fb4* dirIn) {
    V3_800f8fb4 right;
    V3_800f8fb4 forward;
    V3_800f8fb4 up;
    up.x = upIn->x;
    up.y = upIn->y;
    up.z = upIn->z;
    normalize(up);
    V3_800f8fb4 dir;
    dir.x = dirIn->x;
    dir.y = dirIn->y;
    dir.z = dirIn->z;
    normalize(dir);
    if (parallel(up, dir)) {
        right.x = lbl_801E7A08;
        right.y = lbl_801E79F0;
        right.z = lbl_801E79F0;
        if (parallel(up, right)) {
            forward.x = lbl_801E79F0;
            forward.y = lbl_801E79F0;
            forward.z = lbl_801E7A08;
            fn_800AD72C(&right, &up, &forward);
            normalize(right);
            fn_800AD72C(&forward, &right, &up);
            normalize(forward);
        } else {
            fn_800AD72C(&forward, &right, &up);
            normalize(forward);
            fn_800AD72C(&right, &up, &forward);
            normalize(right);
        }
    } else {
        fn_800AD72C(&right, &up, &dir);
        normalize(right);
        // Retail crosses with the unnormalised input up here.
        fn_800AD72C(&forward, &right, upIn);
        normalize(forward);
    }
    out[0] = right.x;
    out[1] = right.y;
    out[2] = right.z;
    out[3] = lbl_801E79F0;
    out[4] = up.x;
    out[5] = up.y;
    out[6] = up.z;
    out[7] = lbl_801E79F0;
    out[8] = forward.x;
    out[9] = forward.y;
    out[10] = forward.z;
    out[11] = lbl_801E79F0;
    out[14] = lbl_801E79F0;
    out[13] = lbl_801E79F0;
    out[12] = lbl_801E79F0;
    out[15] = lbl_801E7A08;
}
