// ig unit .text 0x80136FD4-0x80138EA8
// Geometry optimisation passes (strip joining, triangle removal, vertex compare).
#include "ig/ig_types.h"

typedef igU32 u32;
typedef igS32 s32;
typedef unsigned char u8;

struct Ref {
    void* vtbl;
    u32 refCount;
};

struct List : Ref {
    s32 count;
    s32 capacity;
    void** data;
};

struct VertexArray : Ref {
    u32 unk8;
    u32 count;
};

struct IndexArray : Ref {
    u32 unk8;
    u32 unkC;
    u32 count;
    u32 unk14;
    u32 unk18;
};

struct Geometry : Ref {
    u32 unk8;
    VertexArray* verts;
    IndexArray* indices;
    s32 primType; // 3 = triangles, 4 = strips
    u32 primCount;
    u32 start;
};

struct Group {
    u8 pad[0x20];
    List* children;
};

struct Vec2 {
    float x, y;
};

struct Vec3 {
    float x, y, z;
};

extern "C" {
void* fn_8002642C(void* pool);
void* fn_80027298(void* pool);
void fn_800282F4(void* array, s32 count, s32 elementSize);
void fn_800286D8(void* container, s32 index, s32 count, void* ref);
void fn_800288A4(void* list, s32 index);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, void* meta);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* value);
void fn_8005BA54(void* list, void* other);
void fn_8005BAB8(void* list, s32 newCount);
void* fn_8008829C(void* pool);
void* fn_800889B4(void* pool);
void fn_8008E524(void* a, s32 b);
void* fn_8009001C(void* pool);
void* fn_800DE390(void* pool);
extern void* lbl_80239490;
extern void* lbl_802408A8;
extern void* lbl_802424E0[2];
}

#define VFN(obj, off, type) ((type)(*(void**)(*(char**)(obj) + (off))))

static inline void addRef(void* p)
{
    if (p != 0) {
        ((Ref*)p)->refCount++;
    }
}

static inline void release(void* p)
{
    if (p != 0 && (--((Ref*)p)->refCount & 0x7FFFFF) == 0) {
        fn_800590E4(p);
    }
}

static inline void append(List* list, u32 value)
{
    s32 n = list->count;
    if (n < list->capacity) {
        list->count = n + 1;
    } else {
        fn_800282F4(list, n + 1, 4);
    }
    list->data[n] = (void*)value;
}

static inline void removeAt(List* list, s32 i)
{
    release(list->data[i]);
    fn_800288A4(list, i);
    list->data[list->count] = 0;
}

static inline void* asGeometry(void* p)
{
    if (p != 0 && fn_8005A5AC(p, lbl_80239490) != 0) {
        return p;
    }
    return 0;
}

static inline u32* format(void* verts)
{
    return VFN(verts, 0x58, u32* (*)(void*))(verts);
}

static inline void* newVertexArray(void* self)
{
    return fn_800DE390(fn_8005A8B4(self));
}

static inline void allocVerts(void* array, u32* fmt, u32 count, u32 a, u32 b)
{
    VFN(array, 0x54, void (*)(void*, u32*, u32, u32, u32))(array, fmt, count, a, b);
}

static inline void finishVerts(void* array)
{
    VFN(array, 0xB0, void (*)(void*))(array);
}

static inline void copyVertex(void* self, void* src, void* dst, u32 from, u32 to, u32* fmt)
{
    VFN(self, 0x60, void (*)(void*, void*, void*, u32, u32, u32*))(self, src, dst, from, to, fmt);
}

static inline u32 primLength(Geometry* g, u32 i)
{
    return VFN(g, 0x98, u32 (*)(void*, u32))(g, i);
}

static inline void setPrim(Geometry* g, s32 type, u32 count, u32 c)
{
    VFN(g, 0x90, void (*)(void*, s32, u32, u32))(g, type, count, c);
}

static inline void setPrimLength(Geometry* g, u32 i, u32 len)
{
    VFN(g, 0x94, void (*)(void*, u32, u32))(g, i, len);
}

static inline void setVerts(Geometry* g, void* verts)
{
    addRef(verts);
    release(g->verts);
    g->verts = (VertexArray*)verts;
}

extern "C" void fn_80136FD4(void* self, Group* group)
{
    u32 n = group->children->count;
    for (u32 i = 0; i < n; i++) {
        void* child = asGeometry(group->children->data[i]);
        if (child != 0) {
            VFN(self, 0x70, void (*)(void*, void*))(self, child);
        }
    }
}

extern "C" void fn_80137084(void* self, Geometry* geom)
{
    VertexArray* verts = geom->verts;
    IndexArray* indices = geom->indices;
    if (verts == 0 || indices == 0) {
        return;
    }
    u32* fmt = format(verts);
    u32 count = indices->count;
    void* dst = newVertexArray(self);
    allocVerts(dst, fmt, count, indices->unk18, 0);
    for (u32 i = 0; i < count; i++) {
        u32 index = VFN(indices, 0x7C, u32 (*)(void*, u32))(indices, i);
        copyVertex(self, verts, dst, index, i, fmt);
    }
    finishVerts(dst);
    setVerts(geom, dst);
    fn_8008E524(geom, 0);
    release(dst);
}

extern "C" void fn_80137204(void* self, Group* group)
{
    void* meta = lbl_802408A8;
    if (meta != VFN(group, 0x4C, void* (*)(void*))(group)) {
        return;
    }
    List* out = (List*)fn_8008829C(fn_8005A8B4(self));
    List* batch = (List*)fn_800889B4(fn_8005A8B4(self));

    while (group->children->count != 0) {
        fn_8005BAB8(batch, 0);
        u32 batchFmt = 0;
        for (s32 i = 0; i < group->children->count;) {
            void* child = group->children->data[i];
            if (fn_8005A5AC(child, lbl_80239490) != 0) {
                Geometry* geom = (Geometry*)group->children->data[i];
                addRef(geom);
                if (geom->indices == 0 && geom->primType == 3) {
                    if (batchFmt != 0 && batchFmt != *format(geom->verts)) {
                        i++;
                    } else {
                        batchFmt = *format(geom->verts);
                        fn_8005B9F8(batch, geom);
                        removeAt(group->children, i);
                    }
                } else {
                    fn_8005B9F8(out, geom);
                    removeAt(group->children, i);
                }
                release(geom);
            } else {
                fn_8005B9F8(out, child);
                removeAt(group->children, i);
            }
        }
        if (batch->count > 0) {
            void* first = batch->data[0];
            for (s32 j = 1; j < batch->count; j++) {
                VFN(self, 0x68, void (*)(void*, void*, void*, s32))(self, batch->data[j], first, 0);
            }
            fn_8005B9F8(out, first);
        }
    }

    while (out->count != 0) {
        void* geom = asGeometry(out->data[0]);
        addRef(geom);
        if (geom != 0) {
            fn_8005B9F8(group->children, geom);
        }
        removeAt(out, 0);
        release(geom);
    }
    release(batch);
    release(out);
}

// Appends the triangles of the listed strips of `strips` to the triangle list `tris`.
extern "C" void fn_8013767C(void* self, Geometry* strips, Geometry* tris, List* which)
{
    if (strips == 0 || tris == 0 || which == 0 || strips->primType != 4 || tris->primType != 3) {
        return;
    }
    u32 n = which->count;
    u32 total = 0;
    for (u32 i = 0; i < n; i++) {
        total += primLength(strips, (u32)which->data[i]) - 2;
    }
    u32 oldPrims = tris->primCount;
    total += oldPrims;

    u32 fmt = *format(strips->verts);
    void* dst = newVertexArray(self);
    allocVerts(dst, &fmt, total * 3, 0, 0);

    u32 out = oldPrims * 3;
    void* src = tris->verts;
    for (u32 v = 0; v < out; v++) {
        copyVertex(self, src, dst, v, v, &fmt);
    }

    u32 offset = strips->start;
    u32 strip = 0;
    src = strips->verts;
    for (u32 k = 0; k < n; k++) {
        u32 s = strip;
        strip = (u32)which->data[k];
        for (; s < strip; s++) {
            offset += primLength(strips, s);
        }
        u32 count = primLength(strips, strip) - 2;
        for (u32 t = 0; t < count; t++) {
            if ((t & 1) == 0) {
                for (s32 c = 0; c < 3; c++) {
                    copyVertex(self, src, dst, offset + t + c, out++, &fmt);
                }
            } else {
                for (s32 c = 2; c >= 0; c--) {
                    copyVertex(self, src, dst, offset + t + c, out++, &fmt);
                }
            }
        }
    }
    setVerts(tris, dst);
    setPrim(tris, 3, total, 0);
    finishVerts(dst);
    release(dst);
}

// Appends (a subset of) the triangles of `from` to those of `to`.
extern "C" void fn_80137984(void* self, Geometry* from, Geometry* to, List* which)
{
    if (from == 0 || to == 0 || from->primType != 3 || to->primType != 3 || from->indices != 0
        || to->indices != 0) {
        return;
    }
    u32 added = which != 0 ? which->count * 3 : from->verts->count;
    u32 out = to->verts->count;
    u32 total = out + added;

    u32 fmt = *format(from->verts);
    void* dst = newVertexArray(self);
    allocVerts(dst, &fmt, total, 0, 0);

    void* src = to->verts;
    for (u32 i = 0; i < out; i++) {
        copyVertex(self, src, dst, i, i, &fmt);
    }

    src = from->verts;
    u32 k = 0;
    u32 v = 0;
    while (out < total) {
        if (which != 0) {
            u32 target = (u32)which->data[k] * 3;
            while (target != v) {
                v += 3;
            }
        }
        copyVertex(self, src, dst, v, out, &fmt);
        copyVertex(self, src, dst, v + 1, out + 1, &fmt);
        copyVertex(self, src, dst, v + 2, out + 2, &fmt);
        v += 3;
        out += 3;
        if (which != 0) {
            k++;
            if (k == (u32)which->count) {
                break;
            }
        }
    }
    setVerts(to, dst);
    setPrim(to, 3, total / 3, 0);
    finishVerts(dst);
    release(dst);
}

// Removes the listed triangles (ascending) from a triangle list.
extern "C" void fn_80137C3C(void* self, Geometry* geom, List* which)
{
    if (geom == 0 || which == 0 || geom->primType != 3) {
        return;
    }
    u32 removed = which->count;
    u32 fmt = *format(geom->verts);
    u32 numVerts = geom->verts->count;
    u32 newPrims = geom->primCount - removed;
    void* dst = newVertexArray(self);
    allocVerts(dst, &fmt, numVerts - removed * 3, 0, 0);

    u32 in = geom->start;
    u32 out = 0;
    void* src = geom->verts;
    u32 k = 0;
    for (u32 t = 0; t < geom->primCount; t++) {
        if (k < (u32)which->count && t == (u32)which->data[k]) {
            in += 3;
            k++;
        } else {
            for (u32 c = 0; c < 3; c++) {
                copyVertex(self, src, dst, in++, out++, &fmt);
            }
        }
    }
    setVerts(geom, dst);
    setPrim(geom, 3, newPrims, 0);
    finishVerts(dst);
    release(dst);
}

// Removes the listed strips (ascending) from a strip set.
extern "C" void fn_80137E2C(void* self, Geometry* geom, List* which)
{
    if (geom == 0 || which == 0 || geom->primType != 4 || geom->indices != 0) {
        return;
    }
    u32 removed = which->count;
    u32 fmt = *format(geom->verts);
    u32 numVerts = geom->verts->count;
    for (u32 i = 0; i < removed; i++) {
        numVerts -= primLength(geom, (u32)which->data[i]);
    }
    u32 newPrims = geom->primCount - removed;
    void* dst = newVertexArray(self);
    allocVerts(dst, &fmt, numVerts, 0, 0);

    u32 in = geom->start;
    u32 out = 0;
    void* src = geom->verts;
    u32 k = 0;
    for (u32 s = 0; s < geom->primCount; s++) {
        u32 len = primLength(geom, s);
        if (k < (u32)which->count && s == (u32)which->data[k]) {
            in += len;
            k++;
        } else {
            setPrimLength(geom, s - k, len);
            for (u32 j = 0; j < len; j++) {
                copyVertex(self, src, dst, in++, out++, &fmt);
            }
        }
    }
    setVerts(geom, dst);
    setPrim(geom, 4, newPrims, 0);
    finishVerts(dst);
    release(dst);
}

// Joins all strips of `geom` into one strip with degenerate triangles, stored in *result.
extern "C" void fn_8013809C(void* self, Geometry* geom, Geometry** result)
{
    if (geom == 0 || geom->primType != 4 || geom->indices != 0) {
        return;
    }
    s32 n = geom->primCount;
    if (n <= 1) {
        addRef(geom);
        release(*result);
        *result = geom;
        return;
    }

    List* starts = (List*)fn_8002642C(fn_8005A8B4(self));
    u32 offset = 0;
    for (s32 i = 0; i < n; i++) {
        append(starts, offset);
        offset += primLength(geom, i);
    }

    // even-length strips first
    List* order = (List*)fn_8002642C(fn_8005A8B4(self));
    for (s32 j = 0; j < n; j++) {
        if ((s32)primLength(geom, j) % 2 == 0) {
            fn_800286D8(order, 0, 1, &j);
        } else {
            append(order, j);
        }
    }

    VertexArray* src = geom->verts;
    u32 total = src->count + (n - 1) * 2;
    addRef(src);

    u32 fmt = *format(geom->verts);
    void* dst = newVertexArray(self);
    allocVerts(dst, &fmt, total, 0, 0);

    void* pool = fn_8005A8B4(self);
    release(*result);
    *result = (Geometry*)fn_8009001C(pool);
    setVerts(*result, dst);
    setPrim(*result, 4, 1, 0);
    setPrimLength(*result, 0, total);

    u32 pos = 0;
    bool first = true;
    bool even = true;
    for (s32 k = 0; k < n; k++) {
        u32 strip = (u32)order->data[k];
        s32 len = primLength(geom, strip);
        s32 odd = len % 2;
        s32 begin = (s32)starts->data[strip];
        s32 end = begin + (len - 1);
        if (odd == 0 || even) {
            if (!first) {
                copyVertex(self, dst, dst, pos - 1, pos, &fmt);
                copyVertex(self, src, dst, begin, pos + 1, &fmt);
                pos += 2;
            }
            for (s32 v = begin; v <= end; v++) {
                copyVertex(self, src, dst, v, pos++, &fmt);
            }
            even = odd == 0;
        } else {
            if (!first) {
                copyVertex(self, dst, dst, pos - 1, pos, &fmt);
                copyVertex(self, src, dst, end, pos + 1, &fmt);
                pos += 2;
            }
            for (s32 v = end; v >= begin; v--) {
                copyVertex(self, src, dst, v, pos++, &fmt);
            }
            even = true;
        }
        first = false;
    }
    release(dst);
    release(src);
    release(order);
    release(starts);
}

// Moves the strips shorter than `maxTris` triangles of each strip child into a triangle list.
extern "C" void fn_8013861C(void* self, Group* group, s32 maxTris)
{
    List* children = group->children;
    List* out = (List*)fn_8008829C(fn_8005A8B4(self));
    s32 n = children->count;
    List* shortStrips = (List*)fn_80027298(fn_8005A8B4(self));

    for (s32 i = 0; i < n; i++) {
        Geometry* geom = (Geometry*)asGeometry(children->data[i]);
        if (geom == 0 || geom->indices != 0 || geom->primType != 4) {
            continue;
        }
        shortStrips->count = 0;
        s32 strips = geom->primCount;
        for (s32 s = 0; s < strips; s++) {
            if ((s32)(primLength(geom, s) - 2) < maxTris) {
                append(shortStrips, s);
            }
        }
        if (shortStrips->count > 0) {
            Geometry* tris = (Geometry*)fn_8009001C(fn_8005A8B4(self));
            setPrim(tris, 3, 0, 0);
            VFN(self, 0x64, void (*)(void*, void*, void*, void*))(self, geom, tris, shortStrips);
            VFN(self, 0x58, void (*)(void*, void*, void*))(self, geom, shortStrips);
            if (geom->primCount == 0) {
                removeAt(children, i);
                i--;
                n--;
            }
            fn_8005B9F8(out, tris);
            release(tris);
        }
    }
    fn_8005BA54(children, out);
    release(shortStrips);
    release(out);
}

#define LESS_GREATER(a, b) \
    if ((a) < (b)) {       \
        return 1;          \
    }                      \
    if ((a) > (b)) {       \
        return -1;         \
    }

typedef void (*GetVec)(void*, u32, void*);

// Vertex ordering: compares vertex *pa of the first accessor with *pb of the second.
extern "C" s32 fn_801388CC(u32* pa, u32* pb)
{
    u32 a = *pa;
    u32 b = *pb;
    void* va = lbl_802424E0[0];
    void* vb = lbl_802424E0[1];
    u32 fmt = *format(va);

    if (fmt & 1) {
        Vec3 x, y;
        VFN(va, 0x6C, GetVec)(va, a, &x);
        VFN(vb, 0x6C, GetVec)(vb, b, &y);
        LESS_GREATER(x.x, y.x)
        LESS_GREATER(x.y, y.y)
        LESS_GREATER(x.z, y.z)
    }
    if (fmt & 2) {
        Vec3 x, y;
        VFN(va, 0x78, GetVec)(va, a, &x);
        VFN(vb, 0x78, GetVec)(vb, b, &y);
        LESS_GREATER(x.x, y.x)
        LESS_GREATER(x.y, y.y)
        LESS_GREATER(x.z, y.z)
    }
    if (fmt & 4) {
        u32 x = VFN(va, 0xA0, u32 (*)(void*, u32))(va, a);
        u32 y = VFN(vb, 0xA0, u32 (*)(void*, u32))(vb, b);
        LESS_GREATER(x, y)
    }
    u32 n = (fmt >> 4) & 0xF;
    for (u32 i = 0; i < n; i++) {
        float x = VFN(va, 0xAC, float (*)(void*, u32, u32))(va, i, a);
        float y = VFN(vb, 0xAC, float (*)(void*, u32, u32))(vb, i, b);
        LESS_GREATER(x, y)
    }
    n = (fmt >> 8) & 0xF;
    for (u32 j = 0; j < n; j++) {
        u8 x = VFN(va, 0xB8, u8 (*)(void*, u32, u32))(va, j, a);
        u8 y = VFN(vb, 0xB8, u8 (*)(void*, u32, u32))(vb, j, b);
        LESS_GREATER(x, y)
    }
    n = (fmt >> 16) & 0xF;
    for (u32 k = 0; k < n; k++) {
        Vec2 x, y;
        VFN(va, 0xC0, void (*)(void*, u32, u32, Vec2*))(va, k, a, &x);
        VFN(vb, 0xC0, void (*)(void*, u32, u32, Vec2*))(vb, k, b, &y);
        LESS_GREATER(x.x, y.x)
        LESS_GREATER(x.y, y.y)
    }
    u32 kind = (fmt >> 20) & 3;
    if (kind == 1) {
        float x = VFN(va, 0xCC, float (*)(void*, u32))(va, a);
        float y = VFN(vb, 0xCC, float (*)(void*, u32))(vb, b);
        LESS_GREATER(x, y)
    } else if (kind == 2) {
        Vec2 x, y;
        VFN(va, 0xD4, GetVec)(va, a, &x);
        VFN(vb, 0xD4, GetVec)(vb, b, &y);
        LESS_GREATER(x.x, y.x)
        LESS_GREATER(x.y, y.y)
    }
    if (fmt & 0x800000) {
        Vec3 x, y;
        VFN(va, 0x90, GetVec)(va, a, &x);
        VFN(vb, 0x90, GetVec)(vb, b, &y);
        LESS_GREATER(x.x, y.x)
        LESS_GREATER(x.y, y.y)
        LESS_GREATER(x.z, y.z)
    }
    if (fmt & 0x400000) {
        Vec3 x, y;
        VFN(va, 0x84, GetVec)(va, a, &x);
        VFN(vb, 0x84, GetVec)(vb, b, &y);
        LESS_GREATER(x.x, y.x)
        LESS_GREATER(x.y, y.y)
        LESS_GREATER(x.z, y.z)
    }
    return 0;
}
