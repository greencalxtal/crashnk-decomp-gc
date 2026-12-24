// main_rel unit .text 0x27B354-0x27CC9C
// Havok GJK simplex solver: finds the feature of a 1..4 point simplex closest
// to the origin (Johnson's subalgorithm), reorders the points so that feature
// comes first, and writes its barycentric weights.

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

// a/b are the per-point support indices kept in step with the points.
struct SimplexState {
    int a[4];
    int b[4];
    int n;
};

extern "C" {
extern float lbl_1_bss_66BBC; // initial "best distance squared"

// out = cross(a - o, b - o); w is left undefined
void fn_1_27CC9C(Vec4* out, const Vec4* o, const Vec4* a, const Vec4* b);
// outN = dot(a - otherN, a) for the three other points
void fn_1_27CD04(float* out1, float* out2, float* out3, const Vec4* a, const Vec4* b,
                 const Vec4* c, const Vec4* d);
// swaps points i and j together with their indices
void fn_1_27CDD8(SimplexState* state, Vec4* p, int i, int j);
// out1 = dot(a - b, d), out2 = dot(a - c, d)
void fn_1_27CE5C(float* out1, float* out2, const Vec4* a, const Vec4* b, const Vec4* c,
                 const Vec4* d);
// out = dot(a - b, c)
void fn_1_27CEF4(float* out, const Vec4* a, const Vec4* b, const Vec4* c);
}

#define EPS 0.00001f

static inline float LengthSq(float x, float y, float z) {
    return z * z + (x * x + y * y);
}

// squared length of s * a + t * b
static inline float EdgeDistSq(const Vec4& a, float s, const Vec4& b, float t) {
    return LengthSq(s * a.x + t * b.x, s * a.y + t * b.y, s * a.z + t * b.z);
}

// squared length of s * a + t * b + u * c
static inline float FaceDistSq(const Vec4& a, float s, const Vec4& b, float t, const Vec4& c,
                               float u) {
    return LengthSq(s * a.x + t * b.x + u * c.x, s * a.y + t * b.y + u * c.y,
                    s * a.z + t * b.z + u * c.z);
}

static inline float Dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

extern "C" int fn_1_27B354(Vec4* p, SimplexState* state, float* bary) {
    float coeff[4];
    int pair[2][2];
    int count = 0;
    int swaps = 0;
    float best = lbl_1_bss_66BBC;
    int i;

    switch (state->n) {
    case 0:
        break;

    case 1:
        bary[0] = 1.0f;
        return 1;

    case 2: {
        float d1, d2;
        fn_1_27CEF4(&d1, &p[0], &p[1], &p[0]);
        if (d1 <= EPS) {
            bary[0] = 1.0f;
            state->n = 1;
            return 1;
        }
        fn_1_27CEF4(&d2, &p[1], &p[0], &p[1]);
        if (d2 <= EPS) {
            bary[0] = 1.0f;
            state->n = 1;
            goto swap01;
        }
        float sum = d2 + d1;
        bary[0] = d2 / sum;
        bary[1] = d1 / sum;
        return 1;
    }

    case 3: {
        float a1, a2, b0, b2, c0, c1;

        fn_1_27CE5C(&a1, &a2, &p[0], &p[1], &p[2], &p[0]);
        if (a1 <= EPS && a2 <= EPS) {
            bary[0] = 1.0f;
            state->n = 1;
            return 1;
        }
        coeff[0] = 1.0f;
        fn_1_27CE5C(&b0, &b2, &p[1], &p[0], &p[2], &p[1]);
        if (b0 <= EPS && b2 <= EPS) {
            bary[0] = 1.0f;
            state->n = 1;
            goto swap01;
        }
        pair[0][0] = 1;
        coeff[0] = 1.0f;
        pair[0][1] = 0;
        fn_1_27CE5C(&c0, &c1, &p[2], &p[0], &p[1], &p[2]);
        if (c0 <= EPS && c1 <= EPS) {
            bary[0] = 1.0f;
            state->n = 1;
            goto swap02;
        }
        pair[0][0] = 2;
        coeff[0] = 1.0f;
        count = 1;
        swaps = 1;
        pair[0][1] = 0;

        float g, h, k;
        // edge 01. Retail keeps the pending swap of the vertex case here.
        fn_1_27CEF4(&g, &p[0], &p[2], &p[1]);
        float face2 = a2 * b0 + g * a1;
        if (b0 > 0.0f && a1 > 0.0f) {
            float inv = 1.0f / (b0 + a1);
            if (face2 <= EPS) {
                bary[0] = b0 * inv;
                bary[1] = a1 * inv;
                state->n = 2;
                return 1;
            }
            count = 2;
            coeff[0] = b0 * inv;
            coeff[1] = a1 * inv;
        }

        // edge 02
        fn_1_27CEF4(&h, &p[0], &p[1], &p[2]);
        float face1 = a1 * c0 + h * a2;
        if (c0 > 0.0f && a2 > 0.0f) {
            float inv = 1.0f / (c0 + a2);
            if (face1 <= EPS) {
                bary[0] = c0 * inv;
                bary[1] = a2 * inv;
                state->n = 2;
                goto swap12;
            }
            pair[0][0] = 1;
            count = 2;
            coeff[0] = c0 * inv;
            swaps = 1;
            coeff[1] = a2 * inv;
            pair[0][1] = 2;
        }

        // edge 12
        fn_1_27CEF4(&k, &p[1], &p[0], &p[2]);
        float face0 = b0 * c1 + k * b2;
        if (c1 > 0.0f && b2 > 0.0f) {
            float inv = 1.0f / (c1 + b2);
            if (face0 <= EPS) {
                bary[1] = c1 * inv;
                bary[0] = b2 * inv;
                state->n = 2;
                goto swap02;
            }
            pair[0][0] = 0;
            count = 2;
            coeff[1] = c1 * inv;
            swaps = 1;
            coeff[0] = b2 * inv;
            pair[0][1] = 2;
        }

        // interior of the triangle
        if (face0 > 0.0f && face1 > 0.0f && face2 > 0.0f) {
            float inv = 1.0f / (face2 + (face0 + face1));
            bary[0] = face0 * inv;
            bary[1] = face1 * inv;
            bary[2] = face2 * inv;
            return 1;
        }

        for (i = 0; i < count; i++) {
            bary[i] = coeff[i];
        }
        for (i = 0; i < swaps; i++) {
            fn_1_27CDD8(state, p, pair[i][0], pair[i][1]);
        }
        state->n = count;
        return 1;
    }

    case 4: {
        // xN = dot(pX - pN, pX)
        float a1, a2, a3;
        float b0, b2, b3;
        float c0, c1, c3;
        float d0, d1, d2;
        float dist;

        // vertices
        fn_1_27CD04(&a1, &a2, &a3, &p[0], &p[1], &p[2], &p[3]);
        if (a1 <= EPS && a2 <= EPS && a3 <= EPS) {
            bary[0] = 1.0f;
            state->n = 1;
            return 1;
        }
        dist = Dot(p[0], p[0]);
        if (dist < best) {
            best = dist;
            count = 1;
            coeff[0] = 1.0f;
        }
        fn_1_27CD04(&b0, &b2, &b3, &p[1], &p[0], &p[2], &p[3]);
        if (b0 <= EPS && b2 <= EPS && b3 <= EPS) {
            bary[0] = 1.0f;
            state->n = 1;
            goto swap01;
        }
        dist = Dot(p[1], p[1]);
        if (dist < best) {
            best = dist;
            count = 1;
            swaps = 1;
            coeff[0] = 1.0f;
            pair[0][0] = 1;
            pair[0][1] = 0;
        }
        fn_1_27CD04(&c0, &c1, &c3, &p[2], &p[0], &p[1], &p[3]);
        if (c0 <= EPS && c1 <= EPS && c3 <= EPS) {
            bary[0] = 1.0f;
            state->n = 1;
            goto swap02;
        }
        dist = Dot(p[2], p[2]);
        if (dist < best) {
            best = dist;
            count = 1;
            swaps = 1;
            coeff[0] = 1.0f;
            pair[0][0] = 2;
            pair[0][1] = 0;
        }
        fn_1_27CD04(&d0, &d1, &d2, &p[3], &p[0], &p[1], &p[2]);
        if (d0 <= EPS && d1 <= EPS && d2 <= EPS) {
            bary[0] = 1.0f;
            fn_1_27CDD8(state, p, 0, 3);
            state->n = 1;
            return 1;
        }
        dist = Dot(p[3], p[3]);
        if (dist < best) {
            best = dist;
            count = 1;
            swaps = 1;
            coeff[0] = 1.0f;
            pair[0][0] = 3;
            pair[0][1] = 0;
        }

        // Edges. mIJK = dot(pI - pJ, pK), eIJ_K = weight of point K in triangle IJK.
        // Retail never clears a pending vertex swap when edge 01 wins.
        float m021, m031, m012, m032, m013, m023, m102, m132, m103, m123, m203, m213;

        // edge 01
        fn_1_27CE5C(&m021, &m031, &p[0], &p[2], &p[3], &p[1]);
        float e01_2 = a2 * b0 + m021 * a1;
        float e01_3 = a3 * b0 + m031 * a1;
        if (b0 > 0.0f && a1 > 0.0f) {
            float inv = 1.0f / (b0 + a1);
            if (e01_2 <= EPS && e01_3 <= EPS) {
                bary[0] = b0 * inv;
                bary[1] = a1 * inv;
                state->n = 2;
                return 1;
            }
            float s = b0 * inv;
            float t = a1 * inv;
            dist = EdgeDistSq(p[0], s, p[1], t);
            if (dist < best) {
                best = dist;
                coeff[0] = s;
                count = 2;
                coeff[1] = t;
            }
        }

        // edge 02
        fn_1_27CE5C(&m012, &m032, &p[0], &p[1], &p[3], &p[2]);
        float e02_1 = a1 * c0 + m012 * a2;
        float e02_3 = a3 * c0 + m032 * a2;
        if (c0 > 0.0f && a2 > 0.0f) {
            float inv = 1.0f / (c0 + a2);
            if (e02_1 <= EPS && e02_3 <= EPS) {
                bary[0] = c0 * inv;
                bary[1] = a2 * inv;
                state->n = 2;
                goto swap12;
            }
            float s = c0 * inv;
            float t = a2 * inv;
            dist = EdgeDistSq(p[0], s, p[2], t);
            if (dist < best) {
                swaps = 1;
                count = 2;
                best = dist;
                coeff[0] = s;
                coeff[1] = t;
                pair[0][0] = 1;
                pair[0][1] = 2;
            }
        }

        // edge 03
        fn_1_27CE5C(&m013, &m023, &p[0], &p[1], &p[2], &p[3]);
        float e03_1 = a1 * d0 + m013 * a3;
        float e03_2 = a2 * d0 + m023 * a3;
        if (d0 > 0.0f && a3 > 0.0f) {
            float inv = 1.0f / (d0 + a3);
            if (e03_1 <= EPS && e03_2 <= EPS) {
                bary[0] = d0 * inv;
                bary[1] = a3 * inv;
                fn_1_27CDD8(state, p, 1, 3);
                state->n = 2;
                return 1;
            }
            float s = d0 * inv;
            float t = a3 * inv;
            dist = EdgeDistSq(p[0], s, p[3], t);
            if (dist < best) {
                swaps = 1;
                count = 2;
                best = dist;
                coeff[0] = s;
                coeff[1] = t;
                pair[0][0] = 1;
                pair[0][1] = 3;
            }
        }

        // edge 12
        fn_1_27CE5C(&m102, &m132, &p[1], &p[0], &p[3], &p[2]);
        float e12_0 = b0 * c1 + m102 * b2;
        float e12_3 = b3 * c1 + m132 * b2;
        if (c1 > 0.0f && b2 > 0.0f) {
            float inv = 1.0f / (c1 + b2);
            if (e12_0 <= EPS && e12_3 <= EPS) {
                bary[1] = c1 * inv;
                bary[0] = b2 * inv;
                state->n = 2;
                goto swap02;
            }
            float s = c1 * inv;
            float t = b2 * inv;
            dist = EdgeDistSq(p[1], s, p[2], t);
            if (dist < best) {
                count = 2;
                best = dist;
                coeff[0] = t;
                swaps = 1;
                coeff[1] = s;
                pair[0][0] = 2;
                pair[0][1] = 0;
            }
        }

        // edge 13
        fn_1_27CE5C(&m103, &m123, &p[1], &p[0], &p[2], &p[3]);
        float e13_0 = b0 * d1 + m103 * b3;
        float e13_2 = b2 * d1 + m123 * b3;
        if (d1 > 0.0f && b3 > 0.0f) {
            float inv = 1.0f / (d1 + b3);
            if (e13_0 <= EPS && e13_2 <= EPS) {
                bary[1] = d1 * inv;
                bary[0] = b3 * inv;
                fn_1_27CDD8(state, p, 0, 3);
                state->n = 2;
                return 1;
            }
            float s = d1 * inv;
            float t = b3 * inv;
            dist = EdgeDistSq(p[1], s, p[3], t);
            if (dist < best) {
                best = dist;
                count = 2;
                swaps = 1;
                coeff[0] = t;
                coeff[1] = s;
                pair[0][0] = 3;
                pair[0][1] = 0;
            }
        }

        // edge 23
        fn_1_27CE5C(&m203, &m213, &p[2], &p[0], &p[1], &p[3]);
        float e23_0 = c0 * d2 + m203 * c3;
        float e23_1 = c1 * d2 + m213 * c3;
        if (d2 > 0.0f && c3 > 0.0f) {
            float inv = 1.0f / (d2 + c3);
            if (e23_0 <= EPS && e23_1 <= EPS) {
                bary[0] = d2 * inv;
                bary[1] = c3 * inv;
                fn_1_27CDD8(state, p, 1, 3);
                state->n = 2;
                goto swap02;
            }
            float s = d2 * inv;
            float t = c3 * inv;
            dist = EdgeDistSq(p[2], s, p[3], t);
            if (dist < best) {
                count = 2;
                best = dist;
                coeff[1] = t;
                coeff[0] = s;
                swaps = 2;
                pair[0][0] = 2;
                pair[0][1] = 0;
                pair[1][0] = 1;
                pair[1][1] = 3;
            }
        }

        // face 012
        float e012_3 = m032 * e01_2 + (a3 * e12_0 + m031 * e02_1);
        if (e12_0 > 0.0f && e02_1 > 0.0f && e01_2 > 0.0f) {
            float inv = 1.0f / (e01_2 + (e12_0 + e02_1));
            if (e012_3 <= EPS) {
                bary[0] = e12_0 * inv;
                bary[1] = e02_1 * inv;
                bary[2] = e01_2 * inv;
                state->n = 3;
                return 1;
            }
            float s = e12_0 * inv;
            float t = e02_1 * inv;
            float u = e01_2 * inv;
            dist = FaceDistSq(p[0], s, p[1], t, p[2], u);
            if (dist < best) {
                best = dist;
                coeff[0] = s;
                count = 3;
                swaps = 0;
                coeff[1] = t;
                coeff[2] = u;
            }
        }

        // face 013
        float e013_2 = m023 * e01_3 + (a2 * e13_0 + m021 * e03_1);
        if (e13_0 > 0.0f && e03_1 > 0.0f && e01_3 > 0.0f) {
            float inv = 1.0f / (e01_3 + (e13_0 + e03_1));
            if (e013_2 <= EPS) {
                bary[0] = e13_0 * inv;
                bary[1] = e03_1 * inv;
                bary[2] = e01_3 * inv;
                fn_1_27CDD8(state, p, 2, 3);
                state->n = 3;
                return 1;
            }
            float s = e13_0 * inv;
            float t = e03_1 * inv;
            float u = e01_3 * inv;
            dist = FaceDistSq(p[0], s, p[1], t, p[3], u);
            if (dist < best) {
                count = 3;
                best = dist;
                coeff[0] = s;
                swaps = 1;
                coeff[1] = t;
                coeff[2] = u;
                pair[0][0] = 2;
                pair[0][1] = 3;
            }
        }

        // face 023
        float e023_1 = m013 * e02_3 + (a1 * e23_0 + m012 * e03_2);
        if (e23_0 > 0.0f && e03_2 > 0.0f && e02_3 > 0.0f) {
            float inv = 1.0f / (e02_3 + (e23_0 + e03_2));
            if (e023_1 <= EPS) {
                bary[0] = e23_0 * inv;
                bary[2] = e03_2 * inv;
                bary[1] = e02_3 * inv;
                fn_1_27CDD8(state, p, 1, 3);
                state->n = 3;
                return 1;
            }
            float s = e23_0 * inv;
            float t = e03_2 * inv;
            float u = e02_3 * inv;
            dist = FaceDistSq(p[0], s, p[2], t, p[3], u);
            if (dist < best) {
                swaps = 1;
                count = 3;
                best = dist;
                coeff[0] = s;
                coeff[2] = t;
                coeff[1] = u;
                pair[0][0] = 1;
                pair[0][1] = 3;
            }
        }

        // face 123
        float e123_0 = m103 * e12_3 + (b0 * e23_1 + m102 * e13_2);
        if (e23_1 > 0.0f && e13_2 > 0.0f && e12_3 > 0.0f) {
            float inv = 1.0f / (e12_3 + (e23_1 + e13_2));
            if (e123_0 <= EPS) {
                fn_1_27CDD8(state, p, 0, 3);
                bary[1] = e23_1 * inv;
                bary[2] = e13_2 * inv;
                bary[0] = e12_3 * inv;
                state->n = 3;
                return 1;
            }
            float s = e23_1 * inv;
            float t = e13_2 * inv;
            float u = e12_3 * inv;
            dist = FaceDistSq(p[1], s, p[2], t, p[3], u);
            if (dist < best) {
                count = 3;
                coeff[1] = s;
                swaps = 1;
                coeff[2] = t;
                coeff[0] = u;
                pair[0][0] = 0;
                pair[0][1] = 3;
            }
        }

        // the origin is inside the tetrahedron when it sees all four faces alike
        Vec4 n0, n1, n2, n3;
        fn_1_27CC9C(&n0, &p[0], &p[1], &p[2]);
        fn_1_27CC9C(&n1, &p[0], &p[2], &p[3]);
        fn_1_27CC9C(&n2, &p[0], &p[3], &p[1]);
        fn_1_27CC9C(&n3, &p[1], &p[3], &p[2]);
        int side0 = Dot(n0, p[0]) > 0.0f;
        int side2 = Dot(n2, p[0]) > 0.0f;
        int side3 = Dot(n3, p[2]) > 0.0f;
        int side1 = Dot(n1, p[0]) > 0.0f;
        if (side0 == side1 && side0 == side2 && side0 == side3) {
            return 0;
        }

        for (i = 0; i < count; i++) {
            bary[i] = coeff[i];
        }
        for (i = 0; i < swaps; i++) {
            fn_1_27CDD8(state, p, pair[i][0], pair[i][1]);
        }
        state->n = count;
        return 1;
    }
    }
    return 0;

swap01:
    fn_1_27CDD8(state, p, 0, 1);
    return 1;
swap02:
    fn_1_27CDD8(state, p, 0, 2);
    return 1;
swap12:
    fn_1_27CDD8(state, p, 1, 2);
    return 1;
}
