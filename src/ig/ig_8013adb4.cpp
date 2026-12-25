// ig unit .text 0x8013ADB4-0x8013C60C
// Per-vertex binormal/tangent generation for an igGeometry (names are not retail):
// vertex array at geometry +0xC, index array at +0x10, primitive type at +0x14
// (3 triangle list, 4 strips), primitive count +0x18, first index +0x1C.

#include "ig/ig_morph.h"
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
void fn_800AD72C(float* out, float* a, float* b); /* cross product */
void fn_800D84A4(void* desc);
void fn_8008E524(void* geom, void* indices);
void* fn_800A4C58(void* pool);
void* fn_800DE390(void* pool);
u8 fn_8005A5AC(void* obj, void* meta);
extern void* lbl_80239490;
extern float lbl_80239B40[4]; /* zero vector */
}

struct Vec3f {
    float x, y, z;
};

typedef MorphList<Vec3f> Vec3List;

/* igSmartPointer. The pointer constructor adopts a reference already counted. */
template <class T>
struct Ref {
    T* p;
    Ref() : p(0) {}
    Ref(void* o) : p((T*)o) {}
    Ref(const Ref& r) : p(r.p) {
        if (p)
            ((igObject*)p)->addRef();
    }
    ~Ref() {
        if (p)
            ((igObject*)p)->release();
    }
};

/* Vertex component lock, seven words cleared by fn_800D84A4. */
struct Desc {
    igS32 unit, component, _08, count;
    u8* base;
    igS32 stride;
    igS32 _18;

    Desc() { fn_800D84A4(this); }
    void set(igS32 c, igS32 u) {
        component = c;
        unit = u;
        _08 = 0;
        count = 0;
    }
};

static float* element(const Desc& d, igS32 i) { return (float*)(d.base + i * d.stride); }

/* Partial derivatives of position over (u, v), one position axis at a time. An
 * axis with a degenerate cross product leaves its outputs as they were. */
#pragma dont_inline on
extern "C" void fn_8013ADB4(float* sdir, float* tdir, const float* p0, const float* p1,
                            const float* p2, const float* uv0, const float* uv1,
                            const float* uv2) {
    float cp[3], e1[3], e2[3];
    for (int k = 0; k < 3; k++) {
        e1[0] = p1[k] - p0[k];
        e1[1] = uv1[0] - uv0[0];
        e1[2] = uv1[1] - uv0[1];
        e2[0] = p2[k] - p0[k];
        e2[1] = uv2[0] - uv0[0];
        e2[2] = uv2[1] - uv0[1];
        fn_800AD72C(cp, e1, e2);
        if (__fabsf(cp[0]) > 0.000001) {
            sdir[k] = -cp[1] / cp[0];
            tdir[k] = -cp[2] / cp[0];
        }
    }
}

#pragma dont_inline reset

static void accumulate(Vec3List* list, igS32 i, const float* v) {
    Vec3f* d = &list->data[i];
    d->x += v[0];
    d->y += v[1];
    d->z += v[2];
}

extern "C" void fn_8013AFEC(igS32 i0, igS32 i1, igS32 i2, Desc pos, Desc uv,
                            Ref<Vec3List> sList, Ref<Vec3List> tList) {
    float s[3], t[3]; /* uninitialised for degenerate axes, as retail */
    fn_8013ADB4(s, t, element(pos, i0), element(pos, i1), element(pos, i2), element(uv, i0),
                element(uv, i1), element(uv, i2));
    accumulate(sList.p, i0, s);
    accumulate(sList.p, i1, s);
    accumulate(sList.p, i2, s);
    accumulate(tList.p, i0, t);
    accumulate(tList.p, i1, t);
    accumulate(tList.p, i2, t);
}

static void clearList(Vec3List* list) {
    for (igS32 i = 0; i < list->count; i++) {
        list->data[i].x = 0.0f;
        list->data[i].y = 0.0f;
        list->data[i].z = 0.0f;
    }
}

static float length(const Vec3f& v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

/* Normalises element i, or replaces a (near) null one with the zero vector. */
static void normalizeElement(Ref<Vec3List>& list, igS32 i) {
    if (length(list.p->data[i]) > 0.000001) {
        Vec3f& v = list.p->data[i];
        float inv = 1.0f / length(v);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    } else {
        list.p->set(i, *(Vec3f*)lbl_80239B40);
    }
}

typedef void (*GenFn)(void* self, void* vertices, Ref<igObject>* a, Ref<igObject>* b);
typedef u16* (*LockFn)(void* self, int, int, int);
typedef void (*UnlockFn)(void* self, u16* data, int, int, int);

extern "C" void fn_8013B1EC(void* self, void* geom, igS32 texUnit) {
    u8* g = (u8*)geom;
    igObject* srcVertices = *(igObject**)(g + 0xC);
    igObject* srcIndices = *(igObject**)(g + 0x10);

    Desc pos;
    pos.set(0, 0);
    Desc normal;
    normal.set(1, 0);
    Desc uv;
    uv.set(3, texUnit);

    Ref<igObject> vertices;
    Ref<igObject> indices;
    if (srcIndices == 0) {
        Ref<igObject> newVertices;
        Ref<igObject> newIndices;
        VCALL(GenFn, self, 0x80)(self, srcVertices, &newVertices, &newIndices);
        morphAssign(vertices.p, newVertices.p);
        morphAssign(indices.p, newIndices.p);
        VCALL(void (*)(void*, igS32), vertices.p, 0x5C)
        (vertices.p, *(igS32*)((u8*)vertices.p + 0x14) | 4);
        morphAssign(*(igObject**)(g + 0xC), vertices.p);
        fn_8008E524(geom, indices.p);
    } else {
        morphAssign(vertices.p, srcVertices);
        morphAssign(indices.p, srcIndices);
    }

    u8* va = (u8*)vertices.p;
    igS32 vertexCount = *(igS32*)(va + 0xC);
    igU32 format = *VCALL(igU32 * (*)(void*), va, 0x58)(va);
    bool complete = (format & 0x400000) && (format & 0x800000);
    format |= 0x400000;
    format |= 0x800000;
    if (!complete) {
        va = (u8*)vertices.p;
        VCALL(void (*)(void*, igU32*, igS32, igS32, int), va, 0xDC)
        (va, &format, vertexCount, *(igS32*)(va + 0x14), 0);
    }
    if (!(format & 1) || (igS32)((format >> 16) & 0xF) <= texUnit || !(format & 2))
        return;

    VCALL(void (*)(void*, Desc*, int), vertices.p, 0x60)(vertices.p, &pos, 0);
    VCALL(void (*)(void*, Desc*, int), vertices.p, 0x60)(vertices.p, &normal, 0);
    VCALL(void (*)(void*, Desc*, int), vertices.p, 0x60)(vertices.p, &uv, 0);

    Ref<Vec3List> sList(fn_800A4C58(fn_8005A8B4(self)));
    sList.p->setCount(vertexCount);
    Ref<Vec3List> tList(fn_800A4C58(fn_8005A8B4(self)));
    tList.p->setCount(vertexCount);
    clearList(sList.p);
    clearList(tList.p);

    if (*(igS32*)(g + 0x14) == 3) {
        u16* idx = VCALL(LockFn, indices.p, 0x58)(indices.p, 0, 0, -1);
        for (igU32 i = 0; i < *(igU32*)(g + 0x18) * 3; i += 3) {
            u16* tri = idx + (*(igS32*)(g + 0x1C) + i);
            fn_8013AFEC(tri[0], tri[1], tri[2], pos, uv, sList, tList);
        }
        VCALL(UnlockFn, indices.p, 0x60)(indices.p, idx, 1, 0, -1);
    } else if (*(igS32*)(g + 0x14) == 4) {
        u16* idx = VCALL(LockFn, indices.p, 0x58)(indices.p, 0, 0, -1);
        igS32 first = *(igS32*)(g + 0x1C);
        for (igU32 strip = 0; strip < *(igU32*)(g + 0x18); strip++) {
            igU32 length = VCALL(igU32 (*)(void*, igU32), g, 0x98)(g, strip);
            igS32 cur = first;
            igS32 next = first + 1;
            for (igU32 j = 2; j < length; j++) {
                igS32 third = first + j;
                u16 a = idx[cur];
                u16 b = idx[next];
                u16 c = idx[third];
                if (j & 1)
                    fn_8013AFEC(b, a, c, pos, uv, sList, tList);
                else
                    fn_8013AFEC(a, b, c, pos, uv, sList, tList);
                cur = next;
                next = third;
            }
            first += length;
        }
        VCALL(UnlockFn, indices.p, 0x60)(indices.p, idx, 1, 0, -1);
    }

    for (igU32 i = 0; i < *(igU32*)((u8*)vertices.p + 0xC); i++) {
        normalizeElement(sList, i);
        normalizeElement(tList, i);
    }

    VCALL(void (*)(void*, Desc*, int), vertices.p, 0x64)(vertices.p, &pos, 1);
    VCALL(void (*)(void*, Desc*, int), vertices.p, 0x64)(vertices.p, &normal, 1);
    VCALL(void (*)(void*, Desc*, int), vertices.p, 0x64)(vertices.p, &uv, 1);

    /* both return an igStatus through a hidden pointer */
    igS32 status;
    VCALL(void (*)(igS32*, void*, void*), g, 0x88)(&status, g, sList.p);
    VCALL(void (*)(igS32*, void*, void*), g, 0x8C)(&status, g, tList.p);
}

/* Rewrites the normals of an indexless triangle list with flat face normals. */
extern "C" void fn_8013BFE0(void* self, void* geom) {
    u8* g = (u8*)geom;
    if (*(igS32*)(g + 0x14) != 3)
        return;
    if (*(void**)(g + 0x10) != 0)
        VCALL(void (*)(void*, void*), self, 0x70)(self, geom);
    u8* va = *(u8**)(g + 0xC);
    igU32 count = *(igU32*)(va + 0xC);
    igU32 format = *VCALL(igU32 * (*)(void*), va, 0x58)(va);
    if (format & 2)
        return;
    format |= 2;
    Ref<igObject> made(fn_800DE390(fn_8005A8B4(self)));
    VCALL(void (*)(void*, igU32*, igU32, int, int), made.p, 0x54)(made.p, &format, count, 0, 0);
    format &= ~2;
    for (igU32 i = 0; i < count; i++)
        VCALL(void (*)(void*, void*, void*, igU32, igU32, igU32*), self, 0x60)
        (self, va, made.p, i, i, &format);

    igS32 numTris = *(igS32*)(g + 0x18);
    igS32 v = 0;
    for (igS32 t = 0; t < numTris; t++, v += 3) {
        typedef float* (*PosFn)(void* self, igS32 i);
        float* p0 = VCALL(PosFn, va, 0x70)(va, v);
        float* p = VCALL(PosFn, va, 0x70)(va, v + 1);
        float a[3], b[3], n[3];
        a[0] = p[0];
        a[1] = p[1];
        a[2] = p[2];
        p = VCALL(PosFn, va, 0x70)(va, v + 2);
        b[0] = p[0] - p0[0];
        b[1] = p[1] - p0[1];
        b[2] = p[2] - p0[2];
        a[0] -= p0[0];
        a[1] -= p0[1];
        a[2] -= p0[2];
        fn_800AD72C(n, a, b);
        float inv = 1.0f / sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        n[0] *= inv;
        n[1] *= inv;
        n[2] *= inv;
        VCALL(void (*)(void*, igS32, float*), made.p, 0x74)(made.p, v, n);
        VCALL(void (*)(void*, igS32, float*), made.p, 0x74)(made.p, v + 1, n);
        VCALL(void (*)(void*, igS32, float*), made.p, 0x74)(made.p, v + 2, n);
    }
    morphAssign(*(igObject**)(g + 0xC), made.p);
}

extern "C" void fn_8013C378(void* self, void* geom) {
    u8* g = (u8*)geom;
    if (*(igS32*)(g + 0x14) != 3 || *(igU32*)(g + 0x1C) != 0 || *(void**)(g + 0x10) == 0)
        return;
    VCALL(void (*)(void*, void*), self, 0xAC)(self, *(void**)(g + 0x10));
    VCALL(void (*)(void*, int, igU32, int), geom, 0x90)
    (geom, 3, *(igU32*)(*(u8**)(g + 0x10) + 0x10) / 3, 0);
}

/* Drops the degenerate triangles of an index array. */
extern "C" void fn_8013C400(void* self, void* array) {
    u8* a = (u8*)array;
    igS32 n = *(igS32*)(a + 0x10);
    igS32 kept = n;
    igS32 out = 0;
    for (igS32 i = 0; i < n; i += 3) {
        typedef igS32 (*GetFn)(void* self, igS32 i);
        typedef void (*SetFn)(void* self, igS32 i, igS32 v);
        igS32 i0 = VCALL(GetFn, array, 0x7C)(array, i);
        igS32 i1 = VCALL(GetFn, array, 0x7C)(array, i + 1);
        igS32 i2 = VCALL(GetFn, array, 0x7C)(array, i + 2);
        if (i0 == i1 || i1 == i2 || i0 == i2) {
            kept -= 3;
        } else {
            VCALL(SetFn, array, 0x70)(array, out, i0);
            VCALL(SetFn, array, 0x70)(array, out + 1, i1);
            VCALL(SetFn, array, 0x70)(array, out + 2, i2);
            out += 3;
        }
    }
    VCALL(void (*)(void*, igS32, igS32, igS32, int), array, 0x54)
    (array, kept, *(igS32*)(a + 0x18), *(igS32*)(a + 0x14), 0);
}

/* Applies vtable slot 0xA0 to every indexed triangle-list geometry of the list
 * at info +0x20. */
extern "C" void fn_8013C548(void* self, void* info) {
    for (igS32 i = 0; i < (*(MorphList<u8*>**)((u8*)info + 0x20))->count; i++) {
        u8* item = (*(MorphList<u8*>**)((u8*)info + 0x20))->data[i];
        if (!(item && fn_8005A5AC(item, lbl_80239490)))
            item = 0;
        if (item && *(igS32*)(item + 0x14) == 3 && *(void**)(item + 0x10) != 0)
            VCALL(void (*)(void*, void*), self, 0xA0)(self, item);
    }
}
