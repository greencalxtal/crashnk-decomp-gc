// REL unit .text 0x25788C..0x257CD4: fn_1_25788C projects
// arg0 fields through fn_1_2F1D44 twice (locals), scales
// the resulting vector by arg0+0x34 and clamps its
// sqrtf length to arg0+0x38 before accumulating into
// *(arg0+0x1C) fields +0x90..+0x98. fn_1_257A9C inits
// arg0 (fn_1_2348C8, stamp lbl_1_data_354E0, vec/params
// from arg2/floats) and normalizes the +0x20 vec by its
// sqrtf length. Returns arg0 from the ctor.

typedef signed int s32;
typedef float f32;
typedef double f64;

extern char lbl_1_data_354E0[];
extern float __float_nan;

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" {
void fn_1_25788C(void* arg0);
void* fn_1_257A9C(void* arg0, void* arg1, void* arg2, f32 f0, f32 f1,
                  f32 f2);
void fn_1_2348C8(void* self);
void fn_1_2F1884(void* out, void* src);
void fn_1_2F1D44(void* out, void* a, void* b);
}

extern "C" void fn_1_25788C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* temp = *(char**)(arg0 + 0x1C);
    f32 local50[12];
    f32 local40[4];
    f32 local20[3];
    f32 local30[4];
    fn_1_2F1884(local50, temp + 0xE0);
    fn_1_2F1D44(local40, local50, temp + 0x70);
    f32 t5 = *(f32*)(arg0 + 0x24);
    f32 t6 = *(f32*)(arg0 + 0x20);
    f32 t4 = *(f32*)(arg0 + 0x28);
    f32 t3 = *(f32*)(arg0 + 0x30);
    f32 t0 = (t3 - ((t4 * local40[2]) + ((t6 * local40[0]) + (t5 * local40[1])))) *
             *(f32*)(arg0 + 0x34);
    f32 t2 = t0 * t6;
    f32 t1 = t0 * t5;
    local20[0] = t2;
    local20[1] = t1;
    local20[2] = t0 * t4;
    fn_1_2F1D44(local30, temp + 0xE0, local20);
    f32 vx = local30[0];
    f32 vy = local30[1];
    f32 vz = local30[2];
    f32 len2 = (f32)(((f64)vy * (f64)vy + (f64)vx * (f64)vx) +
                     (f64)vz * (f64)vz);
    f32 len = len2;
    if (len2 > 0.0f) {
        len = sqrtApprox(len2);
    } else if (!(len2 >= 0.0f)) {
        len = __float_nan;
    }
    f32 limit = *(f32*)(arg0 + 0x38);
    if (len > limit) {
        f32 scale = limit / len;
        vx *= scale;
        vy *= scale;
        vz *= scale;
    }
    temp = *(char**)(arg0 + 0x1C);
    *(f32*)(temp + 0x90) = *(f32*)(temp + 0x90) + vx;
    *(f32*)(temp + 0x94) = *(f32*)(temp + 0x94) + vy;
    *(f32*)(temp + 0x98) = *(f32*)(temp + 0x98) + vz;
}

extern "C" void* fn_1_257A9C(void* arg0_, void* arg1, void* arg2_,
                             f32 f0, f32 f1, f32 f2) {
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    fn_1_2348C8(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_354E0;
    *(void**)(arg0 + 0x1C) = arg1;
    *(f32*)(arg0 + 0x20) = *(f32*)(arg2 + 0);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg2 + 4);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg2 + 8);
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg2 + 0xC);
    *(f32*)(arg0 + 0x30) = f0;
    *(f32*)(arg0 + 0x34) = f1;
    *(f32*)(arg0 + 0x38) = f2;
    f32 x = *(f32*)(arg0 + 0x20);
    f32 y = *(f32*)(arg0 + 0x24);
    f32 z = *(f32*)(arg0 + 0x28);
    f32 len2 = ((x * x) + (y * y)) + (z * z);
    f32 len = len2;
    if (len2 > 0.0f) {
        len = sqrtApprox(len2);
    } else if (!(len2 >= 0.0f)) {
        len = __float_nan;
    }
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        *(f32*)(arg0 + 0x20) = x * inv;
        *(f32*)(arg0 + 0x24) = y * inv;
        *(f32*)(arg0 + 0x28) = z * inv;
    }
    return arg0_;
}
