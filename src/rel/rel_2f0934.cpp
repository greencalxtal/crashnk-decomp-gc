// main_rel unit .text 0x2F0934-0x2F10CC: eigen decomposition of a symmetric
// 3x3 matrix (rows of four floats): Householder tridiagonalisation followed by
// implicit-shift QL.
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern const float lbl_1_rodata_26768;   // 0.0f
extern const float lbl_1_rodata_2676C;   // 1.0f
extern const double lbl_1_rodata_26770;  // 0.5
extern const double lbl_1_rodata_26778;  // 3.0
extern const double lbl_1_rodata_26780;  // 0.0
extern const float lbl_1_rodata_26788;   // 2.0f
extern const double lbl_1_rodata_26790;  // 1e-6
extern const float lbl_1_rodata_26798;   // -1.0f
extern float __float_nan[];
}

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
    if (x > lbl_1_rodata_26768) {
        double g = __frsqrte((double)x);
        g = lbl_1_rodata_26770 * g * (lbl_1_rodata_26778 - g * g * x);
        g = lbl_1_rodata_26770 * g * (lbl_1_rodata_26778 - g * g * x);
        g = lbl_1_rodata_26770 * g * (lbl_1_rodata_26778 - g * g * x);
        return (float)(x * g);
    } else if (x < lbl_1_rodata_26780) {
        return *__float_nan;
    } else if (FpClass(x) == 1) {
        return *__float_nan;
    }
    return x;
}

// Leaves the eigenvector basis in m. Returns 0 if an eigenvalue does not
// converge within maxIter sweeps. The eigenvalues are not returned.
extern "C" int fn_1_2F0934(float (*m)[4], int maxIter) {
    float subd[3];
    float diag[3];

    if (lbl_1_rodata_26768 != m[2][0]) {
        float xx = m[1][0] * m[1][0];
        float yy = m[2][0] * m[2][0];
        float len = Sqrt(xx + yy);  // not fused in retail
        subd[2] = lbl_1_rodata_26768;
        diag[0] = m[0][0];
        float b = m[1][0] / len;
        float c = m[2][0] / len;
        float d = m[2][1];
        float f = m[2][2];
        float e = m[1][1];
        m[0][0] = lbl_1_rodata_2676C;
        m[1][0] = lbl_1_rodata_26768;
        m[2][0] = lbl_1_rodata_26768;
        m[0][1] = lbl_1_rodata_26768;
        m[1][1] = b;
        float q = lbl_1_rodata_26788 * b * d + c * (f - e);
        m[2][1] = c;
        m[0][2] = lbl_1_rodata_26768;
        m[1][2] = c;
        subd[0] = len;
        subd[1] = d - b * q;
        diag[1] = e + c * q;
        diag[2] = f - c * q;
        m[2][2] = -b;
    } else {
        float a = m[0][0];
        float e = m[1][1];
        float f = m[2][2];
        float b = m[1][0];
        float d = m[2][1];
        diag[0] = a;
        m[0][0] = lbl_1_rodata_2676C;
        m[0][1] = lbl_1_rodata_26768;
        m[0][2] = lbl_1_rodata_26768;
        m[1][0] = lbl_1_rodata_26768;
        m[1][1] = lbl_1_rodata_2676C;
        m[1][2] = lbl_1_rodata_26768;
        m[2][0] = lbl_1_rodata_26768;
        m[2][1] = lbl_1_rodata_26768;
        diag[1] = e;
        diag[2] = f;
        subd[0] = b;
        subd[1] = d;
        subd[2] = lbl_1_rodata_26768;
        m[2][2] = lbl_1_rodata_2676C;
    }

    for (int i0 = 0; i0 < 3; i0++) {
        int i1;
        for (i1 = 0; i1 < maxIter; i1++) {
            int i2;
            for (i2 = i0; i2 <= 1; i2++) {
                if (__fabsf(subd[i2]) < lbl_1_rodata_26790) {
                    break;
                }
            }
            if (i2 == i0) {
                break;
            }

            float g = (diag[i0 + 1] - diag[i0]) / (lbl_1_rodata_26788 * subd[i0]);
            float r = Sqrt(g * g + lbl_1_rodata_2676C);
            if (g < lbl_1_rodata_26768) {
                g = diag[i2] - diag[i0] + subd[i0] / (g - r);
            } else {
                g = diag[i2] - diag[i0] + subd[i0] / (g + r);
            }

            float sn = lbl_1_rodata_2676C;
            float cs = lbl_1_rodata_2676C;
            float p = lbl_1_rodata_26768;
            for (int i3 = i2 - 1; i3 >= i0; i3--) {
                float f = sn * subd[i3];
                float b = cs * subd[i3];
                if (__fabsf(f) > __fabsf(g)) {
                    cs = -g / f;
                    r = Sqrt(cs * cs + lbl_1_rodata_2676C);
                    float t = lbl_1_rodata_26798 / r;
                    sn = -t;
                    cs = t * cs;
                    subd[i3 + 1] = f / sn;
                } else {
                    sn = -f / g;
                    r = Sqrt(sn * sn + lbl_1_rodata_2676C);
                    float t = lbl_1_rodata_26798 / r;
                    cs = -t;
                    sn = t * sn;
                    subd[i3 + 1] = g / cs;
                }
                g = diag[i3 + 1] - p;
                r = (diag[i3] - g) * sn + lbl_1_rodata_26788 * b * cs;
                p = sn * r;
                diag[i3 + 1] = g + p;
                g = cs * r - b;

                for (int k = 0; k < 3; k++) {
                    float h = m[i3 + 1][k];
                    m[i3 + 1][k] = sn * m[i3][k] + cs * h;
                    m[i3][k] = cs * m[i3][k] - sn * h;
                }
            }
            diag[i0] -= p;
            subd[i0] = g;
            subd[i2] = lbl_1_rodata_26768;
        }
        if (i1 == maxIter) {
            return 0;
        }
    }
    return 1;
}
