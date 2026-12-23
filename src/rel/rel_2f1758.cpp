// main_rel unit .text 0x2F1758-0x2F1E90: 4x3 transforms (m[c][r]: three basis
// columns plus translation m[3]) and their products with vectors and 3x4 Mtx.
//
// fn_1_2396A0 is the engine memcpy. .rodata stays with the auto object.

typedef float Mtx34[3][4];
typedef float Mtx43[4][3];

extern "C" {
extern const float lbl_1_rodata_267A0;  // 0.0f
extern const float lbl_1_rodata_267A4;  // 1.0f
void fn_1_2396A0(void* dst, const void* src, int n);

// Identity.
void fn_1_2F1758(Mtx43 m) {
    m[0][0] = lbl_1_rodata_267A4;
    m[0][1] = lbl_1_rodata_267A0;
    m[0][2] = lbl_1_rodata_267A0;
    m[1][0] = lbl_1_rodata_267A0;
    m[1][1] = lbl_1_rodata_267A4;
    m[1][2] = lbl_1_rodata_267A0;
    m[2][0] = lbl_1_rodata_267A0;
    m[2][1] = lbl_1_rodata_267A0;
    m[2][2] = lbl_1_rodata_267A4;
    m[3][0] = lbl_1_rodata_267A0;
    m[3][1] = lbl_1_rodata_267A0;
    m[3][2] = lbl_1_rodata_267A0;
}
}

static inline void InvTranslate(Mtx43 m, float x, float y, float z) {
    m[3][0] = -(m[0][0] * x + m[1][0] * y + m[2][0] * z);
    m[3][1] = -(m[0][1] * x + m[1][1] * y + m[2][1] * z);
    m[3][2] = -(m[0][2] * x + m[1][2] * y + m[2][2] * z);
}

static inline void Swap(float& a, float& b) {
    float t = a;
    a = b;
    b = t;
}

// In-place rigid inverse. Retail computes the translation twice.
extern "C" void fn_1_2F179C(Mtx43 m) {
    Swap(m[1][0], m[0][1]);
    Swap(m[2][0], m[0][2]);
    Swap(m[2][1], m[1][2]);
    float x = m[3][0];
    float y = m[3][1];
    float z = m[3][2];
    InvTranslate(m, x, y, z);
    InvTranslate(m, x, y, z);
}

// Rigid inverse into d.
extern "C" void fn_1_2F1884(Mtx43 d, const Mtx43 s) {
    d[0][0] = s[0][0];
    d[0][1] = s[1][0];
    d[0][2] = s[2][0];
    d[1][0] = s[0][1];
    d[1][1] = s[1][1];
    d[1][2] = s[2][1];
    d[2][0] = s[0][2];
    d[2][1] = s[1][2];
    d[2][2] = s[2][2];
    d[3][0] = -(s[0][0] * s[3][0] + s[0][1] * s[3][1] + s[0][2] * s[3][2]);
    d[3][1] = -(s[1][0] * s[3][0] + s[1][1] * s[3][1] + s[1][2] * s[3][2]);
    d[3][2] = -(s[2][0] * s[3][0] + s[2][1] * s[3][1] + s[2][2] * s[3][2]);
}

// b = A * b * A^T in place (A = rotation of a): tensor rotation.
extern "C" void fn_1_2F190C(const Mtx43 a, Mtx34 b) {
    {
        float x = b[0][0];
        b[0][0] = a[0][0] * x + a[1][0] * b[1][0] + a[2][0] * b[2][0];
        float y = b[1][0];
        b[1][0] = a[0][1] * x + a[1][1] * y + a[2][1] * b[2][0];
        b[2][0] = a[0][2] * x + a[1][2] * y + a[2][2] * b[2][0];
    }
    {
        float x = b[0][1];
        b[0][1] = a[0][0] * x + a[1][0] * b[1][1] + a[2][0] * b[2][1];
        float y = b[1][1];
        b[1][1] = a[0][1] * x + a[1][1] * y + a[2][1] * b[2][1];
        b[2][1] = a[0][2] * x + a[1][2] * y + a[2][2] * b[2][1];
    }
    {
        float x = b[0][2];
        b[0][2] = a[0][0] * x + a[1][0] * b[1][2] + a[2][0] * b[2][2];
        float y = b[1][2];
        b[1][2] = a[0][1] * x + a[1][1] * y + a[2][1] * b[2][2];
        b[2][2] = a[0][2] * x + a[1][2] * y + a[2][2] * b[2][2];
    }
    {
        float x = b[0][0];
        b[0][0] = a[0][0] * x + a[1][0] * b[0][1] + a[2][0] * b[0][2];
        float y = b[0][1];
        b[0][1] = a[0][1] * x + a[1][1] * y + a[2][1] * b[0][2];
        b[0][2] = a[0][2] * x + a[1][2] * y + a[2][2] * b[0][2];
    }
    {
        float x = b[1][0];
        b[1][0] = a[0][0] * x + a[1][0] * b[1][1] + a[2][0] * b[1][2];
        float y = b[1][1];
        b[1][1] = a[0][1] * x + a[1][1] * y + a[2][1] * b[1][2];
        b[1][2] = a[0][2] * x + a[1][2] * y + a[2][2] * b[1][2];
    }
    {
        float x = b[2][0];
        b[2][0] = a[0][0] * x + a[1][0] * b[2][1] + a[2][0] * b[2][2];
        float y = b[2][1];
        b[2][1] = a[0][1] * x + a[1][1] * y + a[2][1] * b[2][2];
        b[2][2] = a[0][2] * x + a[1][2] * y + a[2][2] * b[2][2];
    }
}

// d = A * b * A^T.
extern "C" void fn_1_2F1AE4(Mtx34 d, const Mtx43 a, const Mtx34 b) {
    Mtx34 r __attribute__((aligned(16)));
    Mtx34 t;
    t[0][0] = a[0][0] * b[0][0] + a[1][0] * b[1][0] + a[2][0] * b[2][0];
    t[1][0] = a[0][1] * b[0][0] + a[1][1] * b[1][0] + a[2][1] * b[2][0];
    t[2][0] = a[0][2] * b[0][0] + a[1][2] * b[1][0] + a[2][2] * b[2][0];
    t[0][1] = a[0][0] * b[0][1] + a[1][0] * b[1][1] + a[2][0] * b[2][1];
    t[1][1] = a[0][1] * b[0][1] + a[1][1] * b[1][1] + a[2][1] * b[2][1];
    t[2][1] = a[0][2] * b[0][1] + a[1][2] * b[1][1] + a[2][2] * b[2][1];
    t[0][2] = a[0][0] * b[0][2] + a[1][0] * b[1][2] + a[2][0] * b[2][2];
    t[1][2] = a[0][1] * b[0][2] + a[1][1] * b[1][2] + a[2][1] * b[2][2];
    t[2][2] = a[0][2] * b[0][2] + a[1][2] * b[1][2] + a[2][2] * b[2][2];
    r[0][0] = t[0][0] * a[0][0] + t[0][1] * a[1][0] + t[0][2] * a[2][0];
    r[1][0] = t[1][0] * a[0][0] + t[1][1] * a[1][0] + t[1][2] * a[2][0];
    r[2][0] = t[2][0] * a[0][0] + t[2][1] * a[1][0] + t[2][2] * a[2][0];
    r[0][1] = t[0][0] * a[0][1] + t[0][1] * a[1][1] + t[0][2] * a[2][1];
    r[1][1] = t[1][0] * a[0][1] + t[1][1] * a[1][1] + t[1][2] * a[2][1];
    r[2][1] = t[2][0] * a[0][1] + t[2][1] * a[1][1] + t[2][2] * a[2][1];
    r[0][2] = t[0][0] * a[0][2] + t[0][1] * a[1][2] + t[0][2] * a[2][2];
    r[1][2] = t[1][0] * a[0][2] + t[1][1] * a[1][2] + t[1][2] * a[2][2];
    r[2][2] = t[2][0] * a[0][2] + t[2][1] * a[1][2] + t[2][2] * a[2][2];
    fn_1_2396A0(d, r, sizeof(Mtx34));
}

// Rotate v. Retail also stores d[3] from a register nothing set (f6); zero is
// stored here instead.
extern "C" void fn_1_2F1D44(float* d, const Mtx43 m, const float* v) {
    float x = m[0][0] * v[0] + m[1][0] * v[1] + m[2][0] * v[2];
    float y = m[0][1] * v[0] + m[1][1] * v[1] + m[2][1] * v[2];
    float z = m[0][2] * v[0] + m[1][2] * v[1] + m[2][2] * v[2];
    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = lbl_1_rodata_267A0;
}

// Transform point v. d[3] is zero, as above (retail stores the unset f8).
extern "C" void fn_1_2F1DAC(float* d, const Mtx43 m, const float* v) {
    float x = m[0][0] * v[0] + m[1][0] * v[1] + m[2][0] * v[2] + m[3][0];
    float y = m[0][1] * v[0] + m[1][1] * v[1] + m[2][1] * v[2] + m[3][1];
    float z = m[0][2] * v[0] + m[1][2] * v[1] + m[2][2] * v[2] + m[3][2];
    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = lbl_1_rodata_267A0;
}

// Rotate v in place.
extern "C" void fn_1_2F1E2C(const Mtx43 m, float* v) {
    float x = m[0][0] * v[0] + m[1][0] * v[1] + m[2][0] * v[2];
    float y = m[0][1] * v[0] + m[1][1] * v[1] + m[2][1] * v[2];
    float z = m[0][2] * v[0] + m[1][2] * v[1] + m[2][2] * v[2];
    v[0] = x;
    v[1] = y;
    v[2] = z;
}
