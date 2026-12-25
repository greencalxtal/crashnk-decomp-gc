// ig unit .text 0x800DB0A0-0x800DCB58: per-vertex accessors of a vertex array.
// Its channel list (+0xC) holds one entry (+0x10 type, +0x14 index, +0xC data
// list, +0x18 elements per vertex) per channel; the data list's meta class
// selects the element layout. Types: 1/3/7/8 vectors, 2 colour, 4 texcoord,
// 5 weights, 6 bone indices, 9 float or Vec2.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off, type) ((type)((*(void***)(obj))[(off) / 4]))

struct Vec2 {
    igF32 x, y;
    void set(igF32 a, igF32 b) { x = a; y = b; }
};
struct Vec3 {
    igF32 x, y, z;
    void set(igF32 a, igF32 b, igF32 c) { x = a; y = b; z = c; }
};
struct Vec4 {
    igF32 x, y, z, w;
    void set(igF32 a, igF32 b, igF32 c, igF32 d) { x = a; y = b; z = c; w = d; }
};
struct Byte3 {
    igU8 v[3];
    void set(igU8 a, igU8 b, igU8 c) { v[0] = a; v[1] = b; v[2] = c; }
};
struct Byte4 {
    igU8 v[4];
    void set(igU8 a, igU8 b, igU8 c, igU8 d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
};

template <class T>
struct List : igObject {
    igS32 count; // 0x08
    igS32 cap;   // 0x0C
    T* data;     // 0x10
};

struct Entry : igObject {
    igU8 _08[4];
    igObject* list; // 0x0C
    igS32 type;     // 0x10
    igU32 index;    // 0x14
    igS32 stride;   // 0x18
};

extern "C" {
extern void* lbl_80232AA8; /* byte list */
extern void* lbl_80232AB0; /* float list */
extern void* lbl_80232B20; /* packed colour (word) list */
extern void* lbl_80239938; /* Vec2 list */
extern void* lbl_80239990; /* Vec3 list */
extern void* lbl_802399B8; /* 3-byte list */
extern void* lbl_802399C8; /* Vec4 list */
extern void* lbl_802399D0; /* 4-byte list */
igU8 fn_8005A5AC(void* obj, void* meta);
void* fn_8005A8B4(void* self);
void fn_800AE3C0(Vec4* out, igS32 format, igU32 src);
igU32 fn_800AE070(void* vec, igS32 format);
void* fn_800D9D18(void* attrs, igS32 type, igS32 index);
igU8 fn_800DCDCC(void* entry);
igU8 fn_800DCEB0(void* entry);
igObject* fn_800DDA10(void* pool);
}

#pragma auto_inline off

static inline Entry* entryOf(void* self, igS32 type, igS32 index) {
    return (Entry*)fn_800D9D18(FLD(void*, self, 0xC), type, index);
}

static inline igObject* castTo(igObject* p, void*& meta) {
    if (!(p && fn_8005A5AC(p, meta)))
        p = 0;
    return p;
}

static inline int isA(igObject* list, void* meta) {
    return meta == list->getMeta();
}

extern "C" void fn_800DB0A0(void* self, igS32 flags) {
    igS32 usage = 0;
    if (flags & 1)
        usage = 2;
    if (FLD(void*, self, 0xC)) {
        void* buffer = FLD(void*, FLD(void*, self, 0xC), 0x14);
        if (buffer) {
            FLD(igS32, buffer, 0x18) = usage;
        } else {
            igRef<igObject> made;
            made._p = fn_800DDA10(fn_8005A8B4(self));
            if (made._p) {
                FLD(igS32, made._p, 0x18) = usage;
                void* array = FLD(void*, self, 0xC);
                if (made._p)
                    made._p->addRef();
                if (FLD(igObject*, array, 0x14))
                    FLD(igObject*, array, 0x14)->release();
                FLD(igObject*, array, 0x14) = made._p;
            }
        }
    }
}

extern "C" igS32 fn_800DB184(void* self) {
    igS32 result = 0;
    void* array = FLD(void*, self, 0xC);
    if (array) {
        void* buffer = FLD(void*, array, 0x14);
        if (buffer && FLD(igS32, buffer, 0x18) == 2)
            result = 1;
    }
    return result;
}

/* set / get / address of one element of a Vec3 channel */
#define VEC3_CHANNEL(setFn, getFn, ptrFn, type)                                              \
    extern "C" void setFn(void* self, igS32 i, Vec3* v) {                                \
        List<Vec3>* l = (List<Vec3>*)castTo(entryOf(self, type, 0)->list, lbl_80239990); \
        if (l->count && i >= 0 && i < l->count)                                        \
            l->data[i].set(v->x, v->y, v->z);                                          \
    }                                                                                  \
    extern "C" void getFn(void* self, igS32 i, Vec3* out) {                              \
        List<Vec3>* l = (List<Vec3>*)castTo(entryOf(self, type, 0)->list, lbl_80239990); \
        Vec3* v = &l->data[i];                                                         \
        out->x = v->x;                                                                 \
        out->y = v->y;                                                                 \
        out->z = v->z;                                                                 \
    }                                                                                  \
    extern "C" Vec3* ptrFn(void* self, igS32 i) {                                        \
        List<Vec3>* l = (List<Vec3>*)castTo(entryOf(self, type, 0)->list, lbl_80239990); \
        return &l->data[i];                                                            \
    }

VEC3_CHANNEL(fn_800DB1B4, fn_800DB268, fn_800DB300, 1)
VEC3_CHANNEL(fn_800DB37C, fn_800DB430, fn_800DB4C8, 3)
VEC3_CHANNEL(fn_800DB544, fn_800DB5F8, fn_800DB690, 7)
VEC3_CHANNEL(fn_800DB70C, fn_800DB7C0, fn_800DB858, 8)

extern "C" void fn_800DB8D4(void* self, igS32 i, igU32 color) {
    Entry* e = entryOf(self, 2, 0);
    if (isA(e->list, lbl_80232B20)) {
        List<igU32>* l = (List<igU32>*)e->list;
        if (l->count && i >= 0 && i < l->count)
            l->data[i] = color;
    } else if (isA(e->list, lbl_802399D0)) {
        List<Byte4>* l = (List<Byte4>*)e->list;
        if (l->count && i >= 0 && i < l->count) {
            Byte4* c = (Byte4*)&color;
            l->data[i].set(c->v[0], c->v[1], c->v[2], c->v[3]);
        }
    }
}

extern "C" void fn_800DB9E4(void* self, igS32 i, Vec4* v) {
    Entry* e = entryOf(self, 2, 0);
    if (isA(e->list, lbl_80232B20)) {
        List<igU32>* l = (List<igU32>*)e->list;
        igU32 color = fn_800AE070(v, 1);
        if (l->count && i >= 0 && i < l->count)
            l->data[i] = color;
    } else if (isA(e->list, lbl_802399D0)) {
        List<Byte4>* l = (List<Byte4>*)e->list;
        igU32 color = fn_800AE070(v, 1);
        if (l->count && i >= 0 && i < l->count) {
            Byte4* c = (Byte4*)&color;
            l->data[i].set(c->v[0], c->v[1], c->v[2], c->v[3]);
        }
    }
}

extern "C" igU32 fn_800DBB0C(void* self, igS32 i) {
    Entry* e = entryOf(self, 2, 0);
    if (isA(e->list, lbl_80232B20))
        return ((List<igU32>*)e->list)->data[i];
    else if (isA(e->list, lbl_802399D0))
        return ((List<igU32>*)e->list)->data[i];
    return 0;
}

extern "C" void fn_800DBBC4(void* self, igS32 i, Vec4* out) {
    Entry* e = entryOf(self, 2, 0);
    if (isA(e->list, lbl_80232B20))
        fn_800AE3C0(out, 1, ((List<igU32>*)e->list)->data[i]);
    else if (isA(e->list, lbl_802399D0))
        fn_800AE3C0(out, 1, ((List<igU32>*)e->list)->data[i]);
}

extern "C" void fn_800DBC90(void* self, igS32 i, igS32 vertex, igF32 value) {
    Entry* e = entryOf(self, 5, 0);
    if (isA(e->list, lbl_80232AB0)) {
        igS32 n = i + vertex * e->stride;
        List<igF32>* l = (List<igF32>*)e->list;
        if (l->count && n >= 0 && n < l->count)
            l->data[n] = value;
    } else if (isA(e->list, lbl_80239938)) {
        List<Vec2>* l = (List<Vec2>*)e->list;
        Vec2 t;
        t.set(l->data[vertex].x, l->data[vertex].y);
        (&t.x)[i] = value;
        if (l->count && vertex >= 0 && vertex < l->count)
            l->data[vertex].set(t.x, t.y);
    } else if (isA(e->list, lbl_80239990)) {
        List<Vec3>* l = (List<Vec3>*)e->list;
        Vec3 t;
        t.set(l->data[vertex].x, l->data[vertex].y, l->data[vertex].z);
        (&t.x)[i] = value;
        if (l->count && vertex >= 0 && vertex < l->count)
            l->data[vertex].set(t.x, t.y, t.z);
    } else if (isA(e->list, lbl_802399C8)) {
        List<Vec4>* l = (List<Vec4>*)e->list;
        Vec4 t;
        t.set(l->data[vertex].x, l->data[vertex].y, l->data[vertex].z, l->data[vertex].w);
        (&t.x)[i] = value;
        if (l->count && vertex >= 0 && vertex < l->count)
            l->data[vertex].set(t.x, t.y, t.z, t.w);
    }
}

extern "C" igF32 fn_800DBEF8(void* self, igS32 i, igS32 vertex) {
    Entry* e = entryOf(self, 5, 0);
    if (isA(e->list, lbl_80232AB0)) {
        return ((List<igF32>*)e->list)->data[i + vertex * e->stride];
    } else if (isA(e->list, lbl_80239938)) {
        Vec2* s = &((List<Vec2>*)e->list)->data[vertex];
        Vec2 t;
        t.set(s->x, s->y);
        return (&t.x)[i];
    } else if (isA(e->list, lbl_80239990)) {
        Vec3* s = &((List<Vec3>*)e->list)->data[vertex];
        Vec3 t;
        t.set(s->x, s->y, s->z);
        return (&t.x)[i];
    } else if (isA(e->list, lbl_802399C8)) {
        Vec4* s = &((List<Vec4>*)e->list)->data[vertex];
        Vec4 t;
        t.set(s->x, s->y, s->z, s->w);
        return (&t.x)[i];
    }
    return 0.0f;
}

extern "C" void fn_800DC0A0(void* self, igS32 i, igS32 vertex, igU8 value) {
    Entry* e = entryOf(self, 6, 0);
    if (isA(e->list, lbl_80232AA8)) {
        igS32 n = i + vertex * e->stride;
        List<igU8>* l = (List<igU8>*)e->list;
        if (l->count && n >= 0 && n < l->count)
            l->data[n] = value;
    } else if (isA(e->list, lbl_802399B8)) {
        List<Byte3>* l = (List<Byte3>*)e->list;
        Byte3* s = &l->data[vertex];
        Byte3 t;
        t.set(s->v[0], s->v[1], s->v[2]);
        t.v[i] = value;
        if (l->count && vertex >= 0 && vertex < l->count)
            s->set(t.v[0], t.v[1], t.v[2]);
    } else if (isA(e->list, lbl_802399D0)) {
        List<Byte4>* l = (List<Byte4>*)e->list;
        Byte4* s = &l->data[vertex];
        Byte4 t;
        t.set(s->v[0], s->v[1], s->v[2], s->v[3]);
        t.v[i] = value;
        if (l->count && vertex >= 0 && vertex < l->count)
            s->set(t.v[0], t.v[1], t.v[2], t.v[3]);
    }
}

extern "C" igU8 fn_800DC26C(void* self, igS32 i, igS32 vertex) {
    Entry* e = entryOf(self, 6, 0);
    if (isA(e->list, lbl_80232AA8)) {
        return ((List<igU8>*)e->list)->data[i + vertex * e->stride];
    } else if (isA(e->list, lbl_802399B8)) {
        Byte3* s = &((List<Byte3>*)e->list)->data[vertex];
        Byte3 t;
        t.set(s->v[0], s->v[1], s->v[2]);
        return t.v[i];
    } else if (isA(e->list, lbl_802399D0)) {
        Byte4* s = &((List<Byte4>*)e->list)->data[vertex];
        Byte4 t;
        t.set(s->v[0], s->v[1], s->v[2], s->v[3]);
        return t.v[i];
    }
    return 0;
}

extern "C" void fn_800DC3B0(void* self, igS32 index, igS32 i, Vec2* v) {
    List<Vec2>* l = (List<Vec2>*)castTo(entryOf(self, 4, index)->list, lbl_80239938);
    if (l->count && i >= 0 && i < l->count)
        l->data[i].set(v->x, v->y);
}

extern "C" void fn_800DC45C(void* self, igS32 index, igS32 i, Vec2* out) {
    List<Vec2>* l = (List<Vec2>*)castTo(entryOf(self, 4, index)->list, lbl_80239938);
    Vec2* v = &l->data[i];
    out->x = v->x;
    out->y = v->y;
}

extern "C" Vec2* fn_800DC4EC(void* self, igS32 index, igS32 i) {
    List<Vec2>* l = (List<Vec2>*)castTo(entryOf(self, 4, index)->list, lbl_80239938);
    return &l->data[i];
}

extern "C" void fn_800DC568(void* self, igS32 i, igF32 value) {
    List<igF32>* l = (List<igF32>*)castTo(entryOf(self, 9, 0)->list, lbl_80232AB0);
    if (l->count && i >= 0 && i < l->count)
        l->data[i] = value;
}

extern "C" igF32 fn_800DC60C(void* self, igS32 i) {
    List<igF32>* l = (List<igF32>*)castTo(entryOf(self, 9, 0)->list, lbl_80232AB0);
    return l->data[i];
}

extern "C" void fn_800DC688(void* self, igS32 i, Vec2* v) {
    List<Vec2>* l = (List<Vec2>*)castTo(entryOf(self, 9, 0)->list, lbl_80239938);
    if (l->count && i >= 0 && i < l->count) {
        Vec2* d = &l->data[i];
        d->x = v->x;
        d->y = v->y;
    }
}

extern "C" void fn_800DC734(void* self, igS32 i, Vec2* out) {
    List<Vec2>* l = (List<Vec2>*)castTo(entryOf(self, 9, 0)->list, lbl_80239938);
    Vec2* v = &l->data[i];
    out->x = v->x;
    out->y = v->y;
}

extern "C" igU8 fn_800DC7C4(void* self) {
    return fn_800DCDCC(entryOf(self, 5, 0));
}

extern "C" igU8 fn_800DC7F4(void* self) {
    return fn_800DCEB0(entryOf(self, 6, 0));
}

typedef void* (*GetPtr)(void*, igU32);
typedef void (*SetPtr)(void*, igU32, void*);
typedef igF32 (*GetWeight)(void*, igU32, igU32);
typedef void (*SetWeight)(void*, igU32, igU32, igF32);
typedef igU8 (*GetIndex)(void*, igU32, igU32);
typedef void (*SetIndex)(void*, igU32, igU32, igU8);
typedef igF32 (*GetFloat)(void*, igU32);
typedef void (*SetFloat)(void*, igU32, igF32);
typedef void (*GetVec2)(void*, igU32, Vec2*);
typedef void* (*GetPtr2)(void*, igU32, igU32);
typedef void (*SetPtr2)(void*, igU32, igU32, void*);

/* Copies vertex `from` of `src` to vertex `to`, channel by channel as the
 * format word says. The source vtable has the accessors at other slots. */
extern "C" void fn_800DC824(void* self, igU32 to, void* src, igU32 from, igU32* format) {
    if (*format & 1) {
        void* v = VFN(src, 0x70, GetPtr)(src, from);
        VFN(self, 0x64, SetPtr)(self, to, v);
    }
    if (*format & 2) {
        void* v = VFN(src, 0x7C, GetPtr)(src, from);
        VFN(self, 0x70, SetPtr)(self, to, v);
    }
    if (*format & 0x400000) {
        void* v = VFN(src, 0x88, GetPtr)(src, from);
        VFN(self, 0x7C, SetPtr)(self, to, v);
    }
    if (*format & 0x800000) {
        void* v = VFN(src, 0x94, GetPtr)(src, from);
        VFN(self, 0x88, SetPtr)(self, to, v);
    }
    if (*format & 4) {
        void* v = VFN(src, 0xA0, GetPtr)(src, from);
        VFN(self, 0x94, SetPtr)(self, to, v);
    }
    igU32 n = (*format >> 4) & 0xF;
    if (n) {
        for (igU32 i = 0; i < n; i++) {
            igF32 w = VFN(src, 0xAC, GetWeight)(src, i, from);
            VFN(self, 0xA4, SetWeight)(self, i, to, w);
        }
    }
    n = (*format >> 8) & 0xF;
    if (n) {
        for (igU32 i = 0; i < n; i++) {
            igU8 b = VFN(src, 0xB8, GetIndex)(src, i, from);
            VFN(self, 0xAC, SetIndex)(self, i, to, b);
        }
    }
    igU32 kind = (*format >> 20) & 3;
    if (kind) {
        if (kind == 1) {
            igF32 f = VFN(src, 0xCC, GetFloat)(src, from);
            VFN(self, 0xC0, SetFloat)(self, to, f);
        } else if (kind == 2) {
            Vec2 t;
            VFN(src, 0xD4, GetVec2)(src, from, &t);
            VFN(self, 0xC8, GetVec2)(self, to, &t);
        }
    }
    n = (*format >> 16) & 0xF;
    if (n) {
        for (igU32 i = 0; i < n; i++) {
            void* v = VFN(src, 0xC4, GetPtr2)(src, i, from);
            VFN(self, 0xB4, SetPtr2)(self, i, to, v);
        }
    }
}
