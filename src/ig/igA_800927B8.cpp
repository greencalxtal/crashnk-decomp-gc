// Engine unit .text 0x800927B8..0x80092D08: four vector setters that clamp
// each component into the global bounds, one buffer setup and one render
// state sequence (7 functions). Reconstructed from the retail disassembly;
// every call's arguments were traced in the asm.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct EObj {
    igU8 _00[0xC];
    igF32 _0C;
    igVec4f _10;
    igVec4f _20;
    igVec4f _30;
    igVec4f _40;
};

extern "C" {
extern igVec4f lbl_80239B78; /* minimum */
extern igVec4f lbl_80239B88; /* maximum */
void fn_800E30A8(igS32 a, void* b, void* c, void* d, void* e, igF32 f);
}

static inline void clampVec(igVec4f* d, const igVec4f* s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
    if (d->x < lbl_80239B78.x)
        d->x = lbl_80239B78.x;
    if (d->y < lbl_80239B78.y)
        d->y = lbl_80239B78.y;
    if (d->z < lbl_80239B78.z)
        d->z = lbl_80239B78.z;
    if (d->w < lbl_80239B78.w)
        d->w = lbl_80239B78.w;
    if (d->x > lbl_80239B88.x)
        d->x = lbl_80239B88.x;
    if (d->y > lbl_80239B88.y)
        d->y = lbl_80239B88.y;
    if (d->z > lbl_80239B88.z)
        d->z = lbl_80239B88.z;
    if (d->w > lbl_80239B88.w)
        d->w = lbl_80239B88.w;
}

extern "C" void fn_800927B8(EObj* self, igF32 v) { self->_0C = v; }

extern "C" void fn_800927C0(EObj* self, const igVec4f* v) { clampVec(&self->_10, v); }

extern "C" void fn_800928BC(EObj* self, const igVec4f* v) { clampVec(&self->_40, v); }

extern "C" void fn_800929B8(EObj* self, const igVec4f* v) { clampVec(&self->_20, v); }

extern "C" void fn_80092AB4(EObj* self, const igVec4f* v) { clampVec(&self->_30, v); }

extern "C" void fn_80092BB0(EObj* self, igS32 ctx) {
    fn_800E30A8(ctx, &self->_20, &self->_10, &self->_40, &self->_30, self->_0C);
}

typedef void (*Void2)(void*, void*);
typedef void (*Void1)(void*);

extern "C" void fn_80092BEC(void* dst, void* src) {
    union {
        igU8 b[0x18];
        igF64 align;
    } tmp;
    void** vt;

    vt = *(void***)src;
    ((Void2)vt[0x19C / 4])(src, &tmp);
    vt = *(void***)dst;
    ((Void2)vt[0x80 / 4])(dst, &tmp);
    vt = *(void***)src;
    ((Void2)vt[0x18C / 4])(src, &tmp);
    vt = *(void***)dst;
    ((Void2)vt[0x78 / 4])(dst, &tmp);
    vt = *(void***)src;
    ((Void2)vt[0x1A4 / 4])(src, &tmp);
    vt = *(void***)dst;
    ((Void2)vt[0x84 / 4])(dst, &tmp);
    vt = *(void***)src;
    ((Void2)vt[0x194 / 4])(src, &tmp);
    vt = *(void***)dst;
    ((Void2)vt[0x7C / 4])(dst, &tmp);
    vt = *(void***)src;
    ((Void1)vt[0x17C / 4])(src);
    vt = *(void***)dst;
    ((Void1)vt[0x74 / 4])(dst);
}
