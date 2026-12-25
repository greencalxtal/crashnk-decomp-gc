// REL unit .text 0x285868..0x286F28: distance between two triangles (Havok
// copy of PQP's TriDist). a and b are three 4-float vertices each; pa and pb
// receive the closest points. Returns the distance, 0 when they overlap.
//
// shortcut: in the face cases retail stores an unset stack word into the w lane
// of the projected point; we leave that lane alone.

typedef float f32;
typedef double f64;

extern float __float_nan;

static inline f32 distanceFromSquared(f32 x) {
    if (x > 0.0f) {
        f64 y = __frsqrte((f64)x);
        y = 0.5 * y * (3.0 - (f64)x * (y * y));
        y = 0.5 * y * (3.0 - (f64)x * (y * y));
        y = 0.5 * y * (3.0 - (f64)x * (y * y));
        return (f32)((f64)x * y);
    }
    if (!(x >= 0.0f)) {
        return __float_nan;
    }
    return x;
}

static inline f32 clamp01(f32 v) {
    if (v < 0.0f) {
        return 0.0f;
    }
    if (v > 1.0f) {
        return 1.0f;
    }
    return v;
}

static inline f32 dot(const f32* u, const f32* v) {
    return u[0] * v[0] + u[1] * v[1] + u[2] * v[2];
}

static inline void sub(f32* out, const f32* u, const f32* v) {
    out[0] = u[0] - v[0];
    out[1] = u[1] - v[1];
    out[2] = u[2] - v[2];
}

static inline void cross(f32* out, const f32* u, const f32* v) {
    out[0] = u[1] * v[2] - u[2] * v[1];
    out[1] = u[2] * v[0] - u[0] * v[2];
    out[2] = u[0] * v[1] - u[1] * v[0];
}

static inline void copy4(f32* out, const f32* v) {
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    out[3] = v[3];
}

// The vertex of the other triangle that projects onto this face from one side
// and is nearest to its plane, or 3 when the triangle straddles the plane.
static inline int nearestSide(const f32* d) {
    int point = 3;
    if (d[0] < 0.0f && d[1] < 0.0f && d[2] < 0.0f) {
        point = d[0] > d[1] ? 0 : 1;
        if (d[2] > d[point]) {
            point = 2;
        }
    } else if (d[0] > 0.0f && d[1] > 0.0f && d[2] > 0.0f) {
        point = d[0] < d[1] ? 0 : 1;
        if (d[2] < d[point]) {
            point = 2;
        }
    }
    return point;
}

// Is q above every edge of the triangle (vertices tri, edges e, normal n)?
static inline int insideFace(const f32* q, const f32 (*tri)[4],
                             const f32 (*e)[3], const f32* n) {
    for (int k = 0; k < 3; k++) {
        f32 z[3];
        f32 r[3];
        cross(z, n, e[k]);
        sub(r, q, tri[k]);
        if (!(dot(r, z) > 0.0f)) {
            return 0;
        }
    }
    return 1;
}

extern "C" f32 fn_1_285868(void* a_, void* b_, void* pa_, void* pb_) {
    const f32(*a)[4] = (const f32(*)[4])a_;
    const f32(*b)[4] = (const f32(*)[4])b_;
    f32* pa = (f32*)pa_;
    f32* pb = (f32*)pb_;
    f32 ea[3][3];
    f32 eb[3][3];
    f32 v[3];
    f32 minP[4];
    f32 minQ[4];
    int shownDisjoint = 0;

    for (int i = 0; i < 3; i++) {
        sub(ea[i], a[(i + 1) % 3], a[i]);
        sub(eb[i], b[(i + 1) % 3], b[i]);
    }
    sub(v, a[0], b[0]);
    f32 mindd = 100.0f + dot(v, v);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            const f32* p = a[i];
            const f32* q = b[j];
            const f32* u = ea[i];
            const f32* w = eb[j];
            f32 r[3];
            sub(r, q, p);
            f32 uu = dot(u, u);
            f32 ww = dot(w, w);
            f32 uw = dot(u, w);
            f32 ur = dot(u, r);
            f32 wr = dot(w, r);
            f32 denom = uu * ww - uw * uw;
            f32 s = 0.0f;
            if (denom != 0.0f) {
                s = clamp01((ur * ww - wr * uw) / denom);
            }
            f32 t = 0.0f;
            int redo = 0;
            if (ww != 0.0f) {
                t = (s * uw - wr) / ww;
                if (t < 0.0f) {
                    t = 0.0f;
                    redo = 1;
                } else if (t > 1.0f) {
                    t = 1.0f;
                    redo = 1;
                }
            } else {
                redo = 1;
            }
            if (redo) {
                s = 0.0f;
                if (uu != 0.0f) {
                    s = clamp01((t * uw + ur) / uu);
                }
            }
            for (int k = 0; k < 3; k++) {
                pa[k] = s * u[k] + p[k];
            }
            for (int k = 0; k < 3; k++) {
                pb[k] = t * w[k] + q[k];
            }
            sub(v, pb, pa);
            f32 dd = dot(v, v);
            if (dd < mindd) {
                copy4(minP, pa);
                copy4(minQ, pb);
                mindd = dd;
                f32 other[3];
                sub(other, a[(i + 2) % 3], pa);
                f32 da = dot(other, v);
                sub(other, b[(j + 2) % 3], pb);
                f32 db = -dot(other, v);
                if (da <= 0.0f && db <= 0.0f) {
                    return distanceFromSquared(dd);
                }
                if (da <= 0.0f) {
                    if (db < dd) {
                        shownDisjoint = 1;
                    }
                } else if (db <= 0.0f) {
                    if (da < dd) {
                        shownDisjoint = 1;
                    }
                } else if (da + db < dd) {
                    shownDisjoint = 1;
                }
            }
        }
    }

    // A vertex of b over the face of a.
    f32 n[3];
    f32 d[3];
    cross(n, ea[0], ea[1]);
    f32 nn = dot(n, n);
    if (nn > 1e-10f) {
        for (int k = 0; k < 3; k++) {
            sub(v, a[0], b[k]);
            d[k] = dot(v, n);
        }
        int point = nearestSide(d);
        if (point != 3) {
            shownDisjoint = 1;
            if (insideFace(b[point], a, ea, n)) {
                copy4(pb, b[point]);
                f32 inv = 1.0f / nn;
                for (int k = 0; k < 3; k++) {
                    pa[k] = pb[k] + inv * (d[point] * n[k]);
                }
                sub(v, pa, pb);
                return distanceFromSquared(dot(v, v));
            }
        }
    }

    // A vertex of a over the face of b.
    cross(n, eb[0], eb[1]);
    nn = dot(n, n);
    if (nn > 1e-10f) {
        for (int k = 0; k < 3; k++) {
            sub(v, b[0], a[k]);
            d[k] = dot(v, n);
        }
        int point = nearestSide(d);
        if (point != 3) {
            shownDisjoint = 1;
            if (insideFace(a[point], b, eb, n)) {
                copy4(pa, a[point]);
                f32 inv = 1.0f / nn;
                for (int k = 0; k < 3; k++) {
                    pb[k] = pa[k] + inv * (d[point] * n[k]);
                }
                sub(v, pa, pb);
                return distanceFromSquared(dot(v, v));
            }
        }
    }

    if (shownDisjoint) {
        copy4(pa, minP);
        copy4(pb, minQ);
        sub(v, pa, pb);
        return distanceFromSquared(dot(v, v));
    }
    return 0.0f;
}
