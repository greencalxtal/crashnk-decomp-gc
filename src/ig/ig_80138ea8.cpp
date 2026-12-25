// ig unit .text 0x80138EA8-0x8013ADB4
//
// Geometry processing: vertex welding/re-indexing through a hash table, vertex
// format reduction, crease edge extraction (outline geometry) and triangle
// subdivision.

#include "ig/ig_list.h"
#include "fake_tgmath.h"

struct Vec3 {
    float x, y, z;
};

/* Vertex array; slot 0x58 returns a pointer to its format flag word. */
class VertexArray : public igObject {
public:
    void* _08;
    igU32 _0C; /* vertex count */
    void* _10;
    igU32 _14;
};

class IndexArray : public igObject {
public:
    igU8 _08[0xC];
    igS32 _14; /* 0: 16-bit indices, 1: 32-bit */
};

class Geometry : public igObject {
public:
    void* _08;
    VertexArray* _0C;
    IndexArray* _10;
    igS32 _14; /* primitive type: 1 lines, 3 triangles, 4 strips */
    igS32 _18; /* primitive (or strip) count */
};

class GeometrySet : public igObject {
public:
    igU8 _08[0x18];
    igDataList* _20;
};

/* Owns one reference for the scope. */
template <class T>
struct Held {
    T* p;
    Held(T* object) : p(object) {}
    ~Held() {
        if (p)
            p->release();
    }
    void share(T* object) { // p = object, taking a new reference
        if (object)
            object->addRef();
        adopt(object);
    }
    void adopt(T* object) { // p = object, which already carries the reference
        if (p)
            p->release();
        p = object;
    }
};

/* slot = object, taking a new reference. */
template <class T>
static inline void assignRef(T*& slot, T* object) {
    if (object)
        object->addRef();
    if (slot)
        slot->release();
    slot = object;
}

typedef int (*CompareFn)(const igS32* a, const igS32* b);

extern "C" {
int fn_801388CC(const igS32* a, const igS32* b);
void* fn_8002642C(void* pool);
void* fn_80027298(void* pool);
void fn_800281F0(void* self, igS32 used, igS32 size);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void fn_800284A4(void* vec, igS32 index, igS32 elem);
igS32 fn_80028654(igDataList* self, void* key, CompareFn cmp, igS32 start);
void fn_80028808(igDataList* self, igS32 idx, igS32 n);
void fn_800288A4(void* list, igS32 index);
void* fn_8004B0E8(igU32 size);
void fn_8004B2E0(void* p);
igU8 fn_8005A5AC(void* obj, void* meta);
void* fn_8005A8B4(void* self);
void fn_8008E524(void* geometry, void* indices);
void* fn_8009001C(void* pool);
void* fn_800A4C58(void* pool);
void fn_800AD72C(Vec3* out, const Vec3* a, const Vec3* b);
void* fn_800CD860(void* pool);
void* fn_800DE390(void* pool);
void fn_800DE624(igU32* out, const igU32* pa, const igU32* pb);
void fn_800DE698(igU32* out, const igU32* pa, const igU32* pb);
void fn_80136ADC(void* self, void* src, void* dst, igU32 srcIndex, igU32 dstIndex, igU32* format);
double cos(double x);

extern void* lbl_80239490;
extern const Vec3 lbl_80239B40;
extern void* lbl_802424E0[2];    // vertex arrays read by the comparator
extern igDataList* lbl_802424E8; // vertex index list read by the comparator
extern igDataList** lbl_802424EC; // hash table of HASH_SIZE buckets
extern const float lbl_801E7F20; // 0
extern const float lbl_801E7F38; // 1
extern const float lbl_801E7F48; // -1
extern const float lbl_801E7F4C; // pi / 180
}

#define HASH_SIZE 0x2707
#define VF(TYPE, OBJ, OFFSET) ((TYPE)(*(void***)(OBJ))[(OFFSET) / 4])

typedef void* (*GetPtrFn)(void* self);
typedef void (*VoidFn)(void* self);
typedef void (*GetAtFn)(void* self, igU32 i, void* out);
typedef void (*SetAtFn)(void* self, igU32 i, const void* in);
typedef void* (*PtrAtFn)(void* self, igU32 i);
typedef igU32 (*WordAtFn)(void* self, igU32 i);
typedef void (*SetWordFn)(void* self, igU32 i, igU32 value);
typedef void (*CreateFn)(void* self, const void* format, int count, int a, int b);
typedef void (*CreateArrayFn)(void* self, const void* format, int count, igU32 extra, int a);
typedef void (*CreateIndexFn)(void* self, int count, igU32 extra, int wide, int a);
typedef void (*SetPrimFn)(void* self, int type, int count, int a);
typedef void (*SplitFn)(void* self, void* src, VertexArray** verts, IndexArray** indices);
typedef void (*CopyFn)(void* self, void* src, void* dst, void* list);
typedef void (*GrowFn)(void* self, void* geometry, int count);
typedef void (*CopyVertexFn)(void* self, void* src, void* dst, igU32 srcIndex, igU32 dstIndex, igU32* format);
typedef void (*LerpFn)(void* self, void* src, void* dst, igU32 i0, igU32 i1, igU32 out, igU32* format, float t);

static inline igS32* ints(igDataList* list) { return (igS32*)list->_data; }

static inline void setCount(igDataList* list, igS32 n) {
    if (n >= 0) {
        if (n <= list->_capacity)
            list->_count = n;
        else
            fn_800282F4(list, n, 4);
    }
}

static inline void setAt(igDataList* list, igS32 i, igS32 value) {
    if (list->_count != 0 && i >= 0 && i < list->_count)
        ints(list)[i] = value;
}

/* Grows the list by one element and returns its index. */
static inline igS32 grow(igDataList* list, igS32 elementSize) {
    igS32 n = list->_count;
    if (n < list->_capacity)
        list->_count = n + 1;
    else
        fn_800282F4(list, n + 1, elementSize);
    return n;
}

static inline void append(igDataList* list, igS32 value) {
    igS32 n = grow(list, 4);
    ints(list)[n] = value;
}

extern "C" int fn_80138EA8(const igS32* a, const igS32* b) {
    igS32 va = ints(lbl_802424E8)[*a];
    igS32 vb = ints(lbl_802424E8)[*b];
    return fn_801388CC(&va, &vb);
}

extern "C" igS32 fn_80138F00(igS32 index, igDataList* list, void* verts);

extern "C" void fn_801390BC() {
    if (lbl_802424EC != 0) {
        for (int i = 0; i < HASH_SIZE; i++) {
            if (lbl_802424EC[i] != 0)
                lbl_802424EC[i]->release();
        }
        fn_8004B2E0(lbl_802424EC);
    }
    lbl_802424EC = 0;
}

extern "C" igS32 fn_8013915C(igS32 index, igDataList* list, void* verts) {
    append(list, index);
    igS32 last = list->_count - 1;
    igS32 found = fn_80138F00(last, list, verts);
    if (last != found) {
        last = found;
        fn_800288A4(list, list->_count - 1);
    }
    return last;
}

/* Returns the earlier entry of `list` that welds with entry `index`, or
 * records `index` in the hash table and returns it. */
extern "C" igS32 fn_80138F00(igS32 index, igDataList* list, void* verts) {
    if (lbl_802424EC == 0) {
        lbl_802424EC = (igDataList**)fn_8004B0E8(HASH_SIZE * sizeof(igDataList*));
        for (int i = 0; i < HASH_SIZE; i++)
            lbl_802424EC[i] = 0;
    }
    union {
        Vec3 v;
        igS32 w[3];
    } pos;
    VF(GetAtFn, verts, 0x6C)(verts, ints(list)[index], &pos.v);
    igS32 x = pos.w[0], y = pos.w[1], z = pos.w[2];
    igS32 hash = (igS32)((igU32)x << 5) ^ x ^ y ^ z ^ (y >> 5) ^ (z >> 7);
    igS32 slot = hash % HASH_SIZE;
    if (slot < 0)
        slot = -slot;

    igS32 found = -1;
    if (lbl_802424EC[slot] == 0)
        lbl_802424EC[slot] = (igDataList*)fn_8002642C(0);
    else
        found = fn_80028654(lbl_802424EC[slot], &index, fn_80138EA8, 0);
    if (found == -1) {
        append(lbl_802424EC[slot], index);
        return index;
    }
    return ints(lbl_802424EC[slot])[found];
}

/* Indexes every non-indexed geometry of the set. */
extern "C" void fn_80139208(void* self, GeometrySet* set) {
    igDataList* list = set->_20;
    for (int i = 0; i < list->_count; i++) {
        Geometry* geometry = (Geometry*)list->_data[i];
        if (!(geometry && fn_8005A5AC(geometry, lbl_80239490)))
            geometry = 0;
        if (geometry && geometry->_10 == 0 && geometry->_0C && geometry->_0C->_0C) {
            Held<VertexArray> verts(0);
            Held<IndexArray> indices(0);
            VF(SplitFn, self, 0x80)(self, geometry->_0C, &verts.p, &indices.p);
            assignRef(geometry->_0C, verts.p);
            fn_8008E524(geometry, indices.p);
        }
    }
}

/* Welds the vertices of `src` into a new vertex array and index array. */
extern "C" void fn_80139398(void* self, VertexArray* src, igObject** outVerts, igObject** outIndices) {
    igS32 count = src->_0C;
    Held<igDataList> remap((igDataList*)fn_8002642C(fn_8005A8B4(self)));
    setCount(remap.p, count);
    Held<igDataList> unique((igDataList*)fn_8002642C(fn_8005A8B4(self)));
    if (count >= unique.p->_count)
        fn_800281F0(unique.p, count, 4);

    lbl_802424E0[1] = src;
    lbl_802424E0[0] = src;
    lbl_802424E8 = unique.p;
    for (int i = 0; i < count; i++)
        setAt(remap.p, i, fn_8013915C(i, unique.p, src));

    igU32 format = *(igU32*)VF(GetPtrFn, src, 0x58)(src);
    igU32 extra = src->_14;

    void* pool = fn_8005A8B4(self);
    if (*outVerts)
        (*outVerts)->release();
    *outVerts = (igObject*)fn_800DE390(pool);
    VF(CreateArrayFn, *outVerts, 0x54)(*outVerts, &format, unique.p->_count, extra, 0);

    pool = fn_8005A8B4(self);
    if (*outIndices)
        (*outIndices)->release();
    *outIndices = (igObject*)fn_800CD860(pool);
    if (unique.p->_count < 0x10000) {
        VF(CreateIndexFn, *outIndices, 0x50)(*outIndices, count, extra, 0, 0);
        for (int i = 0; i < count; i++)
            VF(SetWordFn, *outIndices, 0x68)(*outIndices, i, (igU16)ints(remap.p)[i]);
    } else {
        VF(CreateIndexFn, *outIndices, 0x50)(*outIndices, count, extra, 1, 0);
        for (int i = 0; i < count; i++)
            VF(SetWordFn, *outIndices, 0x6C)(*outIndices, i, ints(remap.p)[i]);
    }

    for (int j = 0; j < unique.p->_count; j++)
        fn_80136ADC(self, src, *outVerts, ints(unique.p)[j], j, &format);
    VF(VoidFn, *outVerts, 0xB0)(*outVerts);
    fn_801390BC();
}

extern "C" void* fn_80139704(void* self, void* arg) {
    typedef void* (*Fn)(void*, void*, int);
    return VF(Fn, self, 0x50)(self, arg, 0x7FFFFFFF);
}

static inline igU32 nibble(igU32 word, int shift) { return (word >> shift) & 0xF; }

/* min(current, limit), but never below `floor`. */
static inline igU32 clampCount(igU32 current, igU32 limit, igU32 floor) {
    igU32 low = current < limit ? current : limit;
    if (low > floor)
        return low;
    return floor;
}

/* Rebuilds the vertex array of `geometry` in the format
 * (format & maxFormat) | minFormat, with the three counts clamped. */
extern "C" void fn_80139738(void* self, Geometry* geometry, const igU32* minFormat, const igU32* maxFormat) {
    if (geometry == 0)
        return;
    igU32 format = *(igU32*)VF(GetPtrFn, geometry->_0C, 0x58)(geometry->_0C);
    igU32 units = clampCount(nibble(format, 16), nibble(*maxFormat, 16), nibble(*minFormat, 16));
    igU32 weights = clampCount(nibble(format, 4), nibble(*maxFormat, 4), nibble(*minFormat, 4));
    igU32 matrices = clampCount(nibble(format, 8), nibble(*maxFormat, 8), nibble(*minFormat, 8));

    igU32 masked, merged;
    fn_800DE698(&masked, &format, maxFormat);
    fn_800DE624(&merged, &masked, minFormat);
    merged = (merged & ~0x000F0000) | (units << 16);
    merged = (merged & ~0x000000F0) | (weights << 4);
    merged = (merged & ~0x00000F00) | (matrices << 8);
    if (merged == format)
        return;

    VertexArray* src = geometry->_0C;
    igU32 count = src->_0C;
    igU32 extra = src->_14;
    Held<VertexArray> dst((VertexArray*)fn_800DE390(fn_8005A8B4(self)));
    VF(CreateArrayFn, dst.p, 0x54)(dst.p, &merged, count, extra, 0);

    igU32 copyFormat;
    fn_800DE698(&copyFormat, &format, maxFormat);
    for (igU32 i = 0; i < count; i++)
        VF(CopyVertexFn, self, 0x60)(self, src, dst.p, i, i, &copyFormat);
    VF(VoidFn, dst.p, 0xB0)(dst.p);
    assignRef(geometry->_0C, dst.p);
}

#pragma dont_inline on
/* Toggles the edge (a, b): a second sighting removes it, unless the faces on
 * both sides differ by more than the crease angle. */
extern "C" void fn_801399D0(igDataList* edges, igDataList* normals, igS32 a, igS32 b, const Vec3* normal, float minDot) {
    if (a > b) {
        igS32 t = a;
        a = b;
        b = t;
    }
    igS32 n = edges->_count;
    for (int i = 0; i < n; i += 2) {
        if (a == ints(edges)[i] && b == ints(edges)[i + 1]) {
            if (normals == 0) {
                fn_80028808(edges, i, 2);
                return;
            }
            igS32 k = i / 2;
            const Vec3* other = &((Vec3*)normals->_data)[k];
            if (other->x * normal->x + other->y * normal->y + other->z * normal->z >= minDot) {
                fn_80028808(edges, i, 2);
                fn_800284A4(normals, k, sizeof(Vec3));
                return;
            }
        }
    }
    append(edges, a);
    append(edges, b);
    if (normals != 0) {
        igS32 count = grow(normals, sizeof(Vec3));
        ((Vec3*)normals->_data)[count] = *normal;
    }
}

#pragma dont_inline reset

/* Unnormalised face normal of the triangle (i0, i1, i2). */
extern "C" void fn_80139BB8(Vec3* out, void* verts, igS32 i0, igS32 i1, igS32 i2) {
    Vec3 p0, p1, p2;
    VF(GetAtFn, verts, 0x6C)(verts, i0, &p0);
    VF(GetAtFn, verts, 0x6C)(verts, i1, &p1);
    VF(GetAtFn, verts, 0x6C)(verts, i2, &p2);
    Vec3 e1, e2;
    e1.x = p1.x - p0.x;
    e1.y = p1.y - p0.y;
    e1.z = p1.z - p0.z;
    e2.x = p2.x - p0.x;
    e2.y = p2.y - p0.y;
    e2.z = p2.z - p0.z;
    fn_800AD72C(out, &e1, &e2);
}

/* A zero-length normal is scaled by 1/0, as in retail. */
static inline void faceNormal(Vec3* normal, void* verts, igS32 a, igS32 b, igS32 c) {
    fn_80139BB8(normal, verts, a, b, c);
    float length = sqrtf(normal->x * normal->x + normal->y * normal->y + normal->z * normal->z);
    float inv = lbl_801E7F38 / length;
    normal->x *= inv;
    normal->y *= inv;
    normal->z *= inv;
}

/* The caller has checked that the index type is 0 or 1. */
static inline igS32 indexAt(IndexArray* indices, igS32 i) {
    if (indices->_14 == 0)
        return (igU16)VF(WordAtFn, indices, 0x74)(indices, i);
    return VF(WordAtFn, indices, 0x78)(indices, i);
}

/* Builds the outline (line list) geometry of `geometry`: open edges plus, when
 * creaseAngle >= 0 degrees, edges sharper than that angle. `offset` pushes the
 * lines out along the vertex normals. */
extern "C" Geometry* fn_80139CAC(void* self, Geometry* geometry, float offset, float creaseAngle) {
    Held<VertexArray> verts(0);
    Held<IndexArray> indices(0);
    if (geometry->_10 == 0) {
        VF(SplitFn, self, 0x80)(self, geometry->_0C, &verts.p, &indices.p);
    } else {
        verts.share(geometry->_0C);
        indices.share(geometry->_10);
    }
    igU32* format = (igU32*)VF(GetPtrFn, verts.p, 0x58)(verts.p);
    igS32 count = geometry->_18;
    Held<igDataList> edges((igDataList*)fn_8002642C(fn_8005A8B4(self)));
    Held<igDataList> normals(0);
    float minDot = lbl_801E7F48;
    if (creaseAngle >= lbl_801E7F20) {
        void* pool = fn_8005A8B4(self);
        normals.adopt((igDataList*)fn_800A4C58(pool));
        minDot = (float)cos(lbl_801E7F4C * creaseAngle);
    }
    Vec3 normal = lbl_80239B40;

    if (geometry->_14 == 3) {
        igS32 end = count * 3;
        for (int i = 0; i < end; i += 3) {
            igS32 a = 0, b = 0, c = 0;
            if (indices.p->_14 == 0 || indices.p->_14 == 1) {
                a = indexAt(indices.p, i);
                b = indexAt(indices.p, i + 1);
                c = indexAt(indices.p, i + 2);
            }
            if (a != b && b != c && c != a && creaseAngle >= lbl_801E7F20)
                faceNormal(&normal, verts.p, a, b, c);
            fn_801399D0(edges.p, normals.p, a, b, &normal, minDot);
            fn_801399D0(edges.p, normals.p, b, c, &normal, minDot);
            fn_801399D0(edges.p, normals.p, c, a, &normal, minDot);
        }
    } else if (geometry->_14 == 4) {
        igS32 strips = geometry->_18;
        igS32 base = 0;
        for (int s = 0; s < strips; s++) {
            igS32 length = VF(WordAtFn, geometry, 0x98)(geometry, s);
            for (int j = 2; j < length; j++) {
                int odd = j % 2;
                igS32 a = 0, b = 0, c = 0;
                if (indices.p->_14 == 0 || indices.p->_14 == 1) {
                    a = indexAt(indices.p, base + j - (odd ? 1 : 2));
                    b = indexAt(indices.p, base + j - (odd ? 2 : 1));
                    c = indexAt(indices.p, base + j);
                }
                if (creaseAngle >= lbl_801E7F20)
                    faceNormal(&normal, verts.p, a, b, c);
                fn_801399D0(edges.p, normals.p, a, b, &normal, minDot);
                fn_801399D0(edges.p, normals.p, b, c, &normal, minDot);
                fn_801399D0(edges.p, normals.p, c, a, &normal, minDot);
            }
            base += length;
        }
    }

    igS32 n = edges.p->_count;
    if (n == 0)
        return 0;

    igU32 lineFormat = 5; // position | colour
    Held<VertexArray> lines((VertexArray*)fn_800DE390(fn_8005A8B4(self)));
    VF(CreateArrayFn, lines.p, 0x54)(lines.p, &lineFormat, n, 0, 0);
    if (!(*format & 2)) {
        for (int i = 0; i < edges.p->_count; i++) {
            VF(SetWordFn, lines.p, 0x98)(lines.p, i, 0xFF000000);
            void* position = VF(PtrAtFn, verts.p, 0x70)(verts.p, ints(edges.p)[i]);
            VF(SetAtFn, lines.p, 0x68)(lines.p, i, position);
        }
    } else {
        for (int i = 0; i < edges.p->_count; i++) {
            VF(SetWordFn, lines.p, 0x98)(lines.p, i, 0xFF000000);
            Vec3* position = (Vec3*)VF(PtrAtFn, verts.p, 0x70)(verts.p, ints(edges.p)[i]);
            Vec3* dir = (Vec3*)VF(PtrAtFn, verts.p, 0x7C)(verts.p, ints(edges.p)[i]);
            Vec3 v;
            v.x = offset * dir->x;
            v.y = offset * dir->y;
            v.z = offset * dir->z;
            v.x += position->x;
            v.y += position->y;
            v.z += position->z;
            VF(SetAtFn, lines.p, 0x68)(lines.p, i, &v);
        }
    }

    Geometry* result = (Geometry*)fn_8009001C(0);
    assignRef(result->_0C, lines.p);
    VF(SetPrimFn, result, 0x90)(result, 1, n / 2, 0);
    return result;
}

extern "C" void fn_8013A820(void* self, Geometry* geometry, int triangles) {
    Held<Geometry> copy((Geometry*)fn_8009001C(fn_8005A8B4(self)));
    VF(SetPrimFn, copy.p, 0x90)(copy.p, 3, triangles, 0);
    void* format = VF(GetPtrFn, geometry->_0C, 0x58)(geometry->_0C);
    VF(CreateFn, copy.p, 0x74)(copy.p, format, triangles * 3, 0, 0);
    VF(CopyFn, self, 0x68)(self, copy.p, geometry, 0);
}

/* Splits the triangle starting at vertex `first` of an unindexed triangle list
 * into three, at parameters t0..t2 along its edges. */
extern "C" void fn_8013A900(void* self, Geometry* geometry, igU32 first, float t0, float t1, float t2) {
    if (geometry->_10 != 0)
        return;
    igU32 n = geometry->_0C->_0C;
    igU32 total = n + 9;
    igU32 format = *(igU32*)VF(GetPtrFn, geometry->_0C, 0x58)(geometry->_0C);

    Held<Geometry> result((Geometry*)fn_8009001C(fn_8005A8B4(self)));
    VF(SetPrimFn, result.p, 0x90)(result.p, 3, 0, 0);
    VF(CreateFn, result.p, 0x74)(result.p, &format, 0, 0, 0);

    Held<igDataList> keep((igDataList*)fn_80027298(fn_8005A8B4(self)));
    igU32 triangles = n / 3;
    setCount(keep.p, triangles);
    for (igU32 i = 0; i < triangles; i++)
        setAt(keep.p, i, i);
    fn_800288A4(keep.p, first / 3);
    VF(CopyFn, self, 0x68)(self, geometry, result.p, keep.p);
    VF(GrowFn, self, 0xA4)(self, result.p, 4);

    VertexArray* src = geometry->_0C;
    VertexArray* dst = result.p->_0C;
    VF(LerpFn, self, 0x98)(self, src, dst, first, first + 1, n - 3, &format, t0);
    VF(LerpFn, self, 0x98)(self, src, dst, first + 1, first + 2, n - 2, &format, t1);
    VF(LerpFn, self, 0x98)(self, src, dst, first + 2, first, n - 1, &format, t2);

    VF(CopyVertexFn, self, 0x60)(self, dst, dst, n - 3, n, &format);
    VF(CopyVertexFn, self, 0x60)(self, src, dst, first + 1, n + 1, &format);
    VF(CopyVertexFn, self, 0x60)(self, dst, dst, n - 2, n + 2, &format);
    VF(CopyVertexFn, self, 0x60)(self, dst, dst, n - 2, n + 3, &format);
    VF(CopyVertexFn, self, 0x60)(self, src, dst, first + 2, n + 4, &format);
    VF(CopyVertexFn, self, 0x60)(self, dst, dst, n - 1, n + 5, &format);
    VF(CopyVertexFn, self, 0x60)(self, dst, dst, n - 1, n + 6, &format);
    VF(CopyVertexFn, self, 0x60)(self, src, dst, first, n + 7, &format);
    VF(CopyVertexFn, self, 0x60)(self, dst, dst, n - 3, n + 8, &format);

    assignRef(geometry->_0C, dst);
    VF(SetPrimFn, geometry, 0x90)(geometry, 3, total / 3, 0);
    VF(VoidFn, dst, 0xB0)(dst);
}
