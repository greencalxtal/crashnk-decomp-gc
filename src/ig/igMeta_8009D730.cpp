// Engine unit .text 0x8009D730..0x8009D83C: getMetaObject of a class
// (retail igVisualAttribute_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239810;
extern "C" void igAttr_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8008D5D4();
extern "C" igMetaObject* fn_8009D83C();
extern "C" void fn_80088EC4();
extern "C" char lbl_80204AB8[];

extern "C" void igVisualAttribute_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 1, &lbl_80239810, igAttr_getMetaObject, fn_8008D5D4, fn_8009D83C, lbl_80204AB8, 0xC,
                (void*)0, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
