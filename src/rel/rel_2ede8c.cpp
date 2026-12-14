// REL unit .text 0x2EDE8C..0x2F044C (tu_2ede8c), .ctors 0x950..0x954.
//
// A minimum-enclosing-ball / circumsphere family over 3D points:
//  - fn_1_2EF280 tries the four circumspheres of a point quadruple and keeps
//    the smallest one that encloses the fourth point;
//  - fn_1_2EF010 / fn_1_2EF0E0 / fn_1_2EF1A8 walk a point array with 2, 1 and
//    0 fixed boundary points and recurse;
//  - fn_1_2EFC20 is the 3-point circumcircle in the plane of the triangle,
//    fn_1_2F0134 its circumcenter, fn_1_2EF500 a 4-point helper;
//  - fn_1_2EDE8C / fn_1_2EE878 are the drivers that build the point array;
//  - fn_1_2F03EC is the TU's static initializer (.ctors).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern f32 __float_nan;
extern char lbl_1_bss_68AF8[];
extern char lbl_1_bss_68B90[];
extern char lbl_1_bss_68C50[];
extern s32 lbl_1_data_39280;

struct Tri {
    u16 a;
    u16 b;
    u16 c;
};

extern "C" {
void srand(u32 seed);
void* fn_1_236CD0(s32 size, s32 align);
void fn_1_236D24(void* ptr);
void* fn_800071D4(void* dst, void* a, void* b, s32 elemSize, s32 count);
void fn_1_2493F0();

void fn_1_2F03EC(void);
void fn_1_2EF280(f32* p0, f32* p1, f32* p2, f32* p3, f32* center,
                 f32* radius);
void fn_1_2EF010(s32 n, f32** points, f32* p, f32* q, f32* radius);
void fn_1_2EF0E0(s32 n, f32** points, f32* child, f32* p, f32* q,
                 f32* radius);
void fn_1_2EF1A8(s32 n, f32** points, f32* newChild, f32* child, f32* p,
                 f32* q, f32* radius);
void fn_1_2EF500(f32* p0, f32* p1, f32* p2, f32* p3, f32* center,
                 f32* radius);
void fn_1_2EFC20(f32* p0, f32* p1, f32* p2, f32* center, f32* radius);
void fn_1_2F0134(f32* p0, f32* p1, f32* p2, f32* center, f32* radius);
void fn_1_2EDE8C(char* verts, Tri* tris, s32 ntri, f32* accum, f32* center,
                 u8 jitter);
s32 fn_1_2EE878(f32* points, s32 n, f32* center, f32* radius, f32 w);
}

#pragma force_active on

// The TU's static initializer: the float limits and the random seed state.
extern "C" void fn_1_2F03EC(void) {
    *(f32*)(lbl_1_bss_68AF8 + 0x0) = __float_epsilon;
    *(f32*)(lbl_1_bss_68AF8 + 0x4) = __float_max;
    *(f32*)(lbl_1_bss_68AF8 + 0x8) = __float_min;
    srand(0x16F);
    *(s32*)(lbl_1_bss_68AF8 + 0x38) = 1;
}

struct InitCall {
    InitCall() { fn_1_2F03EC(); }
};
static InitCall sInitCall;

static inline f32 sq(f32 v) { return v * v; }

extern "C" void fn_1_2EF280(f32* p0, f32* p1, f32* p2, f32* p3, f32* center,
                           f32* radius) {
    f32 c[4];
    f32 r[4];
    fn_1_2EF500(p0, p1, p2, p3, center, radius);

    fn_1_2EFC20(p0, p1, p2, c, r);
    if (sq(p3[1] - c[1]) + sq(p3[0] - c[0]) + sq(p3[2] - c[2]) <= sq(r[0]) &&
        r[0] < radius[0]) {
        center[0] = c[0];
        center[1] = c[1];
        center[2] = c[2];
        center[3] = c[3];
        radius[0] = r[0];
    }
    fn_1_2EFC20(p0, p1, p3, c, r);
    if (sq(p2[1] - c[1]) + sq(p2[0] - c[0]) + sq(p2[2] - c[2]) <= sq(r[0]) &&
        r[0] < radius[0]) {
        center[0] = c[0];
        center[1] = c[1];
        center[2] = c[2];
        center[3] = c[3];
        radius[0] = r[0];
    }
    fn_1_2EFC20(p0, p2, p3, c, r);
    if (sq(p1[1] - c[1]) + sq(p1[0] - c[0]) + sq(p1[2] - c[2]) <= sq(r[0]) &&
        r[0] < radius[0]) {
        center[0] = c[0];
        center[1] = c[1];
        center[2] = c[2];
        center[3] = c[3];
        radius[0] = r[0];
    }
    fn_1_2EFC20(p1, p2, p3, c, r);
    if (sq(p0[1] - c[1]) + sq(p0[0] - c[0]) + sq(p0[2] - c[2]) <= sq(r[0]) &&
        r[0] < radius[0]) {
        center[0] = c[0];
        center[1] = c[1];
        center[2] = c[2];
        center[3] = c[3];
        radius[0] = r[0];
    }
}

extern "C" void fn_1_2EF010(s32 n, f32** points, f32* p, f32* q,
                            f32* radius) {
    fn_1_2EF280(points[0], points[1], points[2], p, q, radius);
    for (s32 i = 3; i < n; i++) {
        f32* pt = points[i];
        if (sq(pt[1] - q[1]) + sq(pt[0] - q[0]) + sq(pt[2] - q[2]) <=
            sq(radius[0])) {
            fn_1_2EF0E0(i, points, pt, p, q, radius);
        }
    }
}

extern "C" void fn_1_2EF0E0(s32 n, f32** points, f32* child, f32* p, f32* q,
                            f32* radius) {
    fn_1_2EF280(points[0], points[1], child, p, q, radius);
    for (s32 i = 2; i < n; i++) {
        f32* pt = points[i];
        if (sq(pt[1] - q[1]) + sq(pt[0] - q[0]) + sq(pt[2] - q[2]) <=
            sq(radius[0])) {
            fn_1_2EF1A8(i, points, pt, child, p, q, radius);
        }
    }
}

extern "C" void fn_1_2EF1A8(s32 n, f32** points, f32* newChild, f32* child,
                            f32* p, f32* q, f32* radius) {
    fn_1_2EF280(points[0], newChild, child, p, q, radius);
    for (s32 i = 1; i < n; i++) {
        f32* pt = points[i];
        if (sq(pt[1] - q[1]) + sq(pt[0] - q[0]) + sq(pt[2] - q[2]) <=
            sq(radius[0])) {
            fn_1_2EF280(pt, newChild, child, p, q, radius);
        }
    }
}

extern f32 lbl_1_bss_68AFC;

static inline f32 sqrt_impl(f32 x) {
    if (x > 0.0f) {
        f32 r0 = __frsqrte(x);
        f32 r1 = (f32)(0.5 * r0 * -(((f64)x * (r0 * r0)) - 3.0));
        f32 r2 = (f32)(0.5 * r1 * -(((f64)x * (r1 * r1)) - 3.0));
        return (f32)((f64)x * (0.5 * r2 * -(((f64)x * (r2 * r2)) - 3.0)));
    }
    if (x < 0.0f) {
        return __float_nan;
    }
    if (x != x) {
        return __float_nan;
    }
    return x;
}

// Circumcenter and radius of the triangle p0,p1,p2 (radius = |center - p2|
// in the triangle plane). Falls back to the global epsilon when degenerate.
extern "C" void fn_1_2F0134(f32* p0, f32* p1, f32* p2, f32* center,
                            f32* radius) {
    f32 ux = p0[0] - p2[0];
    f32 uy = p0[1] - p2[1];
    f32 uz = p0[2] - p2[2];
    f32 vx = p1[0] - p2[0];
    f32 vy = p1[1] - p2[1];
    f32 vz = p1[2] - p2[2];
    f32 uu = uz * uz + (ux * ux + uy * uy);
    f32 uv = uz * vz + (ux * vx + uy * vy);
    f32 vv = vz * vz + (vx * vx + vy * vy);
    f32 den = uu * vv - uv * uv;
    if (__fabs(den) > 0.0001f) {
        f32 s = 0.5f / den;
        f32 b = s * uu * (vv - uv);
        f32 a = s * vv * (uu - uv);
        f32 wx = a * ux + b * vx;
        f32 wy = a * uy + b * vy;
        f32 wz = a * uz + b * vz;
        f32 c = (1.0f - a) - b;
        center[0] = c * p2[0] + (a * p0[0] + b * p1[0]);
        center[1] = c * p2[1] + (a * p0[1] + b * p1[1]);
        center[2] = c * p2[2] + (a * p0[2] + b * p1[2]);
        *radius = sqrt_impl(wz * wz + (wx * wx + wy * wy));
        return;
    }
    center[0] = lbl_1_bss_68AFC;
    center[1] = lbl_1_bss_68AFC;
    center[2] = lbl_1_bss_68AFC;
    *radius = lbl_1_bss_68AFC;
}

// The sphere with diameter a-b, kept when it is smaller than *radius and c is
// inside. The fourth center component is dead in retail (an uninitialised
// stack slot is stored); it is written as 0 here.
static void check_pair(f32* a, f32* b, f32* c, f32* center, f32* radius) {
    f32 mx = 0.5f * (a[0] + b[0]);
    f32 my = 0.5f * (a[1] + b[1]);
    f32 mz = 0.5f * (a[2] + b[2]);
    f32 dx = b[0] - a[0];
    f32 dy = b[1] - a[1];
    f32 dz = b[2] - a[2];
    f32 d = 0.5f * sqrt_impl(dz * dz + (dx * dx + dy * dy));
    if ((c[2] - mz) * (c[2] - mz) + ((c[0] - mx) * (c[0] - mx) +
                                      (c[1] - my) * (c[1] - my)) <= d * d &&
        d < *radius) {
        center[0] = mx;
        center[1] = my;
        center[2] = mz;
        center[3] = 0.0f;
        *radius = d;
    }
}

// Smallest enclosing sphere of three points: the circumcircle first, then the
// three diameter spheres.
extern "C" void fn_1_2EFC20(f32* p0, f32* p1, f32* p2, f32* center,
                            f32* radius) {
    fn_1_2F0134(p0, p1, p2, center, radius);
    check_pair(p0, p1, p2, center, radius);
    check_pair(p0, p2, p1, center, radius);
    check_pair(p1, p2, p0, center, radius);
}

// Circumsphere of four points, or (when they are nearly coplanar) their
// centroid with the largest point distance as radius. The fourth center
// component is dead in retail (an uninitialised stack slot); it is 0 here.
extern "C" void fn_1_2EF500(f32* p0, f32* p1, f32* p2, f32* p3, f32* center,
                            f32* radius) {
    f32 u1[3], u2[3], u3[3];
    for (s32 i = 0; i < 3; i++) {
        u1[i] = p1[i] - p0[i];
        u2[i] = p2[i] - p0[i];
        u3[i] = p3[i] - p0[i];
    }
    f32 a = 0.5f * (u1[2] * u1[2] + (u1[0] * u1[0] + u1[1] * u1[1]));
    f32 b = 0.5f * (u2[2] * u2[2] + (u2[0] * u2[0] + u2[1] * u2[1]));
    f32 c = 0.5f * (u3[2] * u3[2] + (u3[0] * u3[0] + u3[1] * u3[1]));
    f32 det = u1[0] * (u2[1] * u3[2] - u2[2] * u3[1]) +
              u1[1] * (u2[2] * u3[0] - u2[0] * u3[2]) +
              u1[2] * (u2[0] * u3[1] - u2[1] * u3[0]);
    if (__fabs(det) > 0.0001f) {
        f32 inv = 1.0f / det;
        f32 x = inv * (a * (u2[1] * u3[2] - u2[2] * u3[1]) +
                       b * (u3[1] * u1[2] - u3[2] * u1[1]) +
                       c * (u1[1] * u2[2] - u1[2] * u2[1]));
        f32 y = inv * (a * (u2[2] * u3[0] - u2[0] * u3[2]) +
                       b * (u3[2] * u1[0] - u3[0] * u1[2]) +
                       c * (u1[2] * u2[0] - u1[0] * u2[2]));
        f32 z = inv * (a * (u2[0] * u3[1] - u2[1] * u3[0]) +
                       b * (u3[0] * u1[1] - u3[1] * u1[0]) +
                       c * (u1[0] * u2[1] - u1[1] * u2[0]));
        center[0] = p0[0] + x;
        center[1] = p0[1] + y;
        center[2] = p0[2] + z;
        *radius = sqrt_impl(z * z + (x * x + y * y));
        return;
    }
    center[0] = 0.25f * (p0[0] + p1[0] + p2[0] + p3[0]);
    center[1] = 0.25f * (p0[1] + p1[1] + p2[1] + p3[1]);
    center[2] = 0.25f * (p0[2] + p1[2] + p2[2] + p3[2]);
    center[3] = 0.0f;
    *radius = 0.0f;
    f32* pts[4] = {p0, p1, p2, p3};
    for (s32 i = 0; i < 4; i++) {
        f32 dx = pts[i][0] - center[0];
        f32 dy = pts[i][1] - center[1];
        f32 dz = pts[i][2] - center[2];
        f32 d = sqrt_impl(dz * dz + (dx * dx + dy * dy));
        if (d > *radius) {
            *radius = d;
        }
    }
}

extern "C" {
void fn_1_2F1150(f32* matrix);
}

// Mass properties of a triangle mesh: area-weighted centroid in center[0..2],
// inertia-like 3x3 in accum (row stride 4 floats), initialized from the float
// globals at 0x68B90/0x68C50. jitter perturbs one edge with the LCG below.
extern "C" void fn_1_2EDE8C(char* verts, Tri* tris, s32 ntri, f32* accum,
                            f32* center, u8 jitter) {
    u32 rnd = 0x12E4CD;
    f32 sx = *(f32*)(lbl_1_bss_68C50 + 0x0);
    f32 sy = *(f32*)(lbl_1_bss_68C50 + 0x4);
    f32 sz = *(f32*)(lbl_1_bss_68C50 + 0x8);
    f32 sw = *(f32*)(lbl_1_bss_68C50 + 0xC);
    f32 area = 0.0f;
    f32* centroids = (f32*)fn_800071D4(
        (char*)fn_1_236CD0(ntri * 0x10 + 0x10, 0xF), (void*)fn_1_2493F0,
        (void*)0, 0x10, ntri);
    for (s32 k = 0; k < 0x30 / 4; k++) {
        accum[k] = *(f32*)(lbl_1_bss_68B90 + k * 4);
    }
    f32* centroid = centroids;
    for (s32 t = 0; t < ntri; t++) {
        f32* A = (f32*)(verts + tris[t].a * 0x10);
        f32* B = (f32*)(verts + tris[t].b * 0x10);
        f32* C = (f32*)(verts + tris[t].c * 0x10);
        f32 abx = A[0] - B[0];
        f32 aby = A[1] - B[1];
        f32 abz = A[2] - B[2];
        f32 acx = A[0] - C[0];
        f32 acy = A[1] - C[1];
        f32 acz = A[2] - C[2];
        if (jitter != 0) {
            u32 r1 = rnd * 0x19660D + 0x3C6EF35F;
            u32 r2 = r1 * 0x19660D + 0x3C6EF35F;
            abz += 0.01f * (0.00003051851f * (f32)(r1 & 0x7FFF));
            aby += 0.01f * (0.00003051851f * (f32)(r2 & 0x7FFF));
            rnd = r2 * 0x19660D + 0x3C6EF35F;
            abx += 0.01f * (0.00003051851f * (f32)(rnd & 0x7FFF));
        }
        f32 cx = aby * acz - abz * acy;
        f32 cy = abz * acx - abx * acz;
        f32 cz = abx * acy - aby * acx;
        f32 half = 0.5f * sqrt_impl(cz * cz + (cx * cx + cy * cy));
        if (half > 0.0f) {
            f32 gx = (A[0] + B[0] + C[0]) * 0.33333334f;
            f32 gy = (A[1] + B[1] + C[1]) * 0.33333334f;
            f32 gz = (A[2] + B[2] + C[2]) * 0.33333334f;
            area += half;
            centroid[0] = gx;
            centroid[1] = gy;
            centroid[2] = gz;
            centroid[3] = 0.0f;
            sx += half * gx;
            sy += half * gy;
            sz += half * gz;
            for (s32 i = 0; i < 3; i++) {
                accum[i] += half * (C[i] * C[0] + (B[i] * B[0] +
                            (9.0f * centroid[i] * gx + A[i] * A[0])));
                accum[i + 4] += half * (C[i] * C[1] + (B[i] * B[1] +
                            (9.0f * centroid[i] * gy + A[i] * A[1])));
                accum[i + 8] += half * (C[i] * C[2] + (B[i] * B[2] +
                            (9.0f * centroid[i] * gz + A[i] * A[2])));
            }
        } else {
            f32 gx = (A[0] + B[0] + C[0]) * 0.33333334f;
            f32 gy = (A[1] + B[1] + C[1]) * 0.33333334f;
            f32 gz = (A[2] + B[2] + C[2]) * 0.33333334f;
            centroid[0] = gx;
            centroid[1] = gy;
            centroid[2] = gz;
            centroid[3] = 0.0f;
            for (s32 i = 0; i < 3; i++) {
                accum[i] += C[i] * C[0] + (A[i] * A[0] + B[i] * B[0]);
                accum[i + 4] += C[i] * C[1] + (A[i] * A[1] + B[i] * B[1]);
                accum[i + 8] += C[i] * C[2] + (A[i] * A[2] + B[i] * B[2]);
            }
        }
        centroid += 4;
    }
    if (area == 0.0f) {
        center[0] = 0.0f;
        center[1] = 0.0f;
        center[2] = 0.0f;
        fn_1_2F1150(accum);
    } else {
        f32 inv = 1.0f / area;
        f32 c0 = sx * inv;
        f32 c1 = sy * inv;
        f32 c2 = sz * inv;
        for (s32 i = 0; i < 3; i++) {
            for (s32 j = 0; j < 3; j++) {
                f32 c = (i == 0 ? c0 : (i == 1 ? c1 : c2));
                f32 d = (j == 0 ? c0 : (j == 1 ? c1 : c2));
                accum[i + 4 * j] = -(area * (c * d) - accum[i + 4 * j] / 12.0f);
            }
        }
        center[0] = c0;
        center[1] = c1;
        center[2] = c2;
        center[3] = sw;
    }
    if (centroids != 0) {
        fn_1_236D24((char*)centroids - 0x10);
    }
}

// Smallest enclosing sphere of n points through the recursive helpers, then
// the tighter of that sphere and the bounding-box sphere. Returns 0 when the
// bounding-box sphere won, 1 otherwise.
extern "C" s32 fn_1_2EE878(f32* points, s32 n, f32* center, f32* radius,
                           f32 w) {
    if (n == 0) {
        center[0] = *(f32*)(lbl_1_bss_68C50 + 0x0);
        center[1] = *(f32*)(lbl_1_bss_68C50 + 0x4);
        center[2] = *(f32*)(lbl_1_bss_68C50 + 0x8);
        center[3] = *(f32*)(lbl_1_bss_68C50 + 0xC);
        *radius = 0.0f;
        return 1;
    }
    u32 rnd = 0x39E43;
    if (n >= 4) {
        f32** ptrs = (f32**)fn_1_236CD0(n * 4, 0x12);
        for (s32 i = 0; i < n; i++) {
            ptrs[i] = points + i * 4;
        }
        if (lbl_1_data_39280 != 0) {
            for (s32 i = n - 1; i > 0; i--) {
                rnd = rnd * 0x19660D + 0x3C6EF35F;
                s32 j = (s32)((rnd & 0x7FFF) % (u32)(i + 1));
                if (j != i) {
                    f32* tmp = ptrs[i];
                    ptrs[i] = ptrs[j];
                    ptrs[j] = tmp;
                }
            }
        }
        fn_1_2EF280(ptrs[0], ptrs[1], ptrs[2], ptrs[3], center, radius);
        for (s32 i = 4; i < n; i++) {
            f32* pt = ptrs[i];
            if (sq(pt[1] - center[1]) + sq(pt[0] - center[0]) +
                    sq(pt[2] - center[2]) <= sq(radius[0])) {
                fn_1_2EF010(i, ptrs, pt, center, radius);
            }
        }
        fn_1_236D24(ptrs);
    } else if (n == 3) {
        fn_1_2EFC20(points, points + 4, points + 8, center, radius);
    } else if (n == 2) {
        center[0] = 0.5f * (points[0] + points[4]);
        center[1] = 0.5f * (points[1] + points[5]);
        center[2] = 0.5f * (points[2] + points[6]);
        center[3] = w;
        f32 dx = points[4] - points[0];
        f32 dy = points[5] - points[1];
        f32 dz = points[6] - points[2];
        *radius = 0.5f * sqrt_impl(dz * dz + (dx * dx + dy * dy));
    } else {
        center[0] = points[0];
        center[1] = points[1];
        center[2] = points[2];
        center[3] = points[3];
        *radius = 0.0f;
    }

    f32 minx = lbl_1_bss_68AFC, miny = lbl_1_bss_68AFC, minz = lbl_1_bss_68AFC;
    f32 maxx = -lbl_1_bss_68AFC, maxy = -lbl_1_bss_68AFC,
        maxz = -lbl_1_bss_68AFC;
    f32 maxd2 = -1.0f;
    f32* p = points;
    for (s32 i = 0; i < n; i++) {
        if (p[0] < minx) minx = p[0];
        if (p[1] < miny) miny = p[1];
        if (p[2] < minz) minz = p[2];
        if (p[0] > maxx) maxx = p[0];
        if (p[1] > maxy) maxy = p[1];
        if (p[2] > maxz) maxz = p[2];
        f32 dx = p[0] - center[0];
        f32 dy = p[1] - center[1];
        f32 dz = p[2] - center[2];
        f32 d2 = dz * dz + (dx * dx + dy * dy);
        if (d2 > maxd2) maxd2 = d2;
        p += 4;
    }
    *radius = sqrt_impl(maxd2);
    f32 bx = 0.5f * (minx + maxx);
    f32 by = 0.5f * (miny + maxy);
    f32 bz = 0.5f * (minz + maxz);
    f32 maxd2b = -1.0f;
    p = points;
    for (s32 i = 0; i < n; i++) {
        f32 dx = p[0] - bx;
        f32 dy = p[1] - by;
        f32 dz = p[2] - bz;
        f32 d2 = dz * dz + (dx * dx + dy * dy);
        if (d2 > maxd2b) maxd2b = d2;
        p += 4;
    }
    f32 r2 = sqrt_impl(maxd2b);
    if (r2 < *radius) {
        *radius = r2;
        center[0] = bx;
        center[1] = by;
        center[2] = bz;
        return 0;
    }
    return 1;
}
