// REL unit .text 0x239BF8..0x23A1C0 (Havok: serialisation).
//
// fn_1_239BF8 tears down a serialisable object (vtable chain, the +0x1C
// array released through fn_1_23A420, the +8 subobject through fn_1_2321F8,
// then the finaliser for a positive short flag).
// fn_1_239D04 copies an 8-byte Vec2 into a temporary and forwards it.
// fn_1_239D38 walks the +0x1C array of 0x2C-byte records; each record's type
// selects a 3- or 4-component vector at +0x0C whose length is compared with
// the record's [min, max] range; when in range the record's fractional
// position is advanced by its +0x20 offset, normalised through floor/ceil
// and, if the query point is greater, stored back with the length and the
// +0x28 callback is invoked.
// fn_1_23A184/fn_1_23A198 copy an 8-byte Vec2, fn_1_23A1AC returns the end
// pointer of the array.
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_239bf8.s); names are local placeholders.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Vec2 {
    s32 x;  // 0x00
    f32 y;  // 0x04
};

struct Word2 {
    u32 a;
    u32 b;
};

struct Elem239D38 {
    u8 pad00[0x0C];
    u8* data;    // 0x0C
    s32 type;    // 0x10
    f32 min;     // 0x14
    f32 max;     // 0x18
    f32 value;   // 0x1C
    f32 offset;  // 0x20
    Vec2 pos;    // 0x24
};

struct Arr239D38 {
    void* vt;           // 0x00
    u32 size;           // 0x04
    Elem239D38* data;   // 0x08
};

struct Vt239D38 {
    void* e0;  // 0x00
    void* e4;  // 0x04
    void* e8;  // 0x08
    void (*fn0C)(void* self, Elem239D38* e);  // 0x0C
};

struct Obj239BF8 {
    void* vt;          // 0x00
    void* f4;          // 0x04
    u8 sub08[0x14];    // 0x08..0x1B
    Arr239D38 arr;     // 0x1C
    void* f28;         // 0x28 callback object
};

extern "C" {
extern char lbl_1_data_34214;
extern char lbl_1_data_341F0;
extern char lbl_1_data_33EE0;
extern char lbl_1_data_33EC4;
extern char lbl_1_data_33E84;
extern char lbl_1_data_3CF0;

void fn_1_23A420(Arr239D38* self, short flag);
void fn_1_2A6B1C(Obj239BF8* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(Obj239BF8* self, void* p, int n);
void fn_1_23A198(Vec2* dst, const Vec2* src);
void fn_1_23A184(Vec2* dst, const Vec2* src);
Elem239D38* fn_1_23A1C0(Arr239D38* self);
Elem239D38* fn_1_23A1AC(Arr239D38* self);
void fn_1_239D38(Obj239BF8* self, Vec2* v);
double floor(double x);
double ceil(double x);
}

static inline f32 len3(f32 a, f32 b, f32 c) {
    f32 aa = a * a;
    f32 bb = b * b;
    f32 cc = c * c;
    return sqrtf(aa + bb + cc);
}

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

// Length of the xyz part only: retail copies w but never adds it.
static inline f32 lenXYZ(const f32* p) {
    Vec4 v;
    v.x = p[0];
    v.y = p[1];
    v.z = p[2];
    v.w = p[3];
    return len3(v.x, v.y, v.z);
}

static inline bool after(const Vec2* a, const Vec2* b) {
    if (a->x > b->x) {
        return true;
    }
    if (a->x == b->x) {
        return a->y > b->y;
    }
    return false;
}

extern "C" Obj239BF8* fn_1_239BF8(Obj239BF8* self, short flag) {
    if (self != 0) {
        self->vt = &lbl_1_data_34214;
        fn_1_23A420(&self->arr, 0);
        self->vt = &lbl_1_data_341F0;
        self->vt = &lbl_1_data_33EE0;
        self->vt = &lbl_1_data_33EC4;
        self->vt = &lbl_1_data_33E84;
        fn_1_2A6B1C(self, 1);
        fn_1_2321F8(&self->sub08, 0);
        self->vt = &lbl_1_data_3CF0;
        if (flag > 0)
            fn_1_236F64(self, self->f4, 0x10);
    }
    return self;
}

extern "C" void fn_1_239D04(Obj239BF8* self, void* unused, Vec2* v) {
    Vec2 tmp;
    tmp = *v;
    fn_1_239D38(self, &tmp);
}

extern "C" void fn_1_239D38(Obj239BF8* self, Vec2* v) {
    Elem239D38* p = fn_1_23A1C0(&self->arr);
    Elem239D38* end = fn_1_23A1AC(&self->arr);
    if (self->f28 == 0)
        return;
    while (p != end) {
        f32 d;
        u8* data = p->data;
        switch (p->type) {
        case 0:
            d = len3(*(f32*)(data + 0x60), *(f32*)(data + 0x64), *(f32*)(data + 0x68));
            break;
        case 1:
            d = len3(*(f32*)(data + 0x70), *(f32*)(data + 0x74), *(f32*)(data + 0x78));
            break;
        case 3:
            d = lenXYZ((f32*)(data + 0x80));
            break;
        case 2:
            d = lenXYZ((f32*)(data + 0x90));
            break;
        default:
            d = -1.0f;
            break;
        }
        if (d >= p->min && d <= p->max) {
            f32 offset = p->offset;
            Vec2 t;
            fn_1_23A198(&t, &p->pos);
            t.y += offset;
            if (__fabsf(t.y) >= 1.0f) {
                f32 r = 0.0f < t.y ? (f32)floor((double)t.y) : (f32)ceil((double)t.y);
                t.y -= r;
                t.x += (s32)r;
            }
            Vec2 t2;
            fn_1_23A198(&t2, &t);
            if (after(v, &t2)) {
                fn_1_23A184(&p->pos, v);
                p->value = d;
                (*(Vt239D38**)self->f28)->fn0C(self->f28, p);
            }
        }
        p++;
    }
}

extern "C" void fn_1_23A184(Vec2* dst, const Vec2* src) {
    dst->x = src->x;
    dst->y = src->y;
}

extern "C" void fn_1_23A198(Vec2* dst, const Vec2* src) {
    dst->x = src->x;
    dst->y = src->y;
}

extern "C" Elem239D38* fn_1_23A1AC(Arr239D38* self) {
    return self->data + self->size;
}
