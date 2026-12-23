// REL unit .text 0x286F28..0x287B84 (carved from auto/tu_285868): closest point
// on a triangle (three hkVector4-strided vertices at +0x0, +0x10, +0x20) to a
// point P. Writes the closest point to out (x, y, z; out[3] is kept as it was
// unless the interior branch runs) and a region code to *flags. Returns the
// distance. Edge tests run V0V1, V1V2, V2V0; an edge hit whose opposite-vertex
// test is negative returns at once.
//
// shortcut: retail stores an unset f0 into out[3] on the interior branch; we
// leave out[3] alone. Class names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

extern "C" {
float fn_1_286F28(float* p, float* tri, float* out, unsigned char* flags);
}

namespace {

struct Search {
    float d2;    // best squared distance so far
    float q[3];  // best closest point
    float w;     // out[3] saved with the best point
    int hit;     // some edge or the plane was a candidate
};

// Parameter of the projection of p on a + t*d, clamped to [0, 1]; r is -1, 0 or 1.
float edge_t(const float* a, const float* d, const float* p, int* r) {
    float dd = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    *r = 0;
    if (dd == 0.0f)
        return 0.0f;
    float t = -(d[0] * (a[0] - p[0]) + d[1] * (a[1] - p[1]) + d[2] * (a[2] - p[2])) / dd;
    if (t < 0.0f) {
        *r = -1;
        return 0.0f;
    }
    if (t > 1.0f) {
        *r = 1;
        return 1.0f;
    }
    return t;
}

// One edge a -> a + d with opposite vertex opp. codes[] holds the flag for
// r = -1, 0, 1. Returns true when the search ends here with *ret set.
bool edge_step(const float* a, const float* d, const float* opp, const float* p, float* out,
               Search& s, const unsigned char* codes, unsigned char* flags, float* ret) {
    int r;
    float t = edge_t(a, d, p, &r);
    float q[3];
    for (int k = 0; k < 3; k++) {
        q[k] = a[k] + t * d[k];
        out[k] = q[k];
    }
    float dx = q[0] - p[0], dy = q[1] - p[1], dz = q[2] - p[2];
    float D = dx * dx + (dy * dy + dz * dz);
    if (D >= s.d2)
        return false;
    s.d2 = D;
    for (int k = 0; k < 3; k++)
        s.q[k] = q[k];
    s.w = out[3];
    float rr = -((opp[0] - q[0]) * dx + (opp[1] - q[1]) * dy + (opp[2] - q[2]) * dz);
    if (rr < 0.0f) {
        *flags = codes[r + 1];
        *ret = sqrtf(D);
        return true;
    }
    if (rr < D)
        s.hit = 1;
    return false;
}

// (n x e) . (p - a): the side of p with respect to the edge a + s*e, seen from n.
float side(const float* n, const float* e, const float* p, const float* a) {
    return (n[1] * e[2] - n[2] * e[1]) * (p[0] - a[0]) + (n[2] * e[0] - n[0] * e[2]) * (p[1] - a[1]) +
           (n[0] * e[1] - n[1] * e[0]) * (p[2] - a[2]);
}

}  // namespace

float fn_1_286F28(float* p, float* tri, float* out, unsigned char* flags) {
    const float* v0 = tri;
    const float* v1 = tri + 4;
    const float* v2 = tri + 8;
    float d1[3], e2[3], e3[3];
    for (int k = 0; k < 3; k++) {
        d1[k] = v1[k] - v0[k];
        e2[k] = v2[k] - v1[k];
        e3[k] = v0[k] - v2[k];
    }

    float w0x = p[0] - v0[0], w0y = p[1] - v0[1], w0z = p[2] - v0[2];
    Search s;
    s.d2 = 100.0f + (w0z * w0z + (w0x * w0x + w0y * w0y));
    s.q[0] = s.q[1] = s.q[2] = 0.0f;
    s.w = 0.0f;
    s.hit = 0;

    float ret;
    static const unsigned char c01[3] = {0, 0x11, 4};
    static const unsigned char c12[3] = {4, 0x25, 8};
    static const unsigned char c20[3] = {8, 9, 0};
    if (edge_step(v0, d1, v2, p, out, s, c01, flags, &ret))
        return ret;
    if (edge_step(v1, e2, v0, p, out, s, c12, flags, &ret))
        return ret;
    if (edge_step(v2, e3, v1, p, out, s, c20, flags, &ret))
        return ret;

    // Plane of the triangle: n = d1 x e2.
    float n[3] = {d1[1] * e2[2] - d1[2] * e2[1], d1[2] * e2[0] - d1[0] * e2[2], d1[0] * e2[1] - d1[1] * e2[0]};
    float nn = n[2] * n[2] + (n[0] * n[0] + n[1] * n[1]);
    if (nn > 1e-10f) {
        s.hit = 1;
        float dv0[3] = {v0[0] - p[0], v0[1] - p[1], v0[2] - p[2]};
        float sd = n[2] * dv0[2] + (n[0] * dv0[0] + n[1] * dv0[1]);
        float inv = 1.0f / nn;
        float qp[3];
        for (int k = 0; k < 3; k++)
            qp[k] = p[k] + inv * (sd * n[k]);
        if (side(n, d1, p, v0) > 0.0f && side(n, e2, p, v1) > 0.0f && side(n, e3, p, v2) > 0.0f) {
            for (int k = 0; k < 3; k++)
                out[k] = qp[k];
            *flags = (unsigned char)((*flags & 0xFC) | 2);
            float dx = out[0] - p[0], dy = out[1] - p[1], dz = out[2] - p[2];
            return sqrtf(dx * dx + (dy * dy + dz * dz));
        }
    }

    if (s.hit) {
        for (int k = 0; k < 3; k++)
            out[k] = s.q[k];
        out[3] = s.w;
        float dx = out[0] - p[0], dy = out[1] - p[1], dz = out[2] - p[2];
        return sqrtf(dx * dx + (dy * dy + dz * dz));
    }
    return 0.0f;
}
