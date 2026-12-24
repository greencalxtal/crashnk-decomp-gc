// main_rel unit .text 0x2F22B4-0x2F2748
// 3x4 rotation matrix to quaternion (w at q[0], xyz at q[4..6]) and the
// unit's static constructor (identity quaternion).

typedef float f32;
typedef signed int s32;

extern "C" {
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern float __float_nan;
extern f32 lbl_1_bss_68C60[];  // {epsilon, max, min}; 0x10
extern f32 lbl_1_bss_68C70[];  // quaternion, 0x20
double cos(double x);
double sin(double x);
void fn_1_2F265C(void);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_2F265C;
#pragma force_active off

static inline int classify(f32 x) {
    switch (*(s32*)&x & 0x7f800000) {
    case 0x7f800000:
        return (*(s32*)&x & 0x007fffff) ? 1 : 2;
    case 0:
        return (*(s32*)&x & 0x007fffff) ? 5 : 3;
    }
    return 4;
}

static inline f32 sqrtMsl(f32 x) {
    if (x > 0.0f) {
        double g = __frsqrte((double)x);
        g = 0.5 * g * (3.0 - x * (g * g));
        g = 0.5 * g * (3.0 - x * (g * g));
        g = 0.5 * g * (3.0 - x * (g * g));
        return (f32)(x * g);
    } else if (x < 0.0) {
        return __float_nan;
    } else if (classify(x) == 1) {
        return __float_nan;
    }
    return x;
}

extern "C" void fn_1_2F22B4(f32* out, const f32* m) {
    f32 trace = m[10] + (m[0] + m[5]);
    if (trace < 0.0f) {
        static const s32 next[3] = {1, 2, 0};
        f32 q[3];
        s32 i, j, k;
        f32 s, inv;
        i = 0;
        if (m[5] > m[0]) {
            i = 1;
        }
        if (m[10] > m[i * 5]) {
            i = 2;
        }
        j = next[i];
        k = next[j];
        s = sqrtMsl(1.0f + (m[i * 5] - (m[j * 5] + m[k * 5])));
        inv = 0.5f / s;
        q[i] = 0.5f * s;
        q[j] = inv * (m[i * 4 + j] + m[j * 4 + i]);
        q[k] = inv * (m[i * 4 + k] + m[k * 4 + i]);
        out[0] = inv * (m[j * 4 + k] - m[k * 4 + j]);
        out[4] = q[0];
        out[5] = q[1];
        out[6] = q[2];
    } else {
        f32 s = sqrtMsl(1.0f + trace);
        f32 inv = 0.5f / s;
        out[0] = 0.5f * s;
        out[4] = inv * (m[6] - m[9]);
        out[5] = inv * (m[8] - m[2]);
        out[6] = inv * (m[1] - m[4]);
    }
}

extern "C" void fn_1_2F265C(void) {
    f32* quat;
    f32* v;
    f32 half;
    lbl_1_bss_68C60[0] = *(f32*)__float_epsilon;
    lbl_1_bss_68C60[1] = *(f32*)__float_max;
    lbl_1_bss_68C60[2] = *(f32*)__float_min;
    quat = lbl_1_bss_68C70;
    // axis (0, 1, 0), angle 0
    quat[0] = (f32)cos(0.0);
    v = quat + 4;
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 0.0f;
    // retail stores the never-written f31 here (padding word); 0 keeps it defined
    v[3] = 0.0f;
    half = (f32)sin(0.0);
    v[0] *= half;
    v[1] *= half;
    v[2] *= half;
}
