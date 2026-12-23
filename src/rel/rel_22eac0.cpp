// main_rel unit .text 0x22EAC0-0x22F55C: stencil shadow setup, quad and
// image size helpers. Class and field names are placeholders.

#include "rel/vv_particle.h"

// Offset-dispatched virtual call (only the slot offsets are known).
#define VF(o, off, type) ((type)(*(void***)(o))[(off) / 4])

typedef void (*V1)(void*, int);

// Owns one reference returned by a callee (no zero init, unlike Ref).
struct Hold {
    Rt* p;
    Hold(Rt* o) : p(o) {}
    Hold(const Ref& r) : p(r.p) {
        if (p) p->rc = p->rc + 1;
    }
    ~Hold() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

struct List {
    u8 pad0[8];
    s32 count;   // 0x08
    u8 pad0C[4];
    Rt** data;   // 0x10
};

struct Shadow {
    u8 pad0[0xC];
    List* list;      // 0x0C
    u8 ready;        // 0x10
    u8 pad11;
    u8 f12;          // 0x12
    u8 pad13;
    float x, y, z;     // 0x14
    s32 size;        // 0x20
    float ratio;       // 0x24
};

struct VertexLock {
    u32 a, b, c, d;
    u8* data;        // 0x10
    s32 stride;      // 0x14
    u8 pad18[8];
};

struct Vec3f {
    float x, y, z;
};

struct QuadOwner {
    u8 pad0[0xC];
    void* array;     // 0x0C
};

extern "C" {
Rt* fn_8005A8B4(void* self);
Rt* fn_1_22E344(Rt* pool);
Rt* fn_1_22E044(Rt* pool);
Rt* fn_8008ABC0(Rt* pool);
Rt* fn_8008C8E0(Rt* pool);
Rt* fn_8008AFB0(Rt* pool);
Rt* fn_8008CC54(Rt* pool);
Rt* fn_800924F0(Rt* pool);
Rt* fn_80093924(Rt* pool);
Rt* fn_80094BD8(Rt* pool);
Rt* fn_800DE390(Rt* pool);
Rt* fn_8009001C(Rt* pool);
void fn_800A66FC(void* p);
void fn_8005B9F8(List* list, Rt* item);
void fn_800D84A4(VertexLock* lock);
u8 fn_8005A5AC(Rt* obj, void* meta);
extern void* lbl_1_bss_60B04;

Ref fn_1_22EFD8(void* self);

void fn_1_22EAC0(Shadow* self, const Vec3f* pos, s32 size) {
    self->size = size;
    self->x = pos->x;
    self->y = pos->y;
    self->z = pos->z;
    if (self->list->count == 0) {
        Hold a(fn_1_22E344(fn_8005A8B4(self)));
        fn_8005B9F8(self->list, a.p);

        Hold b(fn_8008ABC0(fn_8005A8B4(self)));
        float color[4];
        color[0] = color[1] = color[2] = color[3] = 1.0f;
        VF(b.p, 0x74, void (*)(void*, float*))(b.p, color);
        fn_8005B9F8(self->list, b.p);

        Hold c(fn_8008C8E0(fn_8005A8B4(self)));
        VF(c.p, 0x74, V1)(c.p, 1);
        fn_8005B9F8(self->list, c.p);

        Hold d(fn_8008AFB0(fn_8005A8B4(self)));
        Hold e(fn_8008CC54(fn_8005A8B4(self)));
        VF(d.p, 0x74, void (*)(void*, int, int, int, int))(d.p, 0, 0, 0, 0);
        VF(e.p, 0x74, V1)(e.p, 0);
        fn_8005B9F8(self->list, d.p);
        fn_8005B9F8(self->list, e.p);

        Hold f(fn_800924F0(fn_8005A8B4(self)));
        VF(f.p, 0x74, V1)(f.p, 0);
        fn_8005B9F8(self->list, f.p);

        Hold g(fn_80093924(fn_8005A8B4(self)));
        Hold h(fn_80094BD8(fn_8005A8B4(self)));
        fn_800A66FC((u8*)g.p + 0xC);
        fn_800A66FC((u8*)h.p + 0xC);
        fn_8005B9F8(self->list, g.p);
        fn_8005B9F8(self->list, h.p);

        Hold i(fn_1_22EFD8(self));
        fn_8005B9F8(self->list, i.p);

        Hold j(fn_8008AFB0(fn_8005A8B4(self)));
        Hold k(fn_8008CC54(fn_8005A8B4(self)));
        VF(j.p, 0x74, void (*)(void*, int, int, int, int))(j.p, 1, 1, 1, 1);
        VF(k.p, 0x74, V1)(k.p, 1);
        fn_8005B9F8(self->list, j.p);
        fn_8005B9F8(self->list, k.p);

        Hold l(fn_8008C8E0(fn_8005A8B4(self)));
        // Retail reconfigures the first object (c), not the new one.
        VF(c.p, 0x74, V1)(c.p, 1);
        fn_8005B9F8(self->list, l.p);

        Hold m(fn_1_22E044(fn_8005A8B4(self)));
        fn_8005B9F8(self->list, m.p);
    }
    self->ready = 1;
    self->f12 = 0;
}

Ref fn_1_22EFD8(void* self) {
    u32 flags = 0;
    flags |= 1;
    Hold x(fn_800DE390(fn_8005A8B4(self)));
    VF(x.p, 0x54, void (*)(void*, u32*, int, int, int))(x.p, &flags, 4, 0, 0);
    Hold y(fn_8009001C(fn_8005A8B4(self)));
    {
        Rt* n = x.p;
        if (n) n->rc = n->rc + 1;
        Rt** slot = (Rt**)((u8*)y.p + 0xC);
        Rt* old = *slot;
        if (old) {
            old->rc = old->rc - 1;
            if ((old->rc & 0x7FFFFF) == 0) fn_800590E4(old);
        }
        *slot = n;
    }
    VF(y.p, 0x90, void (*)(void*, int, int, int))(y.p, 4, 1, 0);
    VF(y.p, 0x94, void (*)(void*, int, int))(y.p, 0, 4);
    return *(Ref*)&y;
}

#define CLAMP1(out, v)                    \
    float out = (v) < 1.0f ? (v) : 1.0f;    \
    out = out > -1.0f ? out : -1.0f;

#pragma pool_data off
void fn_1_22F150(Shadow* self, void* target, QuadOwner* owner) {
    void* array = owner->array;
    VertexLock lock;
    fn_800D84A4(&lock);
    lock.b = 0;
    lock.a = 0;
    lock.c = 0;
    lock.d = 4;
    VF(array, 0x60, void (*)(void*, VertexLock*, int))(array, &lock, 1);
    u8* data = lock.data;

    s32 w, h;
    int id = VF(target, 0xBC, int (*)(void*))(target);
    VF(target, 0xC8, void (*)(void*, int, s32*, s32*))(target, id, &w, &h);

    float dx = 2.0f * (float)self->size / (float)w;
    float dy = 2.0f * (float)self->size / (float)h;
    CLAMP1(x0, self->x - dx)
    CLAMP1(x1, self->x + dx)
    CLAMP1(y0, self->y - dy)
    CLAMP1(y1, self->y + dy)

    float* v = (float*)data;
    v[0] = x0;
    v[1] = y0;
    v[2] = 0.999f;
    data += lock.stride;
    v = (float*)data;
    v[0] = x1;
    v[1] = y0;
    v[2] = 0.999f;
    data += lock.stride;
    v = (float*)data;
    v[0] = x0;
    v[1] = y1;
    v[2] = 0.999f;
    data += lock.stride;
    v = (float*)data;
    v[0] = x1;
    v[1] = y1;
    v[2] = 0.999f;
    VF(array, 0x64, void (*)(void*, VertexLock*, int))(array, &lock, 0);
}

#pragma pool_data reset

int fn_1_22F3B8(Shadow* self) {
    Ref a;
    a = *(Ref*)&self->list->data[self->list->count - 1];
    Rt* p = a.p;
    if (!(p && fn_8005A5AC(p, lbl_1_bss_60B04))) p = 0;
    Ref b;
    b = *(Ref*)&p;
    if (b.p) {
        s32 size = self->size;
        self->ratio = (float)*(s32*)((u8*)b.p + 0xC) / (float)(size * (size << 2));
        return 1;
    }
    return 0;
}
}
