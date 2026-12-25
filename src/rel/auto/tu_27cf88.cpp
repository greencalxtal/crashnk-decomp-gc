// main_rel unit .text 0x27CF88-0x27E8AC
// Havok GJK closest-points queries. Each builds a simplex of support points of
// A - B, reduces it with the solver fn_1_27B354 until the distance stops
// improving, and fills a contact record. They return the distance, or -1 when
// the shapes intersect.

#include "include/fake_tgmath.h"

typedef float f32;
typedef unsigned char u8;

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

// Support vertices of each simplex point, on A and on B.
struct SimplexState {
    f32* a[4];
    f32* b[4];
    int n;
};

struct Contact {
    f32 normal[4];
    f32 pointA[4];  // 0x10
    f32 localA[4];  // 0x20
    f32 localB[4];  // 0x30
    u8 valid;       // 0x40
    f32 dist;       // 0x44
};

extern "C" {
extern f32 lbl_1_bss_66BCC;    // initial "best distance"
extern f32 lbl_1_bss_68C50[4]; // zero vector

int fn_1_27B354(Vec4* p, SimplexState* state, float* bary);
void* fn_1_27F7F4(void* self, f32* dir, int idx);
void* fn_1_280C20(void* arg0, void* arg1, int idx);
void* fn_1_280B90(void** arg0, void* arg1);
void fn_1_280368(void* out, void* a, void* b);
void fn_1_28EE64(void* self);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
}

static inline void Transform(f32* out, void* obj, void* point) {
    fn_1_28EE64(obj);
    fn_1_2F1DAC(out, (char*)obj + 0x150, point);
}

static inline f32* Position(void* obj) {
    fn_1_28EE64(obj);
    return (f32*)((char*)obj + 0x174);
}

static inline f32 LengthSq(f32 x, f32 y, f32 z) {
    return z * z + (x * x + y * y);
}

// v = sum of bary[i] * p[i]
static inline void Combine(Vec4& v, const Vec4* p, const float* bary, int n) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    for (int i = n; i-- != 0;) {
        v.x = v.x + bary[i] * p[i].x;
        v.y = v.y + bary[i] * p[i].y;
        v.z = v.z + bary[i] * p[i].z;
    }
}

static inline void Sub3(Vec4& out, const f32* a, const f32* b) {
    out.x = a[0] - b[0];
    out.y = a[1] - b[1];
    out.z = a[2] - b[2];
}

// Writes distance, unit normal and the closest points in both shapes' vertex space.
static inline void FillContact(Contact* c, f32 dist, const Vec4& v, const float* bary,
                               const SimplexState* state) {
    c->dist = dist;
    c->normal[0] = v.x;
    c->normal[1] = v.y;
    c->normal[2] = v.z;
    c->normal[3] = v.w;

    f32 len = sqrtf(LengthSq(c->normal[0], c->normal[1], c->normal[2]));
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        c->normal[0] *= inv;
        c->normal[1] *= inv;
        c->normal[2] *= inv;
    }

    for (int k = 0; k < 4; k++) {
        c->localA[k] = lbl_1_bss_68C50[k];
    }
    for (int k = 0; k < 4; k++) {
        c->localB[k] = lbl_1_bss_68C50[k];
    }
    for (int i = state->n; i-- != 0;) {
        f32* a = state->a[i];
        c->localA[0] += bary[i] * a[0];
        c->localA[1] += bary[i] * a[1];
        c->localA[2] += bary[i] * a[2];
        f32* b = state->b[i];
        c->localB[0] += bary[i] * b[0];
        c->localB[1] += bary[i] * b[1];
        c->localB[2] += bary[i] * b[2];
    }
    c->valid = 1;
}

// pointA -= dist / 2 * normal
static inline void Midpoint(Contact* c) {
    f32 half = 0.5f * c->dist;
    c->pointA[0] -= half * c->normal[0];
    c->pointA[1] -= half * c->normal[1];
    c->pointA[2] -= half * c->normal[2];
}

// Support points are in the objects' local space. a/b point to the object pointers.
extern "C" f32 fn_1_27CF88(void** a, void** b, f32* out, void* cache) {
    SimplexState* state = (SimplexState*)cache;
    Contact* c = (Contact*)out;
    Vec4 w[4];
    Vec4 v;

    if (state->n == 0) {
        f32* pb = Position(*b);
        f32 bx = pb[0], by = pb[1], bz = pb[2];
        f32* pa = Position(*a);
        Vec4 dir, neg;
        dir.x = pa[0] - bx;
        dir.y = pa[1] - by;
        dir.z = pa[2] - bz;
        neg.x = -1.0f * dir.x;
        neg.y = -1.0f * dir.y;
        neg.z = -1.0f * dir.z;
        state->n = 1;
        state->a[0] = (f32*)fn_1_27F7F4(a, &neg.x, 0);
        state->b[0] = (f32*)fn_1_27F7F4(b, &dir.x, 0);
    }

    for (int i = state->n; i-- != 0;) {
        f32 pb[4];
        f32 pa[4];
        Transform(pb, *b, state->b[i]);
        Transform(pa, *a, state->a[i]);
        Sub3(w[i], pa, pb);
    }

    f32 best = lbl_1_bss_66BCC;
    f32 prev;
    float bary[4];
    for (;;) {
        bary[0] = bary[1] = bary[2] = bary[3] = 0.0f;
        if (!(u8)fn_1_27B354(w, state, bary)) {
            return -1.0f;
        }
        Combine(v, w, bary, state->n);
        prev = best;
        best = LengthSq(v.x, v.y, v.z);
        if (!(best < prev) || *(int*)&best == *(int*)&prev) {
            break;
        }
        if (best < 1e-10f) {
            return -1.0f;
        }

        Vec4 neg;
        neg.x = -1.0f * v.x;
        neg.y = -1.0f * v.y;
        neg.z = -1.0f * v.z;
        state->a[state->n] = (f32*)fn_1_27F7F4(a, &neg.x, state->n);
        state->b[state->n] = (f32*)fn_1_27F7F4(b, &v.x, state->n);
        f32 pb[4];
        f32 pa[4];
        Transform(pb, *b, state->b[state->n]);
        Transform(pa, *a, state->a[state->n]);
        Sub3(w[state->n], pa, pb);
        state->n = state->n + 1;
    }

    FillContact(c, sqrtf(prev), v, bary, state);
    f32 world[4];
    Transform(world, *a, c->localA);
    for (int k = 0; k < 4; k++) {
        c->pointA[k] = world[k];
    }
    Midpoint(c);
    return c->dist;
}

// Support points are already in world space.
extern "C" f32 fn_1_27D7DC(void** a, void** b, f32* out, void* cache) {
    SimplexState* state = (SimplexState*)cache;
    Contact* c = (Contact*)out;
    Vec4 w[4];
    Vec4 v;

    if (state->n == 0) {
        f32* pb = Position(*b);
        f32 bx = pb[0], by = pb[1], bz = pb[2];
        f32* pa = Position(*a);
        Vec4 dir, neg;
        dir.x = pa[0] - bx;
        dir.y = pa[1] - by;
        dir.z = pa[2] - bz;
        neg.x = -1.0f * dir.x;
        neg.y = -1.0f * dir.y;
        neg.z = -1.0f * dir.z;
        state->n = 1;
        state->a[0] = (f32*)fn_1_280C20(a, &neg.x, 0);
        state->b[0] = (f32*)fn_1_280C20(b, &dir.x, 0);
    }

    for (int i = state->n; i-- != 0;) {
        Sub3(w[i], state->a[i], state->b[i]);
    }

    f32 best = lbl_1_bss_66BCC;
    f32 prev;
    float bary[4];
    for (;;) {
        bary[0] = bary[1] = bary[2] = bary[3] = 0.0f;
        if (!(u8)fn_1_27B354(w, state, bary)) {
            return -1.0f;
        }
        Combine(v, w, bary, state->n);
        prev = best;
        best = sqrtf(LengthSq(v.x, v.y, v.z));
        if (!(best < prev) || *(int*)&best == *(int*)&prev) {
            break;
        }
        if (best < 0.00001f) {
            return -1.0f;
        }

        Vec4 neg;
        neg.x = -1.0f * v.x;
        neg.y = -1.0f * v.y;
        neg.z = -1.0f * v.z;
        int n = state->n;
        state->a[n] = (f32*)fn_1_280C20(a, &neg.x, n);
        state->b[state->n] = (f32*)fn_1_280C20(b, &v.x, state->n);
        n = state->n;
        Sub3(w[n], state->a[n], state->b[n]);

        // stop when the new point repeats one already in the simplex
        int i;
        for (i = state->n - 1; i >= 0; i--) {
            f32 dx = w[state->n].x - w[i].x;
            f32 dy = w[state->n].y - w[i].y;
            f32 dz = w[state->n].z - w[i].z;
            if (LengthSq(dx, dy, dz) < 0.000001f) {
                break;
            }
        }
        if (i >= 0) {
            break;
        }
        state->n = state->n + 1;
    }

    FillContact(c, prev, v, bary, state);
    for (int k = 0; k < 4; k++) {
        c->pointA[k] = c->localA[k];
    }
    Midpoint(c);
    return c->dist;
}

// B is a triangle of three world-space vertices; A is a transformed object.
extern "C" f32 fn_1_27E040(void** a, void** b, f32* out, void* cache) {
    SimplexState* state = (SimplexState*)cache;
    Contact* c = (Contact*)out;
    Vec4 w[4];
    Vec4 v;

    if (state->n == 0) {
        f32* tri = (f32*)*b;
        f32 sum[4];
        fn_1_280368(sum, tri, tri + 4);
        f32 cx = sum[0] + tri[8];
        f32 cy = 0.33333334f * (sum[1] + tri[9]);
        f32 cz = 0.33333334f * (sum[2] + tri[10]);
        f32* pa = Position(*a);
        Vec4 dir, neg;
        dir.x = pa[0] - 0.33333334f * cx;
        dir.y = pa[1] - cy;
        dir.z = pa[2] - cz;
        neg.x = -1.0f * dir.x;
        neg.y = -1.0f * dir.y;
        neg.z = -1.0f * dir.z;
        state->n = 1;
        state->a[0] = (f32*)fn_1_27F7F4(a, &neg.x, 0);
        state->b[0] = (f32*)fn_1_280B90(b, &dir.x);
    }

    for (int i = state->n; i-- != 0;) {
        f32* pb = state->b[i];
        f32 bx = pb[0], by = pb[1], bz = pb[2];
        f32 pa[4];
        Transform(pa, *a, state->a[i]);
        w[i].x = pa[0] - bx;
        w[i].y = pa[1] - by;
        w[i].z = pa[2] - bz;
    }

    f32 best = lbl_1_bss_66BCC;
    f32 prev;
    float bary[4];
    for (;;) {
        bary[0] = bary[1] = bary[2] = bary[3] = 0.0f;
        if (!(u8)fn_1_27B354(w, state, bary)) {
            return -1.0f;
        }
        Combine(v, w, bary, state->n);
        prev = best;
        best = LengthSq(v.x, v.y, v.z);
        if (!(best < prev) || *(int*)&best == *(int*)&prev) {
            break;
        }
        if (best < 1e-10f) {
            return -1.0f;
        }

        Vec4 neg;
        neg.x = -1.0f * v.x;
        neg.y = -1.0f * v.y;
        neg.z = -1.0f * v.z;
        state->a[state->n] = (f32*)fn_1_27F7F4(a, &neg.x, state->n);
        state->b[state->n] = (f32*)fn_1_280B90(b, &v.x);
        f32* pb = state->b[state->n];
        f32 bx = pb[0], by = pb[1], bz = pb[2];
        f32 pa[4];
        Transform(pa, *a, state->a[state->n]);
        w[state->n].x = pa[0] - bx;
        w[state->n].y = pa[1] - by;
        w[state->n].z = pa[2] - bz;
        state->n = state->n + 1;
    }

    FillContact(c, sqrtf(prev), v, bary, state);
    f32 world[4];
    Transform(world, *a, c->localA);
    for (int k = 0; k < 4; k++) {
        c->pointA[k] = world[k];
    }
    Midpoint(c);
    return c->dist;
}
