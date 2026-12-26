// Engine unit .text 0x8008EB08..0x8008F014: index search over an attribute
// buffer (1 function, 1,292 B). The source object at self+0x0C vends a buffer
// {?, ?, ?, count, base, elementSize}; for element kind 3 it walks triangle
// indices from self+0x10 (or consecutive triples), for kind 4 it walks the
// +0x30 index list as a triangle strip. fn_800A2648 evaluates one triangle.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

typedef void (*FnVVV)(void*, void*, void*);
typedef void (*FnVII)(void*, void*, igS32);
typedef void* (*FnPIII)(void*, igS32, igS32, igS32);
typedef igS32 (*FnIV)(void*, igS32);
typedef void (*FnP4)(void*, void*, igS32, igS32, igS32);

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igF32 lbl_801E6F00; /* 0.0f */

void fn_800D84A4(void* iter);
igF32 fn_800A2648(void* a, void* p0, void* p1, void* p2, void* b, void* c,
                  void* d);
}

/* Buffer vended by the source object. */
struct Iter {
    igU32 _00;
    igU32 _04;
    igU32 _08;
    igS32 _0C; /* element count */
    char* _10; /* element base */
    igS32 _14; /* element size */
    igS32 _18; // fn_800D84A4 clears 7 words
};

struct Src {
    void** _vt;
    igU32 _04;
    igU32 _08;
    igS32 _0C;
    igU32 _10;
    igS32 _14;
};

struct IdxObj {
    void** _vt;
    igU32 _04;
    igU32 _08;
    igS32 _0C;
    igU32 _10;
};

/* Only the pieces of the +0x30 object that this unit touches. */
struct RenderObj : igObject {
    igU32 _08;
    igS32 _0C;
};

struct EObj : igObject {
    igU32 _08;
    Src* _0C;
    IdxObj* _10;
    igS32 _14;
    igS32 _18;
    igS32 _1C;
    igU32 _20;
    igU32 _24;
    igObject* _28;
    igObject* _2C;
    RenderObj* _30;
};

/* Retail compares the running (index, subindex) against the best so far. */
static inline int exceeds(igS32 index, igS32 sub, igS32* pIndex, igS32* pSub) {
    if (index > *pIndex)
        return 1;
    if (index == *pIndex && sub > *pSub)
        return 1;
    return 0;
}

extern "C" igS32 fn_8008EB08(EObj* self, void* a1, void* a2, void* a3,
                             igS32* pIndex, igS32* pSub, void* a6, igU8 a7) {
    Iter it;
    fn_800D84A4(&it);
    igS32 index = 0;
    igS32 sub = 0;
    if (a7 == 0 || *pIndex == -1 || *pSub == -1) {
        *pIndex = -1;
        *pSub = -1;
    }
    it._00 = 0;
    it._04 = 0;
    it._08 = self->_1C;
    it._0C = 0;
    Src* src = self->_0C;
    ((FnVVV)VT(src)[0x60 / 4])(src, &it, 0);
    igU32 found = 0;
    igU16* list = 0;
    if (self->_14 == 3) {
        igF32 zero = lbl_801E6F00;
        if (self->_10) {
            list = (igU16*)((FnPIII)VT(self->_10)[0x58 / 4])(self->_10, 0, 0, -1);
            igS32 off = 0;
            for (index = 0; (igU32)index < (igU32)it._0C; index++) {
                igF32 d = fn_800A2648(a1, it._10 + list[off + 0] * it._14,
                                      it._10 + list[off + 2] * it._14,
                                      it._10 + list[off + 4] * it._14, a2, a3, a6);
                if (d >= zero && index > *pIndex) {
                    found = 1;
                    goto done;
                }
                off += 3;
            }
        } else {
            igS32 off = 0;
            for (index = 0; (igU32)index < (igU32)it._0C; index++) {
                igF32 d = fn_800A2648(a1, it._10 + off * it._14,
                                      it._10 + (off + 1) * it._14,
                                      it._10 + (off + 2) * it._14, a2, a3, a6);
                if (d >= zero && index > *pIndex) {
                    found = 1;
                    goto done;
                }
                off += 3;
            }
        }
    } else if (self->_14 == 4) {
        RenderObj* obj = self->_30;
        igF32 zero = lbl_801E6F00;
        if (self->_10) {
            list = (igU16*)((FnPIII)VT(self->_10)[0x58 / 4])(self->_10, 0, 0, -1);
            igS32 base = 0;
            for (index = 0; (igU32)index < (igU32)it._0C; index++) {
                igS32 n = ((FnIV)VT(obj)[0x60 / 4])(obj, index);
                igS32 i0 = base;
                igS32 i1 = base + 1;
                for (sub = 2; sub < n; sub++) {
                    igS32 i2 = base + sub;
                    igF32 d;
                    if (sub & 1)
                        d = fn_800A2648(a1, it._10 + list[i0] * it._14,
                                        it._10 + list[i2] * it._14,
                                        it._10 + list[i1] * it._14, a2, a3, a6);
                    else
                        d = fn_800A2648(a1, it._10 + list[i0] * it._14,
                                        it._10 + list[i1] * it._14,
                                        it._10 + list[i2] * it._14, a2, a3, a6);
                    if (d >= zero && exceeds(index, sub, pIndex, pSub)) {
                        found = 1;
                        goto done;
                    }
                    i0 = i1;
                    i1 = i2;
                }
                base += n;
            }
        } else {
            igS32 base = 0;
            igS32 i1;
            for (index = 0; (igU32)index < (igU32)it._0C; index++) {
                igS32 n = ((FnIV)VT(obj)[0x60 / 4])(obj, index);
                igS32 i0 = base;
                i1 = base + 1;
                for (sub = 2; sub < n; sub++) {
                    igS32 i2 = base + sub;
                    igF32 d;
                    if (sub & 1)
                        d = fn_800A2648(a1, it._10 + i0 * it._14,
                                        it._10 + i1 * it._14,
                                        it._10 + i2 * it._14, a2, a3, a6);
                    else
                        d = fn_800A2648(a1, it._10 + i0 * it._14,
                                        it._10 + i2 * it._14,
                                        it._10 + i1 * it._14, a2, a3, a6);
                    if (d >= zero && exceeds(index, sub, pIndex, pSub)) {
                        found = 1;
                        goto done;
                    }
                    i0 = i1;
                    i1 = i2;
                }
                base += n;
            }
        }
    }
done:
    *pIndex = index;
    *pSub = sub;
    ((FnVII)VT(src)[0x64 / 4])(src, &it, 1);
    if (list)
        ((FnP4)VT(self->_10)[0x60 / 4])(self->_10, list, 1, 0, -1);
    return found;
}
