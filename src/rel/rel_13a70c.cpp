// REL unit .text 0x13A70C..0x13AD88 (inside auto/tu_13a70c): oblique box
// builder, point-to-box distance and expanded slab containment.
//
// Box layout (char* self): axis k (unit edge vector) at +0x4 + 0xC*k, slab k
// (min, max) at +0x28 + 8*k. Axes are the normalized edges from origin a to
// b, c, d; the slab of axis k is [dot(axis, a), dot(axis, end_k)].
//
// EQUIVALENT, not matching (see the equivalents list in docs/).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

static float box_dot(const float* v, const float* p) {
    return v[0] * p[0] + v[1] * p[1] + v[2] * p[2];
}

// Builds the box from origin a and the three edge ends b, c, d.
extern "C" void fn_1_13A790(char* self, float* a, float* b, float* c, float* d) {
    float* o = (float*)self;
    float* ends[3] = {b, c, d};
    for (int k = 0; k < 3; k++) {
        float* axis = o + 1 + 3 * k;
        float* end = ends[k];
        axis[0] = end[0] - a[0];
        axis[1] = end[1] - a[1];
        axis[2] = end[2] - a[2];
        float len2 = axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2];
        float inv = 1.0f / sqrtf(len2);
        axis[0] *= inv;
        axis[1] *= inv;
        axis[2] *= inv;
        o[10 + 2 * k] = box_dot(axis, a);
        o[11 + 2 * k] = box_dot(axis, end);
    }
}

// Squared distance from p to the box (sum of squared slab excesses).
static float box_excess(const float* axis, const float* p, float lo, float hi) {
    float d = box_dot(axis, p);
    if (d < lo)
        return lo - d;
    if (d > hi)
        return d - hi;
    return 0.0f;
}

#pragma dont_inline on
extern "C" float fn_1_13AB68(char* self, float* p) {
    float* o = (float*)self;
    // retail spills each excess to a stack slot before squaring
    volatile float ex[3];
    ex[0] = box_excess(o + 1, p, o[10], o[11]);
    ex[1] = box_excess(o + 4, p, o[12], o[13]);
    ex[2] = box_excess(o + 7, p, o[14], o[15]);
    return ex[0] * ex[0] + ex[1] * ex[1] + ex[2] * ex[2];
}
#pragma dont_inline reset

extern "C" float fn_1_13A70C(char* self, float* p) {
    return sqrtf(fn_1_13AB68(self, p));
}

// Containment in the box with every slab widened by margin.
extern "C" int fn_1_13ACB4(char* self, float* p, float margin) {
    float* o = (float*)self;
    for (int k = 0; k < 3; k++) {
        float d = box_dot(o + 1 + 3 * k, p);
        if (d < o[10 + 2 * k] - margin || d > o[11 + 2 * k] + margin)
            return 0;
    }
    return 1;
}
