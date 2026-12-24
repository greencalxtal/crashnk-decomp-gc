// main_rel unit .text 0x2F1E90-0x2F225C
// 3x4 transform helpers (3x3 basis columns in m[0..8], translation m[9..11]),
// quaternion to 3x3, and the unit's static constructor.

typedef float f32;

extern "C" {
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern f32 lbl_1_bss_68BF0[];  // {epsilon, max, min}; 0x10
extern f32 lbl_1_bss_68C00[];  // identity 3x4 (0x40)
void fn_1_2F21D4(void);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_2F21D4;
#pragma force_active off

// p = M * p + t, in place
extern "C" void fn_1_2F1E90(const f32* m, f32* p) {
    f32 x = p[0];
    f32 y = p[1];
    f32 z = p[2];
    f32 rx = m[6] * z + (m[0] * x + m[3] * y);
    f32 ry = m[7] * z + (m[1] * x + m[4] * y);
    f32 rz = m[8] * z + (m[2] * x + m[5] * y);
    p[0] = rx;
    p[1] = ry;
    p[2] = rz;
    p[0] += m[9];
    p[1] += m[10];
    p[2] += m[11];
}

// out = a * b
extern "C" void fn_1_2F1F24(f32* out, const f32* a, const f32* b) {
    f32 t[12];
    int i;
    for (i = 0; i < 4; i++) {
        t[i * 3 + 0] = a[6] * b[i * 3 + 2] + (a[0] * b[i * 3] + a[3] * b[i * 3 + 1]);
        t[i * 3 + 1] = a[7] * b[i * 3 + 2] + (a[1] * b[i * 3] + a[4] * b[i * 3 + 1]);
        t[i * 3 + 2] = a[8] * b[i * 3 + 2] + (a[2] * b[i * 3] + a[5] * b[i * 3 + 1]);
    }
    for (i = 0; i < 9; i++) {
        out[i] = t[i];
    }
    t[9] += a[9];
    t[10] += a[10];
    t[11] += a[11];
    out[9] = t[9];
    out[10] = t[10];
    out[11] = t[11];
}

// packed 3x3 -> 3x3 with 4-float stride
extern "C" void fn_1_2F20C8(f32* out, const f32* src) {
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[4] = src[3];
    out[5] = src[4];
    out[6] = src[5];
    out[8] = src[6];
    out[9] = src[7];
    out[10] = src[8];
}

// quaternion (w at q[0], xyz at q[4..6]) to packed 3x3
extern "C" void fn_1_2F2114(f32* m, const f32* q) {
    f32 y = q[5];
    f32 z = q[6];
    f32 x = q[4];
    f32 w = q[0];
    f32 y2 = 2.0f * y;
    f32 z2 = 2.0f * z;
    f32 x2 = 2.0f * x;
    f32 yy = y2 * y;
    f32 zz = z2 * z;
    f32 xy = y2 * x;
    f32 zw = z2 * w;
    f32 yw = y2 * w;
    f32 xx = x2 * x;
    f32 xz = z2 * x;
    f32 yz = z2 * y;
    f32 xw = x2 * w;
    m[0] = 1.0f - (yy + zz);
    m[3] = xy - zw;
    m[6] = xz + yw;
    m[1] = xy + zw;
    m[4] = 1.0f - (xx + zz);
    m[7] = yz - xw;
    m[2] = xz - yw;
    m[5] = yz + xw;
    m[8] = 1.0f - (xx + yy);
}

extern "C" void fn_1_2F21D4(void) {
    f32* m = lbl_1_bss_68C00;
    lbl_1_bss_68BF0[0] = *(f32*)__float_epsilon;
    lbl_1_bss_68BF0[1] = *(f32*)__float_max;
    lbl_1_bss_68BF0[2] = *(f32*)__float_min;
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 1.0f;
    m[5] = 0.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 1.0f;
    m[9] = 0.0f;
    m[10] = 0.0f;
    m[11] = 0.0f;
}
