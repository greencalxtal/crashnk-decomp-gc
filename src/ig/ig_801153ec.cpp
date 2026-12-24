// Engine unit .text 0x801153EC..0x80116154: intersection traversal of one
// node (fn_801153EC) and the next hit triangle of one geometry
// (fn_801158B0). Flags: cflags_engine (GC/2.7).

#include "fake_tgmath.h"
#include "ig/ig_object.h"

struct Ref : igRef<igObject> {
    Ref& operator=(const Ref& o) {
        igObject* p = o._p;
        if (p)
            p->addRef();
        if (_p)
            _p->release();
        _p = p;
        return *this;
    }
};

struct ObjList {
    void* vt;
    igU32 refCount;
    igS32 _08; // count
    igS32 _0C;
    void** _10; // data
};

struct Matrix {
    igU8 _[0x40];
};

struct MatrixStack {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    Matrix* _10;
};

struct Shapes {
    igU8 _00[8];
    void* _08;     // bound volume handed to fn_800B0F94
    ObjList* _0C;  // segments / spheres
    ObjList* _10;  // per segment data
};

struct Vec3 {
    float x, y, z;
};

struct Hit {
    igS32 type;
    Shapes* shapes;
    void* _08;
    Matrix* matrix;
};

struct HitBound : Hit { // type 1
    void* item;
};

struct HitSegment : Hit { // type 4
    float* item;
    float distance;
    Vec3 world;
    Vec3 point;
    Vec3 normal;
    igU32 nodeIndex;
    igS32 prim;
    igS32 vertex;
};

struct Node {
    igU8 _00[0x0C];
    void* _0C; // geometry object, 0 for a node without one
    igU8 _10[0x10];
    ObjList* _20; // children
};

struct Self;
typedef igS32 (*HitFn)(Self*, Node*, Hit*);

struct Self {
    igU8 _00[0x20];
    MatrixStack* _20;
    void* _24;
    Shapes* _28;
    igU32 _2C; // 1: bounds, 2: volumes, 4: segments
    HitFn _30;
    ObjList* _34;
    void* _38;
};

struct VertexDesc {
    void* _00[4];
    igU8* data;   // 0x10
    igS32 size; // 0x14
    void* _18;
};

#define VF(o, off) ((*(void***)(o))[(off) / 4])

extern "C" {
extern void* lbl_802408A8;
extern void* lbl_8023F840;
extern void* lbl_80239480;
extern void* lbl_80239488;
extern void* lbl_80239490;
extern void* lbl_80239990;
igU8 fn_8005A5AC(void* obj, void* meta);
void fn_8005A488(void* dst, void* src, igS32 flag);
void fn_800B11C4(void* obj, Matrix* m);
igU8 fn_800B0F94(void* volume, void* obj);
igU8 fn_800B1010(void* obj, void* volume);
void fn_800A82D4(float* det, Matrix* out, Matrix* in);
void fn_800AB954(void* obj, Matrix* m);
void fn_800AD8E4(Vec3* dst, Vec3* src, Matrix* m);
void fn_800D84A4(VertexDesc* desc);
Ref fn_800FAA94(void* geometry);
void* fn_800D9D18(void* attrs, igS32 type, igS32 index);
Ref fn_80116154(void* geometry);
float fn_800A2648(void* ray, igU8* a, igU8* b, igU8* c, Vec3* point, Vec3* normal, void* data);
igU8 fn_801158B0(Self* self, void* obj, void* ray, Vec3* point, Vec3* normal, igS32* prim,
               igS32* vertex, void* data, igU8 resume);
}

extern "C" igS32 fn_801153EC(Self* self, Node* node) {
    void* geom = node->_0C;
    void* current = geom;
    if (geom == 0)
        return 0;

    if (self->_20->_08 > 1) {
        ObjList* r = (ObjList*)((void* (*)(void*))VF(geom, 0x4C))(geom);
        void* scratch = self->_34->_10[r->_08];
        fn_8005A488(scratch, geom, 1);
        fn_800B11C4(scratch, &self->_20->_10[self->_20->_08 - 1]);
        current = scratch;
    }

    if (self->_2C & 1) {
        if (!fn_800B0F94(self->_28->_08, current))
            return 1;
        HitBound hit;
        hit.type = 1;
        hit._08 = self->_24;
        hit.matrix = &self->_20->_10[self->_20->_08 - 1];
        hit.item = 0;
        hit.shapes = self->_28;
        igS32 r = self->_30(self, node, &hit);
        if (r != 0)
            return r;
    }

    if ((self->_2C & 2) &&
        (fn_8005A5AC(node, lbl_802408A8) || fn_8005A5AC(node, lbl_8023F840))) {
        ObjList* volumes = self->_28->_0C;
        igU8 any = 0;
        igU32 count = volumes->_08;
        for (igU32 i = 0; i < count; i++) {
            void* volume = volumes->_10[i];
            if (fn_800B1010(current, volume)) {
                HitBound hit;
                hit.type = 2;
                any = 1;
                hit._08 = self->_24;
                hit.matrix = &self->_20->_10[self->_20->_08 - 1];
                hit.item = volume;
                hit.shapes = self->_28;
                igS32 r = self->_30(self, node, &hit);
                if (r != 0)
                    return r;
            }
        }
        if (!any)
            return 1;
    }

    if ((self->_2C & 4) && fn_8005A5AC(node, lbl_802408A8)) {
        igS32 depth = self->_20->_08;
        Matrix* matrix = &self->_20->_10[depth - 1];
        float det;
        Matrix inverse;
        if (depth > 1)
            fn_800A82D4(&det, &inverse, matrix);
        ObjList* children = node->_20;
        ObjList* segments = self->_28->_0C;
        igU32 childCount = children->_08;
        igU32 segmentCount = segments->_08;
        HitSegment hit;
        for (igU32 i = 0; i < segmentCount; i++) {
            void* ray = segments->_10[i];
            void* data = self->_28->_10->_10[i];
            if (self->_20->_08 > 1) {
                fn_8005A488(self->_38, ray, 1);
                fn_800AB954(self->_38, &inverse);
                ray = self->_38;
            }
            for (igU32 j = 0; j < childCount; j++) {
                void* child = children->_10[j];
                if (fn_8005A5AC(child, lbl_80239490) || fn_8005A5AC(child, lbl_80239488)) {
                    hit.prim = -1;
                    hit.vertex = -1;
                    while (fn_801158B0(self, child, ray, &hit.point, &hit.normal, &hit.prim,
                                       &hit.vertex, data, 1)) {
                        float* item = (float*)segments->_10[i];
                        hit.type = 4;
                        hit._08 = self->_24;
                        hit.nodeIndex = j;
                        hit.matrix = matrix;
                        hit.item = item;
                        hit.shapes = self->_28;
                        fn_800AD8E4(&hit.world, &hit.point, matrix);
                        float dx = item[2] - hit.world.x;
                        float dy = item[3] - hit.world.y;
                        float dz = item[4] - hit.world.z;
                        hit.distance = sqrtf(dx * dx + dy * dy + dz * dz);
                        igS32 r = self->_30(self, node, &hit);
                        if (r != 0)
                            return r;
                    }
                }
            }
        }
    }
    return 0;
}

static inline void* isA(void* obj, void* meta) {
    if (obj && fn_8005A5AC(obj, meta))
        return obj;
    return 0;
}

struct Geometry {
    igU8 _00[0x0C];
    void* _0C;     // vertex array
    void* _10;     // index array
    igS32 _14;     // primitive type: 3 list, 4 strip
    igU32 _18;       // primitive count
    igS32 _1C;     // first vertex
    igS32 _20;     // first vertex of the second geometry class
};

extern "C" igU8 fn_801158B0(Self*, void* obj, void* ray, Vec3* point, Vec3* normal, igS32* prim,
                          igS32* vertex, void* data, igU8 resume) {
    Geometry* a = (Geometry*)isA(obj, lbl_80239480);
    Geometry* b = a ? 0 : (Geometry*)isA(obj, lbl_80239488);
    igU8 found = 0;
    Ref indexArray;
    igU16* indices = 0;
    Ref lengths;
    VertexDesc desc;
    fn_800D84A4(&desc);
    igU8* verts;
    igS32 stride;
    igS32 base;
    igU32 primCount;
    igS32 type;

    if (a) {
        igU32 format = *((igU32* (*)(void*))VF(a->_0C, 0x58))(a->_0C);
        if (((format >> 8) & 0xF) || ((format >> 4) & 0xF))
            return 0;
        base = a->_1C;
        primCount = a->_18;
        type = a->_14;
        desc._00[1] = 0;
        desc._00[0] = 0;
        desc._00[2] = 0;
        desc._00[3] = 0;
        ((void (*)(void*, VertexDesc*, igS32))VF(a->_0C, 0x60))(a->_0C, &desc, 0);
        verts = desc.data;
        stride = desc.size;
        if (a->_10) {
            indices = ((igU16* (*)(void*, igS32, igS32, igS32))VF(a->_10, 0x58))(a->_10, 0, 0, -1);
            indexArray = *(Ref*)&a->_10;
        }
        lengths = ((Ref (*)(void*))VF(a, 0xA0))(a);
    } else if (b) {
        {
            Ref attrs = fn_800FAA94(b);
            if (fn_800D9D18(attrs._p, 6, 0) || fn_800D9D18(attrs._p, 5, 0))
                return 0;
            base = b->_20;
            primCount = b->_1C;
            type = b->_18;
            ((void (*)(void*, igS32))VF(b->_0C, 0x58))(b->_0C, 0);
            void* positions =
                isA(((Geometry*)fn_800D9D18(attrs._p, 1, 0))->_0C, lbl_80239990);
            verts = *(igU8**)((igU8*)positions + 0x10);
            stride = 0xC;
            if (fn_80116154(b)._p) {
                {
                    Ref t = fn_80116154(b);
                    indices =
                        ((igU16* (*)(void*, igS32, igS32, igS32))VF(t._p, 0x58))(t._p, 0, 0, -1);
                }
                indexArray = fn_80116154(b);
            }
            // Retail calls this on `a`, which is always null on this path.
            lengths = ((Ref (*)(void*))VF(a, 0xA0))(a);
        }
    } else {
        return 0;
    }

    if (!resume || *prim == -1 || *vertex == -1) {
        *prim = -1;
        *vertex = -1;
    }

    igS32 step;
    igU8 supported = 1;
    switch (type) {
    case 3:
        step = 3;
        break;
    case 4:
        step = 1;
        break;
    default:
        supported = 0;
        step = 0;
        break;
    }

    if (supported) {
        void* list = lengths._p;
        igU32 v = 0;
        for (igU32 p = 0; p < primCount; p++) {
            igS32 n = list ? ((igS32 (*)(void*, igU32))VF(list, 0x60))(list, p) - 2 : 0;
            do {
                igS32 i0 = indices ? indices[v] : v;
                igS32 i1 = indices ? indices[v + 1] : v + 1;
                igS32 i2 = indices ? indices[v + 2] : v + 2;
                float t = fn_800A2648(ray, verts + (base + i0) * stride,
                                    verts + (base + i1) * stride, verts + (base + i2) * stride,
                                    point, normal, data);
                if (t >= 0.0f &&
                    ((igS32)p > *prim || ((igS32)p == *prim && (igS32)v > *vertex))) {
                    *prim = p;
                    found = 1;
                    *vertex = v;
                    break;
                }
                n -= step;
                v += step;
            } while (n > 0);
            if (found)
                break;
            if (list)
                v += 2;
        }
    }

    if (a)
        ((void (*)(void*, VertexDesc*, igS32))VF(a->_0C, 0x64))(a->_0C, &desc, 1);
    if (indices)
        ((void (*)(void*, igU16*, igS32, igS32, igS32))VF(indexArray._p, 0x60))(indexArray._p,
                                                                           indices, 1, 0, -1);
    return found;
}
