// ig unit .text 0x8011DE34-0x8011ED90 (7 functions): the planar shadow class:
// releases the shared objects, appends casters, builds the flattening matrix of
// each caster, draws it, and creates/destroys the class.

#include "ig/ig_object.h"
#include "fake_tgmath.h"

/* Object with virtuals past the igObject slots. */
struct Attr : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74(void* arg); /* 0x74 */
};

struct RefList : igContainer {
    igObject** _10;
    /* Release every element, zero the slots and empty the list. */
    void clear() {
        igS32 n = _08;
        for (igS32 i = 0; i < n; i++) {
            if (_10[i])
                _10[i]->release();
        }
        n = _08;
        for (igS32 i = 0; i < n; i++)
            _10[i] = 0;
        _08 = 0;
    }
};

struct Caster : igObject {
    igU8 _08[0x0C - 0x08];
    igS32 type;        /* 0x0C: 1 = point light, else directional */
    igU8 _10[0x74 - 0x10];
    float position[3]; /* 0x74 */
    float direction[3]; /* 0x80 */
};

/* One attribute stack of the render context. */
struct AttrStack {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    igU8** _10;
    igU8* _14;
    igS32 _18;
    igU8* top() {
        if (_18 >= 0)
            return _10[_18];
        if (_08)
            return _10[_08 - 1];
        return _14;
    }
};

struct StackTable {
    igU8 _00[0x10];
    AttrStack** _10;
};

struct RenderContext {
    igU8 _00[0x10];
    StackTable* _10;
    igU8 _14[0x44 - 0x14];
    igS32* _44; /* stack index per attribute class id */
};

struct MatrixPool {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    igU8** _10;
    igS32 _14;
};

struct Traversal {
    igU8 _00[0x34];
    RenderContext* _34;
    igU8 _38[0x48 - 0x38];
    MatrixPool* _48;
};

struct ClassId {
    igU8 _00[8];
    igS32 _08;
};

struct Shadow {
    void* vtable;            /* 0x00 */
    igU32 refCount;          /* 0x04 */
    igStringRef name;        /* 0x08 */
    igObject* _0C;           /* 0x0C: optional transform of the light position */
    igObject* _10;
    igU8 _14[0x1C - 0x14];
    igObject* _1C;
    igObject* _20;
    igU8 _24[4];
    RefList* _28;            /* 0x28: casters */
    RefList* _2C;            /* 0x2C: one matrix object per caster */
    float plane[4];          /* 0x30 */
    igU8 _40[0x50 - 0x40];   /* 0x40: passed to _64 */
    RefList* _50;
    RefList* _54;
    RefList* _58;
    igObject* _5C;
    igObject* _60;
    Attr* _64;
    Attr* _68;
    igU8 _6C;
    igU8 _6D;
    igU8 _6E[2];
};

/* Shared objects inside the unit's .bss block lbl_80240A98. */
struct Shared {
    igU8 _000[0x39C];
    igObject* _39C;
    igObject* _3A0;
    igObject* _3A4;
    igObject* _3A8;
    igObject* _3AC;
    igObject* _3B0;
    igObject* _3B4;
    igObject* _3B8;
    igObject* _3BC;
};

extern "C" {
extern igU8 lbl_80240A98[];
extern ClassId* lbl_80239590;
extern int __float_min[];
extern char __vt__13igNamedObject[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_8021A0C0[];

igS32 fn_8005645C(void* meta, igS32 value);
void fn_80112FA0(void* self);
void fn_8005B9F8(void* list, void* value);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A6E3C(void* dst, void* src);
void fn_800B1220(void* self, void* out);
void fn_800AD8E4(float* dst, float* src, float* matrix);
void fn_800F7A50(void* manager, void* ref);
void fn_800F7B0C(void* manager, void* ref);
igU8 fn_800F7650(void* manager, void* key);
void fn_800F77D4(void* manager, void* elem);
void fn_800F787C(void* manager, void* elem);
void fn_8012E2EC(void* pool, void* callback);
void fn_80093924();
igS32 fn_801362B8(void* a, void* b);
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
void __ct__8igObjectFv(void* object);
void __dl__8igObjectFPv(void* object);
void* fn_8011EA48(Shadow* self, igS32 flag);
}

static inline void releaseRef(igObject* p) {
    if (p)
        p->release();
}

extern "C" void fn_8011DE34(igObject* self) {
    Shared* s = (Shared*)lbl_80240A98;
    if (fn_8005645C(self->getMeta(), 1) == 0) {
        releaseRef(s->_39C);
        releaseRef(s->_3A0);
        releaseRef(s->_3A4);
        releaseRef(s->_3A8);
        releaseRef(s->_3AC);
        releaseRef(s->_3B4);
        releaseRef(s->_3B0);
        releaseRef(s->_3B8);
        releaseRef(s->_3BC);
    }
    fn_80112FA0(self);
}

extern "C" void fn_8011DFFC(Shadow* self, void* a, void* b, void* c) {
    fn_8005B9F8(self->_54, a);
    fn_8005B9F8(self->_50, b);
    fn_8005B9F8(self->_58, c);
}

/* For every caster, the matrix (dot * I - d * p^T) that flattens geometry onto
 * the plane p along the light direction d. */
extern "C" void fn_8011E054(Shadow* self, Traversal* traversal) {
    float matrix[16];
    float light[3]; /* retail reads it uninitialised when _0C is null */
    float world[16];
    for (igS32 i = 0; i < self->_28->_08; i++) {
        Caster* caster = (Caster*)self->_28->_10[i];
        float d0, d1, d2, d3;
        if (caster->type == 1) {
            RenderContext* context = traversal->_34;
            igU8* top = context->_10->_10[context->_44[lbl_80239590->_08]]->top();
            fn_800A67F4(world, top + 0xC, (igU8*)traversal + 0xA4);
            if (self->_0C) {
                fn_800B1220(self->_0C, light);
                fn_800AD8E4(light, light, world);
            }
            float x = caster->position[0] - light[0];
            float y = caster->position[1] - light[1];
            float z = caster->position[2] - light[2];
            light[0] = x;
            light[1] = y;
            light[2] = z;
            float length = sqrtf(x * x + y * y + z * z);
            float inverse = 1.0f / length;
            d0 = x * inverse;
            d1 = y * inverse;
            d2 = z * inverse;
            d3 = 0.0f * inverse;
        } else {
            d0 = -caster->direction[0];
            d1 = -caster->direction[1];
            d2 = -caster->direction[2];
            d3 = 0.0f;
        }
        const float* p = self->plane;
        float dot = p[0] * d0 + p[1] * d1 + p[2] * d2 + p[3] * d3;
        float m00 = d0 * p[0], m01 = d0 * p[1], m02 = d0 * p[2], m03 = d0 * p[3];
        float m10 = d1 * p[0], m11 = d1 * p[1], m12 = d1 * p[2], m13 = d1 * p[3];
        float m20 = d2 * p[0], m21 = d2 * p[1], m22 = d2 * p[2], m23 = d2 * p[3];
        float m30 = d3 * p[0], m31 = d3 * p[1], m32 = d3 * p[2], m33 = d3 * p[3];
        if ((dot >= 0.0f ? dot : -dot) > *(float*)__float_min) {
            float scale = 1.0f / dot;
            dot = 1.0f;
            m00 *= scale; m01 *= scale; m02 *= scale; m03 *= scale;
            m10 *= scale; m11 *= scale; m12 *= scale; m13 *= scale;
            m20 *= scale; m21 *= scale; m22 *= scale; m23 *= scale;
            m30 *= scale; m31 *= scale; m32 *= scale; m33 *= scale;
        }
        matrix[0] = dot - m00;
        matrix[1] = -m10;
        matrix[2] = -m20;
        matrix[3] = -m30;
        matrix[4] = -m01;
        matrix[5] = dot - m11;
        matrix[6] = -m21;
        matrix[7] = -m31;
        matrix[8] = -m02;
        matrix[9] = -m12;
        matrix[10] = dot - m22;
        matrix[11] = -m32;
        matrix[12] = -m03;
        matrix[13] = -m13;
        matrix[14] = -m23;
        matrix[15] = dot - m33;
        ((Attr*)self->_2C->_10[i])->v74(matrix);
    }
}

extern "C" void fn_8011E474(Shadow* self, Traversal* traversal) {
    Shared* s = (Shared*)lbl_80240A98;
    self->_64->v74(self->_40);
    RenderContext* context = traversal->_34;
    self->_68->v74((void*)(igU32)self->_6D);
    fn_800F7A50(context, s->_3A4);
    fn_800F7A50(context, s->_3A8);
    fn_800F7A50(context, s->_3AC);
    fn_800F7A50(context, self->_64);
    fn_800F7A50(context, s->_3B4);
    fn_800F7A50(context, s->_3B0);
    fn_800F7A50(context, self->_68);
    fn_800F7A50(context, s->_3B8);
    fn_800F7A50(context, s->_3BC);
    if (self->_6C)
        fn_800F7A50(context, s->_39C);
    else
        fn_800F7A50(context, s->_3A0);
    fn_8011E054(self, traversal);
    for (igS32 i = 0; i < self->_28->_08; i++) {
        if (fn_800F7650(context, self->_28->_10[i])) {
            float m[16];
            igU8* caster = (igU8*)self->_2C->_10[i];
            fn_800A6E3C(m, (igU8*)traversal + 0xA4);
            fn_800A67F4(m, m, caster + 0xC);
            fn_800A67F4(m, m, (igU8*)traversal + 0x64);
            igU8* top = context->_10->_10[context->_44[lbl_80239590->_08]]->top();
            MatrixPool* pool = traversal->_48;
            if (pool->_14 >= pool->_08)
                fn_8012E2EC(pool, (void*)fn_80093924);
            igU8* matrix = pool->_10[pool->_14++];
            fn_800A67F4(matrix + 0xC, top + 0xC, m);
            fn_800F77D4(context, matrix);
            fn_801362B8(traversal, self);
            fn_800F787C(context, matrix);
        }
    }
    if (self->_6C)
        fn_800F7B0C(context, s->_39C);
    else
        fn_800F7B0C(context, s->_3A0);
    fn_800F7B0C(context, s->_3BC);
    fn_800F7B0C(context, s->_3B8);
    fn_800F7B0C(context, self->_68);
    fn_800F7B0C(context, s->_3B0);
    fn_800F7B0C(context, s->_3B4);
    fn_800F7B0C(context, self->_64);
    fn_800F7B0C(context, s->_3AC);
    fn_800F7B0C(context, s->_3A8);
    fn_800F7B0C(context, s->_3A4);
}

extern "C" void fn_8011E768(Shadow* self) {
    RefList* list = self->_50;
    list->clear();
    list = self->_54;
    list->clear();
    list = self->_58;
    list->clear();
    releaseRef(self->_5C);
    self->_5C = 0;
    releaseRef(self->_60);
    self->_60 = 0;
}

extern "C" void* fn_8011E970() {
    Shadow* o = (Shadow*)__nw__8igObjectFUlP12igMemoryPool(0x70, 0);
    if (o) {
        __ct__8igObjectFv(o);
        /* Inlined constructor chain: each base writes its vtable. */
        o->vtable = __vt__13igNamedObject;
        o->name._p = 0;
        o->vtable = lbl_80219D14;
        o->_0C = 0;
        o->_10 = 0;
        o->vtable = lbl_80218990;
        o->_1C = 0;
        o->vtable = lbl_802155B8;
        o->_20 = 0;
        o->vtable = lbl_8021A0C0;
        o->_28 = 0;
        o->_2C = 0;
        o->_50 = 0;
        o->_54 = 0;
        o->_58 = 0;
        o->_5C = 0;
        o->_60 = 0;
        o->_64 = 0;
        o->_68 = 0;
    }
    void* result = *(void**)((igU8*)o + lbl_802329D0->_390);
    fn_8011EA48(o, 1);
    return result;
}

/* Member smart pointers are destroyed last to first, one base at a time. */
extern "C" void* fn_8011EA48(Shadow* p, igS32 flag) {
    igS16 keep = (igS16)flag;
    if (p) {
        p->vtable = lbl_8021A0C0;
        releaseRef(p->_68);
        releaseRef(p->_64);
        releaseRef(p->_60);
        releaseRef(p->_5C);
        releaseRef(p->_58);
        releaseRef(p->_54);
        releaseRef(p->_50);
        releaseRef(p->_2C);
        releaseRef(p->_28);
        p->vtable = lbl_802155B8;
        releaseRef(p->_20);
        p->vtable = lbl_80218990;
        releaseRef(p->_1C);
        p->vtable = lbl_80219D14;
        releaseRef(p->_10);
        releaseRef(p->_0C);
        p->vtable = __vt__13igNamedObject;
        p->name.~igStringRef();
        if (keep > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}
