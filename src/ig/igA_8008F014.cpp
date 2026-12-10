// Engine unit .text 0x8008F014..0x8008FAE0: attribute iteration helpers.
// A source object (at self+0x0C) vends a buffer through vtable 0x60/0x64; the
// buffer struct is {?, ?, ?, count, base, elementSize}. The functions below
// normalize, copy, accumulate and resize the elements, and two of them return
// an igResult. 8 functions. Reconstructed from the retail disassembly; every
// call's arguments were traced in the asm.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

typedef void (*FnV)(void*);
typedef void* (*FnP)(void*);
typedef void (*FnVVV)(void*, void*, void*);
typedef void (*FnVII)(void*, igS32, igS32);
typedef void (*FnVIII)(void*, igS32, igS32, igS32);
typedef void (*FnVIP)(void*, igS32, void*);
typedef igS32 (*FnIV)(void*, igS32);
typedef void (*FnVPII)(void*, void*, igS32, igS32);

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igF32 lbl_801E6F00; /* 0.0f */
extern igF32 lbl_801E6F18; /* 1.0f */
extern igF32 lbl_801E6F1C; /* epsilon */
extern igF32 lbl_801E6F20; /* FLT_MAX-like */
extern igF32 lbl_801E6F24; /* -FLT_MAX-like */

void fn_800D84A4(void* iter);
void fn_800A8D18(void* a, void* b, void* c, igS32 d);
void fn_800A8D9C(void* a, void* b, void* c, igS32 d);
igF32 fn_800A2648(void* a, void* b, void* c, void* d, void* e, void* f,
                  void* g);
void fn_800A66FC(void* p);
void fn_800A82D4(void* out, void* a, void* b);
void fn_800A6750(void* p);
void fn_80086E7C(void* self);
void fn_8005A8B4(void* self);
igObject* fn_800D6EAC();
}

/* Buffer vended by the source object. */
struct Iter {
    igU32 _00;
    igU32 _04;
    igU32 _08;
    igS32 _0C; /* element count */
    char* _10; /* element base */
    igS32 _14; /* element size */
};

/* The object at self+0x0C that vends the buffer. */
struct Src {
    void** _vt;
    igU32 _04;
    igU32 _08;
    igS32 _0C; /* element capacity */
    igU32 _10;
    igS32 _14; /* element size */
};

struct EObj : igObject {
    igU32 _08;
    Src* _0C;
    igU32 _10;
    igS32 _14;
    igS32 _18;
    igS32 _1C;
    igU32 _20;
    igU32 _24;
    igObject* _28;
    igObject* _2C;
    igObject* _30;
};

/* The double-argument object of fn_8008F014/fn_8008F238. */
struct ArgObj {
    void** _vt;
};

/* The counting object of fn_8008F8F8/fn_8008F9EC. */
struct CountObj {
    igU32 _00;
    igU32 _04;
    igS32 _08;
    igU32 _0C;
    char* _10;
};

/* Square root without libm: the retail DOL has no sqrtf symbol, it inlines
 * frsqrte plus Newton steps. Bit-hack estimate, then Newton (each step doubles
 * the correct bits, four are enough for single precision). */
static inline igF32 sqrt_approx(igF32 x) {
    union {
        igF32 f;
        igU32 u;
    } v;
    v.f = x;
    v.u = 0x1FBD1DF5 + (v.u >> 1);
    igF32 y = v.f;
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    return y;
}

/* Retail computes the length with a fast inverse square root; the result is
 * the Euclidean length, so the equivalent uses sqrt_approx. */
static inline void normalize3(char* v) {
    igF32 x = *(igF32*)(v + 0);
    igF32 y = *(igF32*)(v + 4);
    igF32 z = *(igF32*)(v + 8);
    igF32 len2 = x * x + y * y + z * z;
    if (len2 > lbl_801E6F00)
        len2 = sqrt_approx(len2);
    if (len2 > lbl_801E6F1C) {
        igF32 s = lbl_801E6F18 / len2;
        *(igF32*)(v + 0) = x * s;
        *(igF32*)(v + 4) = y * s;
        *(igF32*)(v + 8) = z * s;
    }
}

/* Walks the elements of `src`'s buffer, handing each to fn_800A8D18. */
extern "C" void fn_8008F014(void* self, ArgObj* src, void* a) {
    Iter it;
    fn_800D84A4(&it);
    it._00 = 0;
    it._04 = (igU32)self;
    ((FnVVV)VT(src)[0x60 / 4])(src, &it, 0);
    char* p = it._10;
    for (igS32 i = 0; i < it._0C; i++) {
        fn_800A8D18(a, p, p, 1);
        normalize3(p);
        p += it._14;
    }
    ((FnVVV)VT(src)[0x64 / 4])(src, &it, 0);
}

/* Flag-driven pass over the buffer: copies it to `a` and then runs the
 * normalizer for the element kinds selected by the flags. */
#pragma dont_inline on
extern "C" void fn_8008F238(EObj* self, void* a) {
    Src* src = self->_0C;
    igU32 flags = *(igU32*)((FnP)VT(src)[0x58 / 4])(src);
    if (flags & 1) {
        Iter it;
        fn_800D84A4(&it);
        it._00 = 0;
        it._04 = 0;
        it._08 = self->_1C;
        it._0C = 0;
        ((FnVVV)VT(src)[0x60 / 4])(src, &it, 0);
        if ((igU32)it._14 == 0xC) {
            fn_800A8D9C(a, it._10, it._10, it._0C);
        } else {
            char* p = it._10;
            for (igS32 i = 0; i < it._0C; i++) {
                fn_800A8D9C(a, p, p, 1);
                p += it._14;
            }
        }
        ((FnVVV)VT(src)[0x64 / 4])(src, &it, 0);
    }
    union {
        igU64 align;
        igU8 buf[0x58];
    } tmp;
    igResult res;
    fn_800A66FC(&tmp);
    fn_800A82D4(&res, &tmp, a);
    fn_800A6750(&tmp);
    if (flags & 0x2)
        fn_8008F014((void*)1, (ArgObj*)src, &tmp);
    if (flags & 0x400000)
        fn_8008F014((void*)7, (ArgObj*)src, &tmp);
    if (flags & 0x800000)
        fn_8008F014((void*)8, (ArgObj*)src, &tmp);
}

#pragma dont_inline reset

/* Stores `value` at `index`, growing the render object's buffer first. */
extern "C" void fn_8008F3A8(EObj* self, igS32 index, igS32 value) {
    if (self->_30 == 0) {
        fn_8005A8B4(self);
        igObject* obj = fn_800D6EAC();
        if (obj)
            obj->addRef();
        if (self->_30)
            self->_30->release();
        self->_30 = obj;
        if (obj)
            obj->release();
    }
    void* o = self->_30;
    if ((igU32)(index + 1) > *(igU32*)((char*)o + 0xC))
        ((FnVIII)VT(o)[0x50 / 4])(o, index + 1, 0x20, 0);
    ((FnVII)VT(o)[0x5C / 4])(o, index, value);
}

/* Byte size of the stored elements for the current element kind. */
extern "C" igS32 fn_8008F4A8(EObj* self) {
    Src* src = self->_0C;
    igS32 stride = src->_0C;
    igS32 n = self->_18;
    igS32 kind = self->_14;
    igObject* obj = self->_30;
    igS32 size;
    if (self->_10 != 0) {
        size = stride - self->_1C;
    } else if (kind == 4 || kind == 5 || kind == 2) {
        size = 0;
        for (igS32 i = 0; i < n; i++)
            size += ((FnIV)VT(obj)[0x60 / 4])(obj, i);
    } else if (kind == 0) {
        size = n;
    } else if (kind == 1) {
        size = n * 2;
    } else {
        size = (kind == 3) ? n * 3 : 0;
    }
    return size;
}

/* Bounding box of the buffer's vector elements. */
extern "C" void fn_8008F584(EObj* self, igF32* outMin, igF32* outMax) {
    igF32 minX = lbl_801E6F20, minY = lbl_801E6F20, minZ = lbl_801E6F20;
    igF32 maxX = lbl_801E6F24, maxY = lbl_801E6F24, maxZ = lbl_801E6F24;
    Iter it;
    fn_800D84A4(&it);
    it._00 = 0;
    it._04 = 0;
    it._08 = self->_1C;
    it._0C = 0;
    Src* src = self->_0C;
    ((FnVVV)VT(src)[0x60 / 4])(src, &it, 0);
    for (igS32 i = 0; i < it._0C; i++) {
        char* p = it._10 + i * it._14;
        igF32 x = *(igF32*)(p + 0);
        igF32 y = *(igF32*)(p + 4);
        igF32 z = *(igF32*)(p + 8);
        if (minX > x) minX = x;
        if (minY > y) minY = y;
        if (minZ > z) minZ = z;
        if (maxX < x) maxX = x;
        if (maxY < y) maxY = y;
        if (maxZ < z) maxZ = z;
    }
    outMin[0] = minX; outMin[1] = minY; outMin[2] = minZ;
    outMax[0] = maxX; outMax[1] = maxY; outMax[2] = maxZ;
    ((FnVVV)VT(src)[0x64 / 4])(src, &it, 0);
}

/* Flushes the two optional element arrays (0x28: vtable 0x8C, 0x2C: 0x80)
 * into the source object, then drops them. */
extern "C" void fn_8008F738(EObj* self) {
    fn_80086E7C(self);
    if (self->_28 == 0 && self->_2C == 0)
        return;
    Src* src = self->_0C;
    igU32 flags = *(igU32*)((FnP)VT(src)[0x58 / 4])(src);
    if (self->_2C)
        flags |= 0x400000;
    else
        flags &= ~0x400000;
    if (self->_28)
        flags |= 0x800000;
    else
        flags &= ~0x800000;
    ((FnVPII)VT(src)[0xDC / 4])(src, &flags, src->_0C, src->_14);
    igS32 count = src->_0C;
    if (self->_2C) {
        for (igS32 i = 0; i < count; i++)
            ((FnVIP)VT(src)[0x80 / 4])(src, i, (char*)self->_2C + 0x10 + i * 0xC);
        self->_2C->release();
        self->_2C = 0;
    }
    if (self->_28) {
        for (igS32 i = 0; i < count; i++)
            ((FnVIP)VT(src)[0x8C / 4])(src, i, (char*)self->_28 + 0x10 + i * 0xC);
        self->_28->release();
        self->_28 = 0;
    }
}

/* Copies the 0x8C-array into the source object (flag 0x800000). */
extern "C" void fn_8008F8F8(igResult* out, CountObj* a, CountObj* b) {
    Src* src = (Src*)a->_0C;
    igS32 n = b->_08;
    if ((igU32)n > (igU32)src->_0C) {
        *out = lbl_802339DC;
        return;
    }
    igU32 flags = *(igU32*)((FnP)VT(src)[0x58 / 4])(src);
    if (!(flags & 0x800000)) {
        flags |= 0x800000;
        ((FnVPII)VT(src)[0xDC / 4])(src, &flags, src->_0C, src->_14);
    }
    for (igS32 i = 0; i < n; i++)
        ((FnVIP)VT(src)[0x8C / 4])(src, i, b->_10 + i * 0xC);
    *out = lbl_802339D8;
}

/* Copies the 0x80-array into the source object (flag 0x400000). */
extern "C" void fn_8008F9EC(igResult* out, CountObj* a, CountObj* b) {
    Src* src = (Src*)a->_0C;
    igS32 n = b->_08;
    if ((igU32)n > (igU32)src->_0C) {
        *out = lbl_802339DC;
        return;
    }
    igU32 flags = *(igU32*)((FnP)VT(src)[0x58 / 4])(src);
    if (!(flags & 0x400000)) {
        flags |= 0x400000;
        ((FnVPII)VT(src)[0xDC / 4])(src, &flags, src->_0C, src->_14);
    }
    for (igS32 i = 0; i < n; i++)
        ((FnVIP)VT(src)[0x80 / 4])(src, i, b->_10 + i * 0xC);
    *out = lbl_802339D8;
}
