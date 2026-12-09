// Engine unit .text 0x800D6664..0x800D6788: getMetaObject of a class
// (retail igPointSpriteExt_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023AC60;
extern "C" void igContextExt_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800B9430();
extern "C" igMetaObject* fn_800D6788();
extern "C" char lbl_80210A2C[];
extern "C" void fn_800D64B0();
extern "C" void fn_800D67D4();
extern "C" void fn_800C7D3C();
extern "C" char lbl_80210A20[];

extern "C" void igPointSpriteExt_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023AC60, igContextExt_getMetaObject, fn_800B9430, fn_800D6788, lbl_80210A2C, 0x188,
                (void*)fn_800D64B0, (void*)0, (void*)fn_800D67D4, (void*)0, (void*)lbl_80210A20);
    IG_META_RETURN(v, out)
}
