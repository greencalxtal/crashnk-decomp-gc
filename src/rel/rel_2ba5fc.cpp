// main_rel unit .text 0x2BA5FC-0x2BB018: Havok convex hull helpers.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Vertices are Vec4 (stride 16, xyz used). Triangles are three u16 indices
// (stride 6). A hull object carries the vertex count and pointer at 0x14/0x18
// and the triangle count and pointer at 0x20/0x24, size 0x2C. The plane normal
// is (P2-P1) x (P0-P1), normalised when its length is non-zero; the sqrt is
// fake_tgmath's (frsqrte refinement, returns the input for x <= 0), which
// matches retail for every non-NaN input.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Vec4 {
    float x, y, z, w;
};

// cap, size, begin: the vertex list used by the hull builder (also at 0x08 of
// the tiny locals in fn_1_2BAF4C).
struct Vec4Vec {
    u32 cap;      // 0x0
    u32 size;     // 0x4
    Vec4* begin;  // 0x8
};

struct Tri {
    u16 i[3];  // stride 6
};

// Same layout as the 6-byte element container in rel_23c424.cpp.
struct Tri6Vec {
    u32 f0;     // 0x0
    u32 count;  // 0x4
    Tri* items; // 0x8
};

// Hull object (0x2C bytes). Only the fields read here are named.
struct Hull {
    u32 pad00;
    u32 allocSize;  // 0x4, written as 0x2C before the constructor
    u8 pad08[0xC];
    u32 nVerts;     // 0x14
    Vec4* verts;    // 0x18
    u32 pad1c;
    u32 nTris;      // 0x20
    Tri* tris;      // 0x24
};

// 12-byte bit set over vertex indices (fn_1_2B9D28 / 2B8510 / 2B84E4).
struct UsedSet {
    u32 f0;
    u32 f1;
    void* bits;  // 0x8
};

extern "C" {
void* fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void* p);
void* fn_1_236D64(u32 size, int align);
void fn_1_1DAAA8(Vec4Vec* v);
void* fn_1_1DAA48(void* self, short flags);
void fn_1_1DA4C4(Vec4Vec* v, Vec4* pos, u32 n, const Vec4* value);
void fn_1_23C424(Tri6Vec* c);
void fn_1_23C304(Tri6Vec* c, int flags);
void fn_1_23BDB0(Tri6Vec* c, Tri* pos, u32 n, const Tri* value);
void fn_1_2B9D28(UsedSet* s, u32 n, u32 zero);
void fn_1_2B8510(UsedSet* s, u32 v, u32 n);
u8 fn_1_2B84E4(UsedSet* s, u32 v);
void fn_1_2B9B7C(Vec4Vec* v, float eps);
u8 fn_1_2BB048(u32 n, Vec4* pts, u32* outCount, void** outTris);
Hull* fn_1_2EDBD8(Hull* h);
void fn_1_2ED7D4(Hull* h, Vec4* verts, u32 n);
void fn_1_2ED510(Hull* h, Tri* tris, u32 n);
}

#pragma dont_inline on

// True when Q lies in front of the plane of triangle (P0, P1, P2).
extern "C" int fn_1_2BA64C(const Vec4* q, const Vec4* p0, const Vec4* p1, const Vec4* p2) {
    float ax = p0->x - p1->x, ay = p0->y - p1->y, az = p0->z - p1->z;
    float bx = p2->x - p1->x, by = p2->y - p1->y, bz = p2->z - p1->z;
    float nx = by * az - bz * ay;
    float ny = bz * ax - bx * az;
    float nz = bx * ay - by * ax;
    float len = sqrtf(ny * ny + nx * nx + nz * nz);
    if (len != 0.0f) {
        float inv = 1.0f / len;
        nx *= inv;
        ny *= inv;
        nz *= inv;
    }
    float dx = q->x - p0->x, dy = q->y - p0->y, dz = q->z - p0->z;
    float d = dx * nx + dy * ny + dz * nz;
    return d > 0.0f;
}

extern "C" int fn_1_2BA5FC(const Tri* t, const Vec4* q, const Vec4* base) {
    return fn_1_2BA64C(q, &base[t->i[0]], &base[t->i[1]], &base[t->i[2]]);
}

// 1 when every vertex off a hull triangle lies on its back side (or within
// eps of its plane), for every triangle.
extern "C" int fn_1_2BA824(const Hull* self, float eps) {
    for (u32 i = 0; i < self->nTris; i++) {
        const Tri* t = &self->tris[i];
        const Vec4* p0 = &self->verts[t->i[0]];
        const Vec4* p1 = &self->verts[t->i[1]];
        const Vec4* p2 = &self->verts[t->i[2]];
        float ax = p0->x - p1->x, ay = p0->y - p1->y, az = p0->z - p1->z;
        float bx = p2->x - p1->x, by = p2->y - p1->y, bz = p2->z - p1->z;
        float nx = by * az - bz * ay;
        float ny = bz * ax - bx * az;
        float nz = bx * ay - by * ax;
        float len = sqrtf(ny * ny + nx * nx + nz * nz);
        if (len != 0.0f) {
            float inv = 1.0f / len;
            nx *= inv;
            ny *= inv;
            nz *= inv;
        }
        float d = p0->x * nx + p0->y * ny + p0->z * nz;
        for (u32 k = 0; k < self->nVerts; k++) {
            if (k == t->i[0] || k == t->i[1] || k == t->i[2])
                continue;
            const Vec4* v = &self->verts[k];
            float dv = v->x * nx + v->y * ny + v->z * nz;
            // dv > d implies |dv - d| == dv - d, so this is the retail |dist| > eps test
            if (dv > d && dv - d > eps)
                return 0;
        }
    }
    return 1;
}

extern "C" void fn_1_2BAA9C(Vec4Vec* self, Tri6Vec* src, Vec4Vec* outV, Tri6Vec* outT) {
    UsedSet used;
    used.f0 = 0;
    used.f1 = 0;
    used.bits = 0;
    fn_1_2B9D28(&used, self->size, 0);
    fn_1_1DAAA8(outV);
    fn_1_23C424(outT);
    for (u32 i = 0; i < src->count; i++) {
        const Tri* t = &src->items[i];
        fn_1_23BDB0(outT, outT->items + outT->count, 1, t);
        fn_1_2B8510(&used, t->i[0], 1);
        fn_1_2B8510(&used, t->i[1], 1);
        fn_1_2B8510(&used, t->i[2], 1);
    }
    u32 kept = 0;
    for (u32 k = 0; k < self->size; k++) {
        if (fn_1_2B84E4(&used, k) == 0)
            continue;
        fn_1_1DA4C4(outV, outV->begin + outV->size, 1, &self->begin[k]);
        u16 old = (u16)k;
        for (u32 j = 0; j < src->count; j++) {
            Tri* t = &outT->items[j];
            if (t->i[0] == old)
                t->i[0] = (u16)kept;
            if (t->i[1] == old)
                t->i[1] = (u16)kept;
            if (t->i[2] == old)
                t->i[2] = (u16)kept;
        }
        kept++;
    }
    if (used.bits != 0)
        fn_1_236D24(used.bits);
}

// Builds a hull from the vertices of self (at least 4). Returns the hull or 0.
extern "C" Hull* fn_1_2BAC74(Vec4Vec* self) {
    if (self->size < 4)
        return 0;
    u32 n = self->size;
    float* packed = (float*)fn_1_236CD0(n * 12, 0x12);
    for (u32 i = 0; i < n; i++) {
        const Vec4* v = &self->begin[i];
        packed[3 * i + 0] = v->x;
        packed[3 * i + 1] = v->y;
        packed[3 * i + 2] = v->z;
    }
    u32 nFaces = 0;
    u32* faces = 0;
    if (fn_1_2BB048(n, (Vec4*)packed, &nFaces, (void**)&faces) == 0) {
        fn_1_236D24(packed);
        return 0;
    }
    Tri6Vec c6;
    c6.f0 = 0;
    c6.count = 0;
    c6.items = 0;
    for (u32 i = 0; i < nFaces; i++) {
        // faces are u32 triples; the winding is reversed (indices 1 and 2 swap)
        Tri tri;
        tri.i[0] = (u16)faces[3 * i + 0];
        tri.i[1] = (u16)faces[3 * i + 2];
        tri.i[2] = (u16)faces[3 * i + 1];
        fn_1_23BDB0(&c6, c6.items + c6.count, 1, &tri);
    }
    fn_1_236D24(packed);
    fn_1_236D24(faces);

    Vec4Vec outV;
    outV.cap = 0;
    outV.size = 0;
    outV.begin = 0;
    Tri6Vec outT;
    outT.f0 = 0;
    outT.count = 0;
    outT.items = 0;
    fn_1_2BAA9C(self, &c6, &outV, &outT);

    Hull* h = (Hull*)fn_1_236D64(0x2C, 0x12);
    if (h != 0) {
        h->allocSize = 0x2C;
        h = fn_1_2EDBD8(h);
    }
    // retail calls these even when the allocation failed
    fn_1_2ED7D4(h, outV.begin, outV.size);
    fn_1_2ED510(h, outT.items, outT.count);
    fn_1_23C304(&outT, 0);
    fn_1_1DAA48(&outV, 0);
    fn_1_23C304(&c6, 0);
    return h;
}

extern "C" Hull* fn_1_2BAF4C(Vec4* pts, u32 count, u8 weld, float eps) {
    Vec4Vec v;
    v.cap = 0;
    v.size = 0;
    v.begin = 0;
    for (u32 i = 0; i < count; i++)
        fn_1_1DA4C4(&v, v.begin + v.size, 1, &pts[i]);
    if (weld != 0)
        fn_1_2B9B7C(&v, eps);
    Hull* h = fn_1_2BAC74(&v);
    fn_1_1DAA48(&v, 0);
    return h;
}

#pragma dont_inline reset
