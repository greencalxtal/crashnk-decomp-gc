// Engine unit .text 0x800F18F8..0x800F1A1C: getMetaObject of a class
// (retail igAnimationDatabase_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023E6B0;
extern "C" void igInfo_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80058064();
extern "C" igMetaObject* fn_800F1A1C();
extern "C" char lbl_80214098[];
extern "C" void fn_800F16D4();
extern "C" void fn_800F1A68();
extern "C" void fn_80125230();
extern "C" char lbl_80214080[];

extern "C" void igAnimationDatabase_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023E6B0, igInfo_getMetaObject, fn_80058064, fn_800F1A1C, lbl_80214098, 0x28,
                (void*)fn_800F16D4, (void*)0, (void*)fn_800F1A68, (void*)0, (void*)lbl_80214080);
    IG_META_RETURN(v, out)
}
