// main_rel unit .text 0x2F0134-0x2F044C: triangle circumcircle and the unit's
// static initialiser. The .bss/.rodata stay with the auto objects.
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern const float lbl_1_rodata_26700;   // 0.0f
extern const double lbl_1_rodata_26708;  // 0.5
extern const double lbl_1_rodata_26710;  // 3.0
extern const double lbl_1_rodata_26718;  // 0.0
extern const float lbl_1_rodata_26720;   // 1.0f
extern const float lbl_1_rodata_2672C;   // 0.5f
extern const float lbl_1_rodata_2674C;   // 0.0001f
extern float __float_nan[];
extern float __float_epsilon[];
extern float __float_max[];
extern float __float_min[];
struct Consts2F01 {
    float eps, max, min;
    char unk0C[0x2C];
    s32 init;  // 0x38
};
extern Consts2F01 lbl_1_bss_68AF8;
extern float lbl_1_bss_68AFC;  // lbl_1_bss_68AF8.max
void srand(u32 seed);
void fn_1_2F03EC();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_2F03EC;
#pragma force_active off

static inline int FpClass(float x) {
    switch (*(s32*)&x & 0x7f800000) {
    case 0x7f800000:
        if (*(s32*)&x & 0x007fffff) {
            return 1;
        }
        return 2;
    case 0:
        if (*(s32*)&x & 0x007fffff) {
            return 5;
        }
        return 3;
    }
    return 4;
}

static inline float Sqrt(float x) {
    if (x > lbl_1_rodata_26700) {
        double g = __frsqrte((double)x);
        g = lbl_1_rodata_26708 * g * (lbl_1_rodata_26710 - g * g * x);
        g = lbl_1_rodata_26708 * g * (lbl_1_rodata_26710 - g * g * x);
        g = lbl_1_rodata_26708 * g * (lbl_1_rodata_26710 - g * g * x);
        return (float)(x * g);
    } else if (x < lbl_1_rodata_26718) {
        return *__float_nan;
    } else if (FpClass(x) == 1) {
        return *__float_nan;
    }
    return x;
}

// Circumcircle of the triangle (a, b, c): centre and radius, FLT_MAX for both
// when the triangle is degenerate.
extern "C" void fn_1_2F0134(const float* a, const float* b, const float* c,
                            float* centre, float* radius) {
    float ax = a[0] - c[0];
    float ay = a[1] - c[1];
    float az = a[2] - c[2];
    float bx = b[0] - c[0];
    float by = b[1] - c[1];
    float bz = b[2] - c[2];
    float aa = ax * ax + ay * ay + az * az;
    float ab = ax * bx + ay * by + az * bz;
    float bb = bx * bx + by * by + bz * bz;
    float det = aa * bb - ab * ab;
    if (__fabsf(det) > lbl_1_rodata_2674C) {
        float inv = lbl_1_rodata_2672C / det;
        float u = inv * aa * (bb - ab);
        float v = inv * bb * (aa - ab);
        float w = lbl_1_rodata_26720 - v - u;
        float x = v * ax + u * bx;
        float y = v * ay + u * by;
        float z = v * az + u * bz;
        centre[0] = w * c[0] + (v * a[0] + u * b[0]);
        centre[1] = w * c[1] + (v * a[1] + u * b[1]);
        centre[2] = w * c[2] + (v * a[2] + u * b[2]);
        *radius = Sqrt(z * z + (x * x + y * y));
    } else {
        centre[0] = lbl_1_bss_68AFC;
        centre[1] = lbl_1_bss_68AFC;
        centre[2] = lbl_1_bss_68AFC;
        *radius = lbl_1_bss_68AFC;
    }
}

#pragma opt_propagation off
// Static initialiser (.ctors).
extern "C" void fn_1_2F03EC() {
    Consts2F01* consts = &lbl_1_bss_68AF8;
    consts->eps = *__float_epsilon;
    consts->max = *__float_max;
    consts->min = *__float_min;
    srand(0x16f);
    consts->init = 1;
}
#pragma opt_propagation reset
