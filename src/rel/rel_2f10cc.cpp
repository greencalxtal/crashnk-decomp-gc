// main_rel unit .text 0x2F10CC-0x2F1758: 3x4 matrix helpers (Mtx, rows of four
// floats; only the 3x3 part is touched) and the unit's static initialiser.
//
// fn_1_2396A0 is the engine memcpy. The .bss/.rodata stay with the auto
// objects; the .ctors word is emitted by ctor_ref below.

typedef float Mtx34[3][4];

struct Consts2F10 {
    float eps, max, min, pad;
    Mtx34 zero;
    Mtx34 identity;
};

extern "C" {
extern const float lbl_1_rodata_26768;  // 0.0f
extern const float lbl_1_rodata_2676C;  // 1.0f
extern const float lbl_1_rodata_26788;  // 2.0f
extern float __float_epsilon[];
extern float __float_max[];
extern float __float_min[];
extern Consts2F10 lbl_1_bss_68B80;
void fn_1_2396A0(void* dst, const void* src, int n);
void fn_1_2F16B8();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_2F16B8;
#pragma force_active off

static inline void Zero(Mtx34 m) {
    m[0][2] = m[0][1] = m[0][0] = lbl_1_rodata_26768;
    m[1][2] = m[1][1] = m[1][0] = lbl_1_rodata_26768;
    m[2][2] = m[2][1] = m[2][0] = lbl_1_rodata_26768;
}

static inline void Identity(Mtx34 m) {
    m[0][0] = lbl_1_rodata_2676C;
    m[0][1] = lbl_1_rodata_26768;
    m[0][2] = lbl_1_rodata_26768;
    m[1][0] = lbl_1_rodata_26768;
    m[1][1] = lbl_1_rodata_2676C;
    m[1][2] = lbl_1_rodata_26768;
    m[2][0] = lbl_1_rodata_26768;
    m[2][1] = lbl_1_rodata_26768;
    m[2][2] = lbl_1_rodata_2676C;
}

// 3x3 inverse; no singular check, as retail.
static inline void Inverse(Mtx34 d, const Mtx34 s) {
    float inv = lbl_1_rodata_2676C
                / (s[2][0] * (s[0][1] * s[1][2] - s[0][2] * s[1][1])
                   + (s[0][0] * (s[1][1] * s[2][2] - s[1][2] * s[2][1])
                      - s[1][0] * (s[0][1] * s[2][2] - s[0][2] * s[2][1])));
    d[0][0] = inv * (s[1][1] * s[2][2] - s[1][2] * s[2][1]);
    d[1][0] = inv * -(s[1][0] * s[2][2] - s[1][2] * s[2][0]);
    d[2][0] = inv * (s[1][0] * s[2][1] - s[1][1] * s[2][0]);
    d[0][1] = inv * -(s[0][1] * s[2][2] - s[0][2] * s[2][1]);
    d[1][1] = inv * (s[0][0] * s[2][2] - s[0][2] * s[2][0]);
    d[2][1] = inv * -(s[0][0] * s[2][1] - s[0][1] * s[2][0]);
    d[0][2] = inv * (s[0][1] * s[1][2] - s[0][2] * s[1][1]);
    d[1][2] = inv * -(s[0][0] * s[1][2] - s[0][2] * s[1][0]);
    d[2][2] = inv * (s[0][0] * s[1][1] - s[0][1] * s[1][0]);
}

extern "C" void fn_1_2F10CC(Mtx34 m) {
    Zero(m);
}

// Skew-symmetric (cross product) matrix of v.
extern "C" void fn_1_2F10FC(Mtx34 m, const float* v) {
    m[0][0] = lbl_1_rodata_26768;
    m[1][0] = -v[2];
    m[2][0] = v[1];
    m[0][1] = v[2];
    m[1][1] = lbl_1_rodata_26768;
    m[2][1] = -v[0];
    m[0][2] = -v[1];
    m[1][2] = v[0];
    m[2][2] = lbl_1_rodata_26768;
}

extern "C" void fn_1_2F1150(Mtx34 m) {
    Identity(m);
}

// In-place inverse.
extern "C" void fn_1_2F1188(Mtx34 m) {
    Mtx34 tmp __attribute__((aligned(16)));
    fn_1_2396A0(tmp, m, sizeof(Mtx34));
    Inverse(m, tmp);
}

extern "C" void fn_1_2F132C(Mtx34 dst, const Mtx34 src) {
    Mtx34 tmp __attribute__((aligned(16)));
    Inverse(tmp, src);
    fn_1_2396A0(dst, tmp, sizeof(Mtx34));
}

// dst = b * a (3x3).
extern "C" void fn_1_2F1488(Mtx34 dst, const Mtx34 a, const Mtx34 b) {
    Mtx34 tmp __attribute__((aligned(16)));
    tmp[0][0] = a[0][0] * b[0][0] + a[1][0] * b[0][1] + a[2][0] * b[0][2];
    tmp[1][0] = a[0][0] * b[1][0] + a[1][0] * b[1][1] + a[2][0] * b[1][2];
    tmp[2][0] = a[0][0] * b[2][0] + a[1][0] * b[2][1] + a[2][0] * b[2][2];
    tmp[0][1] = a[0][1] * b[0][0] + a[1][1] * b[0][1] + a[2][1] * b[0][2];
    tmp[1][1] = a[0][1] * b[1][0] + a[1][1] * b[1][1] + a[2][1] * b[1][2];
    tmp[2][1] = a[0][1] * b[2][0] + a[1][1] * b[2][1] + a[2][1] * b[2][2];
    tmp[0][2] = a[0][2] * b[0][0] + a[1][2] * b[0][1] + a[2][2] * b[0][2];
    tmp[1][2] = a[0][2] * b[1][0] + a[1][2] * b[1][1] + a[2][2] * b[1][2];
    tmp[2][2] = a[0][2] * b[2][0] + a[1][2] * b[2][1] + a[2][2] * b[2][2];
    fn_1_2396A0(dst, tmp, sizeof(Mtx34));
}

// Rotation matrix from a quaternion: w at q[0], x, y, z at q[4..6].
extern "C" void fn_1_2F15F8(Mtx34 m, const float* q) {
    float x2 = lbl_1_rodata_26788 * q[4];
    float y2 = lbl_1_rodata_26788 * q[5];
    float z2 = lbl_1_rodata_26788 * q[6];
    float yy = y2 * q[5];
    float zz = z2 * q[6];
    float xy = y2 * q[4];
    float wz = z2 * q[0];
    float xx = x2 * q[4];
    float wy = y2 * q[0];
    float xz = z2 * q[4];
    float yz = z2 * q[5];
    float wx = x2 * q[0];
    m[0][0] = lbl_1_rodata_2676C - (yy + zz);
    m[1][0] = xy - wz;
    m[2][0] = xz + wy;
    m[0][1] = xy + wz;
    m[1][1] = lbl_1_rodata_2676C - (xx + zz);
    m[2][1] = yz - wx;
    m[0][2] = xz - wy;
    m[1][2] = yz + wx;
    m[2][2] = lbl_1_rodata_2676C - (xx + yy);
}

// Static initialiser (.ctors).
extern "C" void fn_1_2F16B8() {
    lbl_1_bss_68B80.eps = *__float_epsilon;
    lbl_1_bss_68B80.max = *__float_max;
    lbl_1_bss_68B80.min = *__float_min;
    Zero(lbl_1_bss_68B80.zero);
    Identity(lbl_1_bss_68B80.identity);
}
