// main_rel unit .text 0x2B46C0..0x2B50E8 (Havok, no public source: names are
// placeholders): polygon clipped by a plane, and a collection of child shapes
// and clipped polygons addressed by a key (>= 0x10000 means polygon).
typedef float f32;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

struct Poly {
    Vec4 *verts; // 0x0
    s32 count;   // 0x4
    s32 key;     // 0x8
};

struct Shape {
    virtual void v08();
    virtual void getSize(s32 *out);             // 0x0C
    virtual s32 nextKey(s32 *state);            // 0x10
    virtual void getTriangle(s32 key, Vec4 *out); // 0x14
};

struct Collection {
    void *vtable;    // 0x00
    s32 polyArray;   // 0x04
    u32 numPolys;    // 0x08
    Poly **polys;    // 0x0C
    Shape **shapes;  // 0x10
    s32 numShapes;   // 0x14
};

struct Entry {
    s32 key;   // 0x0
    s32 child; // 0x4
    f32 min;   // 0x8
    f32 max;   // 0xC
};

struct Key {
    s32 a, b, c, d;
};

extern "C" {
extern char lbl_1_data_38AF0[];
extern char lbl_1_data_38B14[];
void *fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void *p);
void *fn_1_236D64(int size, int align);
void fn_1_236F64(void *p, u32 size, int n);
void fn_1_23A1C8(void *list, void *slot, int one, void *item);
void fn_1_2493F0(void);
void fn_80006E00(void *p);
void fn_80007024(void *ptr, void *ctor, void *dtor, int size, int count);
}

static inline Poly *polyAt(const Collection *c, s32 key) {
    return c->polys[key - 0x10000];
}

static inline void scale(Vec4 &d, const Vec4 &v, f32 s) {
    d.x = v.x * s;
    d.y = v.y * s;
    d.z = v.z * s;
}

static inline void sub(Vec4 &d, const Vec4 &a, const Vec4 &b) {
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
}

static inline f32 dot(const Vec4 &v, const Vec4 *plane) {
    return v.z * plane->z + (v.x * plane->x + v.y * plane->y);
}

#pragma dont_inline on
// Keeps the part of the polygon in front of the plane (dot(plane, v) > offset).
extern "C" Poly *fn_1_2B46C0(Poly *out, const Vec4 *plane, const Vec4 *verts, s32 n, s32 key,
                             f32 offset) {
    s32 i;

    out->verts = (Vec4 *)fn_1_236CD0((n + 1) * sizeof(Vec4), 0x16);
    out->count = 0;
    out->key = key;

    for (i = 0; i < n; i++) {
        const Vec4 *cur = &verts[i];
        const Vec4 *next = &verts[(i + 1) % n];
        f32 d0 = dot(*cur, plane) - offset;
        f32 d1 = dot(*next, plane) - offset;

        if (d0 > 0.0f) {
            Vec4 *p = &out->verts[out->count++];
            p->x = cur->x;
            p->y = cur->y;
            p->z = cur->z;
            p->w = cur->w;
        }
        if (d0 * d1 < 0.0f) {
            f32 inv = 1.0f / (d0 - d1);
            Vec4 a, b;
            Vec4 *p;
            scale(a, *cur, d1 * inv);
            scale(b, *next, d0 * inv);
            p = &out->verts[out->count++];
            sub(*p, b, a);
            p->w = 0.0f; // retail stores an uninitialised f31
        }
    }
    return out;
}
#pragma dont_inline reset

extern "C" s32 fn_1_2B48A8(Collection *c) {
    s32 total = 0;
    s32 i;

    for (i = 0; i < c->numShapes; i++) {
        s32 size;
        c->shapes[i]->getSize(&size);
        total += size;
    }
    return total;
}

extern "C" void fn_1_2B4934(Collection *c, const Key *in, const Vec4 *plane, void *, Key *out,
                            f32 offset) {
    s32 child;
    Poly *poly;

    *out = *in;
    child = in->b;

    if (child >= 0x10000) {
        Poly *old = polyAt(c, child);
        poly = (Poly *)fn_1_236D64(sizeof(Poly), 0x16);
        if (poly != 0) {
            poly = fn_1_2B46C0(poly, plane, old->verts, old->count, old->key, offset);
        }
    } else {
        Shape *shape = c->shapes[child];
        Vec4 tri[3];
        Vec4 copy[3];
        s32 i;
        fn_80007024(tri, (void *)fn_1_2493F0, 0, sizeof(Vec4), 3);
        shape->getTriangle(in->a, tri);
        for (i = 0; i < 3; i++) {
            copy[i].x = tri[i].x;
            copy[i].y = tri[i].y;
            copy[i].z = tri[i].z;
            copy[i].w = tri[i].w;
        }
        poly = (Poly *)fn_1_236D64(sizeof(Poly), 0x16);
        if (poly != 0) {
            poly = fn_1_2B46C0(poly, plane, copy, 3, child, offset);
        }
    }

    out->b = c->numPolys + 0x10000;
    fn_1_23A1C8(&c->polyArray, &c->polys[c->numPolys], 1, &poly);
}

extern "C" void fn_1_2B4B08(Collection *c, Entry *out) {
    s32 i;

    for (i = 0; i < c->numShapes; i++) {
        Shape *shape = c->shapes[i];
        s32 state[2];
        u32 key;

        state[0] = 0;
        state[1] = 0;
        while ((key = shape->nextKey(state)) != 0xFFFFFFFF) {
            out->key = key;
            out->child = i;
            out++;
        }
    }
}

// Projects one child on the plane normal.
static inline void project(Collection *c, const Vec4 *plane, const Entry *e, f32 &lo, f32 &hi) {
    s32 child = e->child;

    if (child >= 0x10000) {
        Poly *poly = polyAt(c, child);
        const Vec4 *verts = poly->verts;
        s32 n = poly->count;
        f32 min = dot(verts[0], plane);
        f32 max = min;
        s32 i;

        for (i = 1; i < n; i++) {
            f32 d = dot(verts[i], plane);
            if (d > max) {
                max = d;
            }
            if (d < min) {
                min = d;
            }
        }
        lo = min;
        hi = max;
    } else {
        Shape *shape = c->shapes[child];
        Vec4 tri[3];
        f32 d0, d1, d2;

        fn_80007024(tri, (void *)fn_1_2493F0, 0, sizeof(Vec4), 3);
        shape->getTriangle(e->key, tri);
        d0 = dot(tri[0], plane);
        d1 = dot(tri[1], plane);
        d2 = dot(tri[2], plane);
        if (d0 > d1) {
            lo = d1;
            hi = d0;
        } else {
            lo = d0;
            hi = d1;
        }
        if (d2 > hi) {
            hi = d2;
        }
        if (d2 < lo) {
            lo = d2;
        }
    }
}

extern "C" void fn_1_2B4B9C(Collection *c, const Vec4 *plane, const Entry *e, s32 n, f32 *min,
                            f32 *max) {
    s32 i;

    *min = 10000000.0f;
    *max = -10000000.0f;
    for (i = 0; i < n; i++, e++) {
        f32 lo, hi;
        project(c, plane, e, lo, hi);
        if (lo < *min) {
            *min = lo;
        }
        if (hi > *max) {
            *max = hi;
        }
    }
}

// Like fn_1_2B4B9C, also recording each entry's own interval.
extern "C" void fn_1_2B4DB0(Collection *c, const Vec4 *plane, Entry *e, s32 n, f32 *min,
                            f32 *max) {
    s32 i;

    *min = 10000000.0f;
    *max = -10000000.0f;
    for (i = 0; i < n; i++, e++) {
        f32 lo, hi;
        project(c, plane, e, lo, hi);
        e->min = lo;
        e->max = hi;
        if (lo < *min) {
            *min = lo;
        }
        if (hi > *max) {
            *max = hi;
        }
    }
}

extern "C" int fn_1_2B4FCC(Collection *c, const Key *in, s32 *out) {
    s32 child = in->b;

    if (child >= 0x10000) {
        *out = polyAt(c, child)->key;
    } else {
        *out = child;
    }
    return 1;
}

extern "C" Collection *fn_1_2B5004(Collection *c, s16 flags) {
    if (c != 0) {
        u32 i;

        c->vtable = lbl_1_data_38AF0;
        for (i = 0; i < c->numPolys; i++) {
            Poly *poly = c->polys[i];
            if (poly != 0) {
                fn_1_236D24(poly->verts);
                fn_1_236F64(poly, sizeof(Poly), 0x16);
            }
        }
        c->shapes = 0;
        // inlined destructor of the polygon array member at 0x4
        if (&c->polyArray != 0) {
            if (c->polys != 0) {
                fn_1_236D24(c->polys);
            }
        }
        if (c != 0) {
            c->vtable = lbl_1_data_38B14;
        }
        if (flags > 0) {
            fn_80006E00(c);
        }
    }
    return c;
}
